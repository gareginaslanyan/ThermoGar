"""Каталог баз данных ThermoGar: паспорт вместо карт в коде (BL-6, 24-А).

База описывается паспортом в ``configs/databases/<id>.json``: файл, SHA-256,
размер, элементы, лицензии, происхождение, ограничения, патчи и исключённые
фазы. Паспорт — единственное место, где база объявлена; код читает каталог и
ничего не знает про конкретную базу. Новая база — новый файл, без правки кода.

Паспорт не доверенный документ: относительный путь проверяется на выход за
пределы дерева проекта, SHA-256 и размер сверяются с файлом при загрузке
(:func:`verify`). Нет паспорта — нет базы: «похожая» база не подставляется.

Границы. Здесь только чтение и проверка паспортов. Пресет фаз выводится
отдельно (24-А, шаг 2), раздел «Базы» в интерфейсе — шаг 4.
"""

from __future__ import annotations

import hashlib
import json
import re
from dataclasses import dataclass
from functools import lru_cache
from pathlib import Path
from types import MappingProxyType
from typing import Any, Final, Mapping

CATALOG_RELATIVE_PATH: Final = "configs/databases"
PASSPORT_SCHEMA: Final = "THERMOGAR-DATABASE-PASSPORT-1"

# Каноническое объявление фазы в TDB: только ``PHASE <ИМЯ> ...`` в верхнем
# регистре. Тот же разбор, что в ``thermogar_app_common._TDB_PHASE_DECLARATION``
# и в ``tools/test_ui_databases_jm.py``; число таких объявлений равно числу фаз,
# которое видит pycalphad (сверено тестами), поэтому обзору «Базы» не нужен
# полный разбор базы через ``Database.from_file``.
_TDB_PHASE_DECLARATION = re.compile(r"(?m)^\s*PHASE\s+([A-Z][A-Z0-9_]*)\s")


class DatabaseCatalogError(ValueError):
    """Паспорт базы отсутствует, повреждён или не сходится с файлом.

    ``kind`` говорит разделу «Базы», какую фразу показать пользователю; полный
    текст остаётся техническим и уходит в «Технические сведения». Сегодня
    значений пять (BL-83):

    * ``passport`` — паспорта нет, он не читается, схема чужая или поля не те;
    * ``file`` — файл базы не найден или не совпал с паспортом;
    * ``id`` — идентификатор базы занят поставкой;
    * ``license`` — у базы нет текста лицензии;
    * ``path`` — путь к базе ведёт вне папки проекта.
    """

    KINDS = ("passport", "file", "id", "license", "path")

    def __init__(self, message: str, kind: str = "passport") -> None:
        super().__init__(message)
        self.kind = kind if kind in self.KINDS else "passport"


@dataclass(frozen=True)
class DatabasePassport:
    """Разобранный паспорт одной базы."""

    id: str
    order: int
    label: str
    database_filename: str
    relative_path: str
    sha256: str
    size_bytes: int
    elements: frozenset[str]
    licenses: tuple[tuple[str, str], ...]
    provenance: Mapping[str, str]
    restrictions: tuple[str, ...]
    patches: tuple[Mapping[str, str], ...]
    excluded_phases: frozenset[str]


def _read_json(path: Path) -> dict[str, Any]:
    try:
        return json.loads(path.read_text(encoding="utf-8"))
    except FileNotFoundError as error:
        raise DatabaseCatalogError(f"Паспорт базы не найден: {path.name}.") from error
    except (OSError, ValueError) as error:
        raise DatabaseCatalogError(
            f"Паспорт базы не читается: {path.name}."
        ) from error


def _string_list(value: Any, field: str, where: str) -> tuple[str, ...]:
    if not isinstance(value, list) or not all(isinstance(item, str) for item in value):
        raise DatabaseCatalogError(f"{where}: поле {field} должно быть списком строк.")
    return tuple(value)


def _parse(passport_path: Path) -> DatabasePassport:
    data = _read_json(passport_path)
    where = passport_path.name
    if data.get("schema_version") != PASSPORT_SCHEMA:
        raise DatabaseCatalogError(
            f"{where}: ожидался паспорт {PASSPORT_SCHEMA}, "
            f"пришёл {data.get('schema_version')!r}."
        )
    identifier = data.get("id")
    if not isinstance(identifier, str) or not identifier:
        raise DatabaseCatalogError(f"{where}: нет идентификатора базы.")
    relative_path = data.get("relative_path")
    if not isinstance(relative_path, str) or not relative_path:
        raise DatabaseCatalogError(f"{where}: нет пути к файлу базы.")
    digest = data.get("sha256")
    if not isinstance(digest, str) or len(digest) != 64:
        raise DatabaseCatalogError(f"{where}: SHA-256 базы должен быть 64 символа.")
    size_bytes = data.get("size_bytes")
    if not isinstance(size_bytes, int) or size_bytes <= 0:
        raise DatabaseCatalogError(f"{where}: не указан размер файла базы.")
    licenses_raw = data.get("licenses")
    if not isinstance(licenses_raw, list) or not licenses_raw:
        raise DatabaseCatalogError(
            f"{where}: у базы нет ни одной лицензии — так паспорт не принимается."
        )
    licenses: list[tuple[str, str]] = []
    for item in licenses_raw:
        if not isinstance(item, dict) or not item.get("name") or not item.get("relative_path"):
            raise DatabaseCatalogError(f"{where}: у лицензии нет имени или пути к тексту.")
        licenses.append((str(item["name"]), str(item["relative_path"])))
    provenance = data.get("provenance")
    if not isinstance(provenance, dict) or not provenance:
        raise DatabaseCatalogError(f"{where}: не указано происхождение базы.")
    return DatabasePassport(
        id=identifier,
        order=int(data.get("order", 0)),
        label=str(data.get("label") or identifier),
        database_filename=str(data.get("database_filename") or Path(relative_path).name),
        relative_path=relative_path,
        sha256=digest.strip().lower(),
        size_bytes=size_bytes,
        elements=frozenset(_string_list(data.get("elements"), "elements", where)),
        licenses=tuple(licenses),
        provenance=MappingProxyType({str(key): str(value) for key, value in provenance.items()}),
        restrictions=_string_list(data.get("restrictions", []), "restrictions", where),
        patches=tuple(
            MappingProxyType({str(key): str(value) for key, value in item.items()})
            for item in data.get("patches", [])
            if isinstance(item, dict)
        ),
        excluded_phases=frozenset(
            _string_list(data.get("excluded_phases", []), "excluded_phases", where)
        ),
    )


@lru_cache(maxsize=8)
def _cached_catalog(catalog_path: str) -> Mapping[str, DatabasePassport]:
    folder = Path(catalog_path)
    if not folder.is_dir():
        raise DatabaseCatalogError(
            f"Каталог баз не найден: {CATALOG_RELATIVE_PATH}."
        )
    passports = [_parse(path) for path in sorted(folder.glob("*.json"))]
    if not passports:
        raise DatabaseCatalogError(
            f"Каталог баз пуст: ни одного паспорта в {CATALOG_RELATIVE_PATH}."
        )
    seen: set[str] = set()
    for passport in passports:
        if passport.id in seen:
            raise DatabaseCatalogError(f"База {passport.id!r} объявлена дважды.")
        seen.add(passport.id)
    ordered = sorted(passports, key=lambda item: (item.order, item.id))
    return MappingProxyType({passport.id: passport for passport in ordered})


def load_catalog(project_root: str | Path) -> Mapping[str, DatabasePassport]:
    """Паспорта всех баз проекта, в порядке поля ``order``."""

    folder = Path(project_root) / CATALOG_RELATIVE_PATH
    return _cached_catalog(str(folder.resolve()))


def find_project_root() -> Path:
    """Найти корень проекта (каталог, где лежит ``configs/databases``)."""

    candidates = [
        Path(__file__).resolve().parent,
        Path(__file__).resolve().parent.parent,
        Path.cwd(),
        Path.cwd().parent,
    ]
    for candidate in candidates:
        if (candidate / CATALOG_RELATIVE_PATH).is_dir():
            return candidate
    raise DatabaseCatalogError(
        "Файлы ThermoGar не найдены: нет каталога баз. Переустановите программу."
    )


def default_catalog() -> Mapping[str, DatabasePassport]:
    """Каталог проекта, в котором запущена программа."""

    return load_catalog(find_project_root())


USER_CATALOG_RELATIVE_PATH: Final = "databases"


def user_catalog_root(state_root: str | Path) -> Path:
    """Папка пользовательских баз внутри данных пользователя."""

    return Path(state_root) / USER_CATALOG_RELATIVE_PATH


@lru_cache(maxsize=8)
def _cached_user_catalog(catalog_path: str) -> Mapping[str, DatabasePassport]:
    folder = Path(catalog_path)
    if not folder.is_dir():
        return MappingProxyType({})
    passports = [_parse(path) for path in sorted(folder.glob("*.json"))]
    seen: set[str] = set()
    for passport in passports:
        if passport.id in seen:
            raise DatabaseCatalogError(f"База {passport.id!r} объявлена дважды.")
        seen.add(passport.id)
    ordered = sorted(passports, key=lambda item: (item.order, item.id))
    return MappingProxyType({passport.id: passport for passport in ordered})


def load_user_catalog(state_root: str | Path) -> Mapping[str, DatabasePassport]:
    """Паспорта пользовательских баз; пустая папка — это не ошибка.

    Отличие от отгружаемого каталога намеренное: у пользователя баз может не
    быть вовсе, и это нормальное состояние, а не отказ.
    """

    folder = user_catalog_root(state_root)
    if not folder.is_dir():
        return MappingProxyType({})
    return _cached_user_catalog(str(folder.resolve()))


def merged_catalog(
    project_root: str | Path,
    state_root: str | Path | None = None,
) -> Mapping[str, DatabasePassport]:
    """Отгружаемые базы плюс пользовательские; подменить поставку нельзя."""

    shipped = load_catalog(project_root)
    if state_root is None:
        return shipped
    user = load_user_catalog(state_root)
    clash = sorted(set(user) & set(shipped))
    if clash:
        raise DatabaseCatalogError(
            "Идентификатор базы уже занят поставкой: " + ", ".join(clash)
            + ". Дайте пользовательской базе другой идентификатор.",
            kind="id",
        )
    combined = dict(shipped)
    combined.update(user)
    return MappingProxyType(combined)


def database_path(passport: DatabasePassport, project_root: str | Path) -> Path:
    """Путь к файлу базы; выход за пределы дерева проекта запрещён."""

    root = Path(project_root).resolve()
    relative = Path(passport.relative_path)
    if relative.is_absolute() or ".." in relative.parts:
        raise DatabaseCatalogError(
            f"{passport.id}: путь к базе должен быть относительным и без «..».",
            kind="path",
        )
    target = (root / relative).resolve()
    if root != target and root not in target.parents:
        raise DatabaseCatalogError(
            f"{passport.id}: путь к базе ведёт за пределы проекта.", kind="path"
        )
    return target


def _file_sha256(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as handle:
        for block in iter(lambda: handle.read(1024 * 1024), b""):
            digest.update(block)
    return digest.hexdigest()


def verify(passport: DatabasePassport, project_root: str | Path) -> Path:
    """Сверить файл базы с паспортом: наличие, размер, SHA-256."""

    path = database_path(passport, project_root)
    if not path.is_file():
        raise DatabaseCatalogError(
            f"Файл базы не найден: {passport.relative_path}.", kind="file"
        )
    actual_size = path.stat().st_size
    if actual_size != passport.size_bytes:
        raise DatabaseCatalogError(
            f"Файл базы изменился: {passport.relative_path} — "
            f"{actual_size} байт вместо {passport.size_bytes}.",
            kind="file",
        )
    actual = _file_sha256(path)
    if actual != passport.sha256:
        raise DatabaseCatalogError(
            f"Файл базы изменился: {passport.relative_path} — сумма не совпала.",
            kind="file",
        )
    return path


def license_paths(passport: DatabasePassport, project_root: str | Path) -> list[Path]:
    """Пути к текстам лицензий базы; отсутствие текста — отказ."""

    root = Path(project_root)
    result: list[Path] = []
    for name, relative in passport.licenses:
        path = root / relative
        if not path.is_file():
            raise DatabaseCatalogError(
                f"{passport.id}: нет текста лицензии {name} ({relative}).",
                kind="license",
            )
        result.append(path)
    return result


@dataclass(frozen=True)
class DatabaseOverview:
    """Что установлено и чем покрыто — данные раздела «Базы» (24-А, шаг 4).

    Здесь только числа и уже существующие строки: подпись базы, имена лицензий
    и запись происхождения из паспорта. Новых слов для экрана модуль не
    придумывает — их утверждает владелец.
    """

    id: str
    label: str
    elements: int
    phases: int
    licenses: tuple[str, ...]
    provenance: str
    excluded_phases: tuple[str, ...]
    patches: tuple[str, ...]


@lru_cache(maxsize=8)
def _overview_for_root(root: str, state_root: str | None) -> tuple[DatabaseOverview, ...]:
    # Слияние вызывается и ради проверки подмены: дубль идентификатора — отказ.
    merged_catalog(root, state_root)
    sources: list[tuple[DatabasePassport, str]] = [
        (passport, root) for passport in load_catalog(root).values()
    ]
    if state_root is not None:
        sources.extend(
            (passport, state_root)
            for passport in load_user_catalog(state_root).values()
        )
    result: list[DatabaseOverview] = []
    for passport, base in sources:
        # 36-Х: полный разбор 14 баз через ``Database.from_file`` стоил ~276 с
        # (82 % первого прогона) только ради числа фаз; счёт канонических
        # объявлений ``PHASE`` по тексту даёт то же число за чтение файла.
        text = database_path(passport, base).read_text(encoding="utf-8")
        phase_count = len(set(_TDB_PHASE_DECLARATION.findall(text)))
        upstream = str(passport.provenance.get("upstream", "")).strip()
        version = str(passport.provenance.get("version", "")).strip()
        provenance = " ".join(part for part in (upstream, version) if part)
        result.append(
            DatabaseOverview(
                id=passport.id,
                label=passport.label,
                elements=len(passport.elements),
                phases=phase_count,
                licenses=tuple(name for name, _relative in passport.licenses),
                provenance=provenance,
                excluded_phases=tuple(sorted(passport.excluded_phases)),
                patches=tuple(
                    str(item.get("patch_id", "")) for item in passport.patches
                    if item.get("patch_id")
                ),
            )
        )
    return tuple(result)


def overview(
    project_root: str | Path,
    state_root: str | Path | None = None,
) -> tuple[DatabaseOverview, ...]:
    """Сводка по установленным базам: отгружаемые и пользовательские."""

    return _overview_for_root(
        str(Path(project_root).resolve()),
        None if state_root is None else str(Path(state_root).resolve()),
    )
