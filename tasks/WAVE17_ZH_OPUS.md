Задача 17-Ж — уборка D:\Pets\ThermoGar_arhiv_2026-09-17 (7,1 ГиБ). Ничего не удалять: только
раскладка по двум папкам и упаковка. В D:\Pets\Lilith не заходить — исключать каталог ДО обхода
(-Exclude / фильтр пути на входе), не в выводе.

ЧТО ПРОЧИТАТЬ: tasks/WAVE17_A_REPORT.md, раздел 5 (размеры) и 5.2; tasks/WAVE17_B_REPORT.md, 4.1–4.2.

ПРИНЦИП. Всё, что уже есть в D:\Pets\ThermoGar (git на v0.4.2 или скопированное неотслеживаемое) или
воспроизводимо (venv, __pycache__, runtime из zip, установщики 0.3.x) — в D:\Pets\_to_delete\.
Всё, что нигде больше нет и может понадобиться, — в D:\Pets\_archive\ и упаковать.

1. Сверка: для каждого файла старой папки (кроме .venv-windows, __pycache__, семи ThermoGar-w*)
   проверить наличие в D:\Pets\ThermoGar с тем же sha256 (по образцу 17-Б п. 4.1, с \\?\ для длинных
   путей). Список «есть с тем же sha / есть с другим sha / нет вовсе» — в отчёт с размерами по
   папкам. Семь деревьев ThermoGar-w*: сверить только w15e (было 2447/2447 в 17-Б) — остальные шесть
   старее и целиком содержатся в истории, которая утрачена, — так и записать; их отчёты tasks/ уже в
   новом дереве.
2. Раскладка (Move-Item, без копирования):
   - в D:\Pets\_to_delete\ThermoGar_arhiv\: .venv-windows; все __pycache__; dist\release-0.3.0,
     0.3.1, 0.4.1 (установщики есть на GitHub? — НЕТ, dist в .gitignore: 0.4.1 exe оставить в _archive,
     0.3.x — в _to_delete); ThermoGar-Installer-Assets\runtime-clean-3119 и runtime-probe-3119
     (воспроизводимы из python-3.11.9-embeddable-amd64.zip, который в _archive); семь деревьев
     ThermoGar-w* (w15e сверен, остальные — рабочие копии более старых состояний); всё из п. 1
     «есть с тем же sha»; _archive_codex\ThermoGar-Stage*, ThermoGar_Windows_1C-R2_smoke_bundle,
     TG-NE02-WINRUN (это копии дерева со старыми venv — ~3,7 ГиБ; в _to_delete целиком).
   - в D:\Pets\_archive\ThermoGar_arhiv\: всё «нет вовсе» и «есть с другим sha» из п. 1;
     dist\release-0.4.1\ThermoGar-0.4.1-win64.exe (+ sha256); ThermoGar-Installer-Assets без двух
     runtime; остаток _archive_codex (dist, work, TG-NE02, results, прочее мелкое); results\ старой
     папки целиком (там hn62m_* волн 11–13 — они в git? проверить по п. 1, что есть — в _to_delete).
   Что не подошло ни под одно правило — в _archive, не в _to_delete.
3. Упаковать D:\Pets\_archive\ThermoGar_arhiv\ в D:\Pets\_archive\ThermoGar_arhiv_2026-09-17.zip
   (Compress-Archive или .NET), записать размер и sha256 рядом в .sha256; папку после упаковки
   переместить в _to_delete (архив остаётся). Ожидание: _archive не больше 1 ГиБ; если больше —
   не жать, показать, что тяжёлое.
4. Итог: D:\Pets\ThermoGar_arhiv_2026-09-17 должна оказаться пустой (переместить остаток, если есть,
   в _archive), затем и её — в _to_delete. Таблица «папка | ГиБ» для _to_delete и _archive.
5. Отчёт D:\Pets\ThermoGar\tasks\WAVE17_ZH_REPORT.md (не коммитить): первой строкой — итог с
   размерами; таблицы п. 1, 2, 4; sha архива. Промт сохранить как tasks/WAVE17_ZH_OPUS.md.
   Удаление _to_delete — только владелец, руками, после прочтения отчёта.
