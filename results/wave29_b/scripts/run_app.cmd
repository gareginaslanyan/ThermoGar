@echo off
rem 29-Б: приложение для пересъёмки снимков 29-Д на порту 8644, свой state root.
setlocal
set THERMOGAR_STATE_ROOT=%TEMP%\tg29b_snimki_state
set PYTHONHASHSEED=0
set PYTHONUTF8=1
cd /d "%~dp0..\..\.."
"D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe" -m streamlit run app\ThermoGar_app.py --server.headless true --server.port 8644 --server.address 127.0.0.1 --client.toolbarMode auto
