@echo off
setlocal
for %%i in ("%~dp0.") do set "PROJECT=%%~fi"
if not "%~1"=="" set "PROJECT=%~1"
set "PYTHON=%PROJECT%\.venv-windows\Scripts\python.exe"
rem Та же затравка, что и у приложения: тесты сравнивают числа
rem параллельного и последовательного режимов побайтово.
set "PYTHONHASHSEED=0"
rem -B: прогон не оставляет байткода в app\ (BL-60).
if not exist "%PYTHON%" (
    echo ThermoGar: Python environment not found.
    echo Expected: %PYTHON%
    exit /b 1
)
"%PYTHON%" -B -X utf8 "%PROJECT%\tools\thermogar_properties_test.py" --project-root "%PROJECT%" || exit /b 1
"%PYTHON%" -B -X utf8 "%PROJECT%\tools\thermogar_self_test.py" --project-root "%PROJECT%" || exit /b 1
endlocal
