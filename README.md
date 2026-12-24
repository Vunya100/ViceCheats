# ViceCheats

**ViceCheats** — открытый трейнер для одиночной игры **GTA VI (Xbox-сборка 1.0.2.1)** под
[VODKA](https://vodka.build/) + **ViceHook 0.10.1+**. Тёмный анимированный интерфейс, русский и английский
языки, 9 цветовых тем, 60+ функций и собственные назначаемые клавиши (по умолчанию ничего не назначено).

- **Версия:** 0.2
- **Автор:** vunya100
- **Платформа:** Windows x64, GTA VI Xbox build 1.0.2.1, ViceHook 0.10.1+ (проверено на 0.10.1)
- **Лицензия:** MIT ([LICENSE](LICENSE)); сторонние компоненты — в [NOTICE.md](NOTICE.md)

> Только для одиночной игры. Не используйте в онлайн-режимах и не распространяйте как официальный мод.
> Проект не связан с Rockstar Games, Take-Two Interactive, VODKA и проектом ViceHook.

---

## Возможности

### Интерфейс
- Тёмная карточка меню с плавными анимациями: появление, переходы страниц, скользящее выделение,
  затухание описания и пульсация акцента. Анимации можно полностью выключить в настройках.
- **9 тёмных тем:** Midnight Mint, Neon Violet, Crimson Night, Amber Dusk, Deep Ocean, Vice Rose,
  Graphite, Toxic Lime, Blood Moon.
- Язык интерфейса и уведомлений: **English / Русский**.
- Масштаб интерфейса (мелкий / обычный / крупный), прозрачность карточки (85% / 92% / 100%),
  затемнение фона, часы в шапке, метки `NEW`, опциональный HUD с часами, координатами, курсом и скоростью.
- Описания у каждого пункта, счётчик страниц, прокрутка длинных списков, подсказки в подвале.
- Настройки, привязки клавиш и сохранённые места хранятся рядом с `ViceCheats.asi` в файле `ViceCheats.ini`.

### Игрок (`Player`)
- God Mode, Semi God Mode, Full Focus, Heal Player, Clean Player
- Health Regeneration: Off / Normal / x2 / x5 / x10 HP в секунду
- Max Health: Default / 250 / 500 / 1000
- Drunk Mode, Freeze Position, Infinite Stamina, No Cops, Dumber Cops
- Wanted Stars (0–5), Always Good Deeds, Invisible, No Ragdoll

### Передвижение (`Movement`)
- Noclip (W/S — вперёд/назад, SPACE/CTRL — вверх/вниз, SHIFT — ускорение)
- Run Speed, Fly Speed, Super Jump
- Fly Vehicle (полёт на текущем транспорте по направлению камеры)
- Blink Forward — рывок на 10 метров вперёд

### Транспорт (`Vehicle`)
- Repair Vehicle, Vehicle God Mode, Auto Repair, Vehicle Power, Vehicle Boost, Flip Vehicle
- Fly Vehicle, Auto Drive (машина едет сама), Drive to Waypoint (едет к точке маршрута)
- Seatbelt, Vehicle Invisible, Delete Last Spawned
- Clean Vehicle, Fix Tyres, Stop Vehicle, Launch Vehicle, Enter Nearest Vehicle
- Open/Close Doors, Roll Windows Down/Up, Siren (выкл / только маячки / маячки со звуком),
  Next Radio Station
- **Spawn Vehicle:** 45 категорий и 325 моделей, а также страница **Recently Spawned** (последние 10 машин)

### Оружие (`Weapons & Aim`)
- Infinite Ammo, Infinite Reserve Ammo, Refill Ammo
- No Recoil, No Spread, Explosive Ammo, One Shot Kill, Perfect Accuracy
- **Give Weapon:** 15 категорий оружия

### Мир и NPC (`World & NPC`)
- Dumb People, Disable NPC Reactions, Peds Flee, No Pedestrians, No Traffic
- Clear Area, Explosion Ahead
- Gravity, Game Speed, Night Vision, Thermal Vision

### Погода (`Weather`)
- Lock Weather, выбор погоды, **All Weather Types** (167 типов)
- Rain, Wind, Wind Direction (8 румбов), Waves
- Lightning Flash, Reset Weather

### Время (`Time`)
- Hour, Minute, Apply Time, Freeze Time
- Пресеты: Morning (08:00), Noon (12:00), Evening (20:00), Midnight (00:00)
- +1 Hour, +10 Minutes, -10 Minutes

### Деньги (`Money`)
- Wallet Balance, Refresh Balance
- Add $250,000, Add $1,000,000, Add $5,000,000
- Cash Multiplier

### Телепорт (`Teleport`)
- Teleport to Waypoint, Return to Previous Spot, Cancel Teleport
- **3 сохранённых слота:** выбор слота, просмотр координат, Save Current Location,
  Teleport to Saved Location (координаты пишутся в `ViceCheats.ini`)

### Настройки (`Settings`)
- Language, Theme, UI Scale, Menu Opacity, Dim Background, Animations
- Header Clock, Show NEW Badges, Coords & Speed HUD
- **Keybinds** — назначение клавиш (см. ниже), сброс всех клавиш
- Auto-save, Save Settings Now, Reset Settings
- **About ViceCheats** — версия, автор, версия ViceHook, сборка игры, количество тем

### Паника
- **Panic: Turn Everything Off** в главном меню — мгновенно выключает все активные функции и
  возвращает состояние игры (а также доступна как действие для привязки клавиши).

---

## Установка

1. Установите [VODKA](https://vodka.build/) и `ViceHook.dll` (0.10.1 или новее) в папку `mods`:
   `%LOCALAPPDATA%\VODKA\mods\`.
2. Скопируйте `ViceCheats.asi` из раздела **Releases** (или из `dist/` после сборки) в ту же папку `mods`.
3. Запустите игру. После загрузки появится уведомление `ViceCheats 0.2 loaded. Press F1.`
4. Нажмите **F1**, чтобы открыть или закрыть меню.

При первом сохранении рядом с `ViceCheats.asi` создаётся `ViceCheats.ini`.

---

## Управление

| Клавиша | Действие |
| --- | --- |
| `F1` | Открыть / закрыть меню (зафиксировано, не переназначается) |
| `UP` / `DOWN` | Перемещение по пунктам |
| `LEFT` / `RIGHT` | Изменить значение: переключатель, выбор, ползунок |
| `ENTER` | Выбрать пункт / выполнить действие / открыть подменю |
| `ESC` | Назад на уровень / закрыть меню |
| Геймпад | D-Pad — навигация, A — выбрать, B — назад |

### Свои клавиши (Keybinds)

- В меню: **Настройки → Клавиши** (`Settings → Keybinds`).
- Выберите функцию или действие, нажмите `ENTER` — откроется окно **«Назначение клавиши»**.
- Нажмите нужную клавишу: она будет назначена. `ESC` — отмена, `DELETE` или `BACKSPACE` — очистить.
- `F1` зарезервирована за меню; кнопки геймпада не назначаются.
- Одна клавиша — одна привязка: если клавиша уже была занята, она снимается с прошлой функции.
- **По умолчанию не назначено ничего.** Привязанные клавиши работают при **закрытом** меню:
  переключатели включают/выключают функцию, действия выполняются сразу.
- Привязки сохраняются в `ViceCheats.ini` как `bind_<id>=<виртуальный код клавиши>` и загружаются при старте.
- **Reset All Keybinds** очищает все привязки.

<details>
<summary>ID для <code>bind_</code> (для ручного редактирования INI)</summary>

**Переключатели (36):** `god`, `semigod`, `focus`, `stamina`, `nocops`, `dumbercops`, `gooddeeds`,
`invis`, `noragdoll`, `superjump`, `drunk`, `freeze`, `noclip`, `vgod`, `autorepair`, `flyveh`,
`seatbelt`, `vinvis`, `autodrive`, `infammo`, `infreserve`, `norecoil`, `nospread`, `explosive`,
`oneshot`, `accuracy`, `dumbpeople`, `npcignore`, `pedsflee`, `nopeds`, `notraffic`, `nightvision`,
`thermal`, `lockweather`, `freezetime`, `cashmult`.

**Действия (28):** `heal`, `repair`, `tpwaypoint`, `tpprev`, `saveloc`, `goloc`, `addcash`,
`cleararea`, `boost`, `flip`, `nearestcar`, `lightning`, `blink`, `clean`, `refill`, `drivewp`,
`cleancar`, `fixtyres`, `stopcar`, `opendoors`, `closedoors`, `winopen`, `winclose`, `radionext`,
`launchcar`, `siren`, `explode`, `panic`.

</details>

---

## Файл настроек `ViceCheats.ini`

Файл создаётся автоматически рядом с `ViceCheats.asi`. Пример:

```ini
# ViceCheats 0.2 settings (vunya100)
language=1
theme=4
ui_scale=1
opacity=0
dim_background=1
show_clock=1
show_badges=1
show_hud=0
autosave=1
animations=1
bind_noclip=113
bind_flyveh=114
loc1=123.450,-456.780,12.340
```

| Ключ | Значения | Описание |
| --- | --- | --- |
| `language` | `0` / `1` | `0` — English, `1` — Русский |
| `theme` | `0`–`8` | Индекс темы (порядок как в меню) |
| `ui_scale` | `0`–`2` | Мелкий / обычный / крупный интерфейс |
| `opacity` | `0`–`2` | Прозрачность фона: 85% / 92% / 100% |
| `dim_background`, `show_clock`, `show_badges`, `show_hud`, `autosave`, `animations` | `0` / `1` | Переключатели интерфейса |
| `bind_<id>` | `0`–`255` | Виртуальный код клавиши Windows (например, `113` = F2); отсутствие ключа = не назначено |
| `loc1`–`loc3` | `x,y,z` | Сохранённые координаты телепорта |

Настройки можно менять и прямо в игре: **Настройки → Сохранить настройки** или автоматически при закрытии
меню (если включён `autosave`).

---

## Сборка из исходников

Исходники разделены на небольшие текстовые части, которые скрипт сборки склеивает в `build/` и компилирует
через `zig c++` в `dist/ViceCheats.asi`.

### Требования
- Windows x64
- Python 3.9+ (проверено на 3.15)
- [Zig](https://ziglang.org/download/) 0.17.x (проверено на 0.17.1)

### Команды

```powershell
# если zig не в PATH:
$env:ZIG = "C:\path\to\zig.exe"

python build.py            # собрать dist/ViceCheats.asi
python build.py --src      # только сгенерировать build/main.cpp и part*.hpp
python build.py --release  # собрать и упаковать dist/ViceCheats-v0.2.zip
python tools/check_natives.py   # проверить, что все вызовы нативов есть в include/natives.h
```

Готовый `dist/ViceCheats.asi` скопируйте в `%LOCALAPPDATA%\VODKA\mods\`.

### Структура репозитория

```
build.py                 скрипт сборки (склейка + вызов Zig)
src/
  core/core1.txt…core5.txt   состояние, конфиг, нативы, функции, действия, движок клавиш
  ui/ui1.txt…ui6.txt         темы, страницы меню, ввод, отрисовка и анимации
  main.txt                   точка входа DllMain и главный цикл скрипта
include/
  natives.h                обёртки нативов (GTA VI NativeDB, CC BY 4.0)
  types.h, nativecaller.h  типы и вызов нативов ViceHook
  spawnlist.h, weaponlist.h, weatherlist.h   таблицы моделей, оружия и погоды
tools/check_natives.py     проверка используемых нативов
```

---

## Ограничения

- Только одиночная игра и сборка **1.0.2.1**; на других сборках часть функций может не работать.
- Трейнер не предназначен для онлайн-режимов.
- Некоторые функции (например, сирена и авто-вождение) опираются на нативы, проверенные в ViceMenu
  на сборке 1.0.2.1; на других версиях игры поведение не гарантируется.
- Используйте на свой риск; делайте резервные копии сохранений.

---

## Лицензия и благодарности

- Код ViceCheats распространяется по лицензии **MIT** — см. [LICENSE](LICENSE).
- `include/natives.h` — база нативов GTA VI от ScriptHook VI под лицензией **CC BY 4.0**.
- Заголовки SDK и таблицы моделей/оружия/погоды основаны на **ViceHook** (MIT, © 2026 Ethan Aldrich).
- Подробности — в [NOTICE.md](NOTICE.md).

---

## English summary

**ViceCheats v0.2** is an open-source single-player trainer for **GTA VI (Xbox build 1.0.2.1)** running on
**VODKA + ViceHook 0.10.1+**. It features an animated dark UI, 9 themes, English/Russian localisation,
user-assigned keybinds (nothing is bound by default), 3 saved teleport slots, and 60+ cheats covering
player, movement, vehicles, weapons, NPCs, weather, time, money and teleportation.

- **Install:** copy `ViceCheats.asi` into `%LOCALAPPDATA%\VODKA\mods\`, start the game, press `F1`.
- **Controls:** `F1` toggle menu, arrows navigate/change, `Enter` select, `Esc` back; custom keys are set in
  `Settings → Keybinds` and work while the menu is closed.
- **Config:** `ViceCheats.ini` next to the ASI stores settings, keybinds and saved locations.
- **Build:** Python 3.9+ and Zig 0.17.x: `python build.py` → `dist/ViceCheats.asi`
  (set `ZIG` if `zig` is not in `PATH`).
- **License:** MIT (see [LICENSE](LICENSE)); third-party notices in [NOTICE.md](NOTICE.md).
- Single-player only. Not affiliated with Rockstar Games, Take-Two Interactive, VODKA or ViceHook.
