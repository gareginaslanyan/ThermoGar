@echo off
rem 30-К: приложение для снимков «Модели → Кривая течения». Свой порт, свой state root.
setlocal
set THERMOGAR_STATE_ROOT=%TEMP%\tg30k_state
set PYTHONHASHSEED=0
set PYTHONUTF8=1
cd /d "%~dp0..\..\.."
"D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe" -m streamlit run app\ThermoGar_app.py --server.headless true --server.port 8642 --server.address 127.0.0.1 --client.toolbarMode auto
