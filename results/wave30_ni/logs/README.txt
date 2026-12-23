Журналы волны 30-Е (ветка wave30-ni, база d75df327).
Запуск: D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe -B -X utf8 -m pytest ... -q -p no:cacheprovider
PYTHONHASHSEED=0.

pytest_ui_databases.log.txt
    5 passed in 225.21s (0:03:45). tools/test_ui_databases.py целиком.

pytest_wave21_m.log.txt
    23 passed in 606.45s (0:10:06). tools/test_wave21_m.py целиком.

pytest_wave21_m_new_test.log.txt
    1 passed, 22 deselected in 327.32s (0:05:27). Только новый тест 30-Е
    (запускался до полного прогона, для отладки).

pytest_light.log.txt
    215 passed, 182 subtests passed in 24.49s.
    tools/test_ui_databases_jm.py + tools/test_tab_models.py +
    tools/test_version_consistency.py.

pytest_ui_h_affected.log.txt
    3 passed, 2 failed, 21 deselected in 1944.61s (0:32:24).
    tools/test_ui_h.py -k "project_saves_fourteen_keys_and_restores_state or
    project_export_is_portable_and_imports_back or
    history_records_events_exports_csv_and_clears".
    Два падения: section_errors видел штатные ошибки Кинетики jm_ni
    (база по умолчанию). После дополнения FOREIGN_ERRORS в tools/test_ui_h.py
    оба перепрогнаны - см. rerun.

pytest_ui_h_affected_rerun.log.txt
    2 passed, 24 deselected in 939.43s (0:15:39). Перепрогон двух тестов
    после правки FOREIGN_ERRORS: test_project_export_is_portable_and_imports_back,
    test_history_records_events_exports_csv_and_clears.

pytest_light_1.log.txt (в evidence/) - первый лёгкий прогон до финальных
правок: 215 passed, 182 subtests passed in 27.73s.
