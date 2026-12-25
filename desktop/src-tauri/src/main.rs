// ThermoGar desktop shell.
//
// This replaces exactly one step of packaging/launcher.pyw: the call to
// os.startfile() that handed the user a browser tab. Everything else stays
// where it was. The launcher still owns the run lock, the run record, the child
// process, the job object and the health probes, and this binary does not
// duplicate any of it.
//
// Two supervisors over one child process would be two sources of truth about
// whether ThermoGar is running. The launcher already proves that carefully, so
// this shell only reads what the launcher publishes and shows it in a window.

#![cfg_attr(not(debug_assertions), windows_subsystem = "windows")]

use std::io::{Read, Write};
use std::net::TcpStream;
use std::path::{Path, PathBuf};
use std::process::{Child, Command, Stdio};
use std::sync::{Arc, Mutex};
use std::time::{Duration, Instant};

use tauri::{Manager, RunEvent, WebviewUrl, WebviewWindowBuilder};

/// The launcher publishes its settled UI port in run.json, under
/// %LOCALAPPDATA%\ThermoGar\runtime\. Key names come from RUN_KEYS in
/// packaging/launcher.pyw and must stay in sync with it.
const RECORD_RELATIVE: &str = r"ThermoGar\runtime\run.json";

/// The launcher budgets UI_DISCOVERY_SECONDS = 1200 s to find and prove the
/// port (32-Б: поднят с 240 с из-за сна машины). Wait past that so a slow first
/// start is reported by the launcher, not by us. 36-Х: 260 s was stale — the
/// shell showed «не запустился» while the core was still loading.
const PORT_WAIT_SECONDS: f64 = 1260.0;

/// The launcher this shell started, if any. Shared rather than reached through
/// tauri::State: a State guard borrows the app handle, and holding one across a
/// thread or an event callback outlives the handle it borrows from.
type ChildSlot = Arc<Mutex<Option<Child>>>;

fn install_root() -> PathBuf {
    std::env::current_exe()
        .ok()
        .and_then(|p| p.parent().map(Path::to_path_buf))
        .unwrap_or_else(|| PathBuf::from("."))
}

fn record_path() -> Option<PathBuf> {
    let local = std::env::var_os("LOCALAPPDATA")?;
    Some(PathBuf::from(local).join(RECORD_RELATIVE))
}

/// Minimal read of the ui_port field. run.json is written atomically by the
/// launcher (temp file + MoveFileExW), so a partial read is not a hazard; a
/// missing or malformed file simply means "not published yet".
fn read_ui_port() -> Option<u16> {
    let path = record_path()?;
    let text = std::fs::read_to_string(path).ok()?;
    let key = "\"ui_port\"";
    let start = text.find(key)? + key.len();
    let rest = &text[start..];
    let colon = rest.find(':')?;
    let digits: String = rest[colon + 1..]
        .chars()
        .skip_while(|c| c.is_whitespace())
        .take_while(|c| c.is_ascii_digit())
        .collect();
    digits.parse::<u16>().ok()
}

/// Ask the server whether it is serving yet.
///
/// Measured on this machine, 2026-11-16: /_stcore/health answers 200 at 2.6 s
/// while /_stcore/script-health-check only answers at 21.9 s, because the second
/// one waits for ThermoGar_app.py to finish its first run. Waiting for the
/// script meant the user stared at nothing for nineteen extra seconds. The
/// window is opened on the server instead, and Streamlit's own "Running..."
/// indicator covers the rest of the load inside it.
fn server_ready(port: u16) -> bool {
    let mut stream = match TcpStream::connect(("127.0.0.1", port)) {
        Ok(s) => s,
        Err(_) => return false,
    };
    let _ = stream.set_read_timeout(Some(Duration::from_secs(5)));
    let _ = stream.set_write_timeout(Some(Duration::from_secs(5)));
    let request = format!(
        "GET /_stcore/health HTTP/1.1\r\nHost: 127.0.0.1:{}\r\nConnection: close\r\n\r\n",
        port
    );
    if stream.write_all(request.as_bytes()).is_err() {
        return false;
    }
    let mut response = String::new();
    if stream.read_to_string(&mut response).is_err() {
        return false;
    }
    response.starts_with("HTTP/1.1 200") || response.starts_with("HTTP/1.0 200")
}

fn start_launcher(root: &Path) -> std::io::Result<Child> {
    Command::new(root.join("runtime").join("pythonw.exe"))
        .arg(root.join("launcher.pyw"))
        .current_dir(root)
        // The launcher opens a browser tab of its own once Streamlit answers.
        // This shell already shows that page in its window, so the tab would be
        // a second, redundant window for one run. The launcher honours this flag
        // and skips os.startfile; running launcher.pyw without the shell still
        // opens the browser exactly as before.
        .env("THERMOGAR_NO_BROWSER", "1")
        .stdin(Stdio::null())
        .stdout(Stdio::null())
        .stderr(Stdio::null())
        .spawn()
}

fn wait_for_ui() -> Option<u16> {
    let deadline = Instant::now() + Duration::from_secs_f64(PORT_WAIT_SECONDS);
    while Instant::now() < deadline {
        if let Some(port) = read_ui_port() {
            if server_ready(port) {
                return Some(port);
            }
        }
        std::thread::sleep(Duration::from_millis(250));
    }
    None
}

/// Open the window on the splash page first. The user sees «запуск идёт»
/// instead of nothing, and instead of a premature «не запустился».
fn open_splash(handle: &tauri::AppHandle) {
    let _ = WebviewWindowBuilder::new(handle, "main", WebviewUrl::App("index.html".into()))
        .title("ThermoGar")
        .inner_size(1440.0, 900.0)
        .min_inner_size(1024.0, 700.0)
        .center()
        .build();
}

/// Replace the splash with the app page once the port is up, or with the error
/// page once the whole budget has really expired.
fn show_page(handle: &tauri::AppHandle, port: Option<u16>) {
    let Some(window) = handle.get_webview_window("main") else {
        return;
    };
    match port {
        Some(p) => {
            let url = format!("http://127.0.0.1:{}/", p);
            let _ = window.navigate(url.parse().expect("valid local URL"));
        }
        None => {
            // index.html and error.html sit side by side in frontendDist, so the
            // error page is one join away from whatever asset URL the window is
            // currently showing.
            if let Ok(current) = window.url() {
                if let Ok(target) = current.join("error.html") {
                    let _ = window.navigate(target);
                }
            }
        }
    }
}

fn main() {
    let root = install_root();
    let slot: ChildSlot = Arc::new(Mutex::new(None));

    let slot_for_setup = Arc::clone(&slot);
    let slot_for_exit = Arc::clone(&slot);

    let app = tauri::Builder::default()
        .setup(move |app| {
            let handle = app.handle().clone();
            let root = root.clone();
            let slot = Arc::clone(&slot_for_setup);

            std::thread::spawn(move || {
                // Показываем заставку сразу, до ожидания порта.
                open_splash(&handle);
                // Attach to a run that is already up; otherwise start one.
                let port = match read_ui_port() {
                    Some(p) if server_ready(p) => Some(p),
                    _ => {
                        if let Ok(child) = start_launcher(&root) {
                            if let Ok(mut guard) = slot.lock() {
                                *guard = Some(child);
                            }
                        }
                        wait_for_ui()
                    }
                };
                show_page(&handle, port);
            });

            // Watch the launcher we started. If it goes away on its own -- the
            // user ran stop.pyw, an uninstall stopped it, or it failed after the
            // window opened -- the window must not outlive it. A shell still
            // showing a page served by a dead process is a lie, and on Windows
            // it also keeps ThermoGar.exe locked, which blocks the uninstaller.
            let watcher_slot = Arc::clone(&slot_for_setup);
            let watcher_handle = app.handle().clone();
            std::thread::spawn(move || loop {
                std::thread::sleep(Duration::from_millis(1000));
                let exited = match watcher_slot.lock() {
                    Ok(mut guard) => match guard.as_mut() {
                        Some(child) => matches!(child.try_wait(), Ok(Some(_))),
                        None => false,
                    },
                    Err(_) => false,
                };
                if exited {
                    let _ = watcher_handle.exit(0);
                    break;
                }
            });

            Ok(())
        })
        .build(tauri::generate_context!())
        .expect("failed to build ThermoGar window");

    app.run(move |_handle, event| {
        if let RunEvent::ExitRequested { .. } = event {
            // Stop the launcher this shell started, and only that one. A run we
            // attached to belongs to whoever started it, and killing it here
            // would be this shell deciding about someone else's process.
            if let Ok(mut guard) = slot_for_exit.lock() {
                if let Some(mut child) = guard.take() {
                    let _ = child.kill();
                    let _ = child.wait();
                }
            }
        }
    });
}
