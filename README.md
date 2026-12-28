# ViceCheats

**ViceCheats** — открытый трейнер для одиночной игры **GTA VI (Xbox-сборка 1.0.2.1)** под
[VODKA](https://vodka.build/) + **ViceHook 0.10.1+**. Тёмный анимированный интерфейс, русский и английский
языки, 12 цветовых тем, 70+ функций, ESP и HUD-оверлеи и собственные назначаемые клавиши (по умолчанию ничего не назначено).

- **Версия:** 1.2
- **Автор:** vunya100
- **Платформа:** Windows x64, GTA VI Xbox build 1.0.2.1, ViceHook 0.10.1+ (проверено на 0.10.1)
- **Лицензия:** MIT ([LICENSE](LICENSE)); сторонние компоненты — в [NOTICE.md](NOTICE.md)

> Только для одиночной игры. Не используйте в онлайн-режимах и не распространяйте как официальный мод.
> Проект не связан с Rockstar Games, Take-Two Interactive, VODKA и проектом ViceHook.

---

## Возможности

### Интерфейс
- Тёмная карточка меню с выразительными анимациями: появление карточки со сдвигом и мягким
  «доводом» (overshoot), каскад строк при смене страницы, скользящее выделение с вспышкой,
  затухание и слайд описания, бегущий блик в шапке и пульсация акцента. Всё построено на времени
  (а не на числе кадров), поэтому выглядит плавно даже при низком FPS; анимации можно полностью
  выключить в настройках.
- Шапка с логотипом-плиткой, названием, чипом версии, подписью «от vunya100», заголовком страницы,
  часами и счётчиком страниц; подвал с чипами клавиш (`ВВЕРХ/ВНИЗ`, `ENTER`, `ESC`) и кнопкой `F1 Закрыть`.
- **Список активных функций** — компактная панель в правом верхнем углу с перечнем включённых
  функций, пока меню закрыто (включается в настройках, ключ `active_list`).
- **12 тёмных тем:** Midnight Mint, Neon Violet, Crimson Night, Amber Dusk, Deep Ocean, Vice Rose,
  Graphite, Toxic Lime, Blood Moon, Sunset Drive, Arctic Frost, Royal Gold.
- Язык интерфейса и уведомлений: **English / Русский**.
- Масштаб интерфейса (мелкий / обычный / крупный), прозрачность карточки (85% / 92% / 100%),
  затемнение фона, часы в шапке (кэшируются, без вызовов каждый кадр), метки `NEW`, опциональный HUD
  с часами, координатами, курсом, скоростью и данными машины, а также стеклянный спидометр.
- Описания у каждого пункта, счётчик страниц, прокрутка длинных списков, подсказки в подвале.
- Настройки, привязки клавиш и сохранённые места хранятся рядом с `ViceCheats.asi` в файле `ViceCheats.ini`.

### Игрок (`Player`)
- God Mode, Semi God Mode, Full Focus, Heal Player, Clean Player
- Health Regeneration: Off / Normal / x2 / x5 / x10 HP в секунду
- Max Health: Default / 250 / 500 / 1000
- Drunk Mode, Freeze Position, Infinite Stamina, **Infinite Breath** (не задохнуться под водой)
- **Recruit Bodyguards** — до 3 ближайших пешеходов становятся союзниками: 500 HP, высокая
  точность, бесконечный боезапас и следование за игроком
- No Cops, Dumber Cops
- Wanted Stars (0–5), Always Good Deeds, Invisible, No Ragdoll
- **Skin Changer** и **Money** — внутри раздела «Игрок» (см. ниже)

### Изменение скинов (`Player → Skin Changer`)
- **Choose Skin** — 24 категории и **2715 моделей**: окружающие и обслуживающие персонажи, банды,
  сюжетные герои, персонажи миссий и массовки, манекены, животные (млекопитающие, птицы, рыбы,
  рептилии, лягушки, крабы) и другие (полный список — `include/pedlist.h`)
- **Back to My Own Character** — вернуть исходного персонажа (свой персонаж всё это время
  припаркован: скрыт, не имеет коллизии и неуязвим)
- **Play as Nearest NPC** — вселиться в NPC, на которого вы смотрите (или ближайшего в радиусе 30 м),
  сохранив его облик; **Wear Nearest NPC's Look** — создать нового персонажа с моделью ближайшего NPC
- Смена модели работает через `VI_CHANGE_PLAYER_PED` (в 1.0.2.1 `SET_PLAYER_MODEL` не работает)
- Пока игрок в чужой модели, сохранения игры приостанавливаются (`holdGameSaves`); если игра
  запросила сохранение, трейнер сначала возвращает своего персонажа, а после записи — ту же модель
- Состояние переживает релоад плагина по `Insert`; кнопка **Panic** возвращает своего персонажа

### Передвижение (`Movement`)
- Noclip (W/S — вперёд/назад, SPACE/CTRL — вверх/вниз, SHIFT — ускорение)
- Run Speed, Fly Speed, Super Jump
- Blink Forward — рывок на 10 метров вперёд
- **Teleport Forward (30 м)** и **Teleport Up (25 м)** — перенос игрока или машины вперёд по
  направлению взгляда или на 25 метров вверх (отменяется через Return to Previous Spot)
- Полёт на транспорте вынесен в раздел «Транспорт» (см. **Fly Vehicle**)

### Транспорт (`Vehicle`)
- **Spawn Vehicle** — первый пункт раздела: 45 категорий и 325 моделей, а также страница **Recently Spawned**
- Repair Vehicle, Vehicle God Mode, Auto Repair, Vehicle Power, Top Speed (сток / x1.5 / x2 / x3),
  Vehicle Boost, Flip Vehicle
- **Reinforced Vehicle** — шины не прокалываются, колёса не ломаются, двигатель и бак не загораются
- **Drift Mode** — сниженное сцепление шин: машина уходит в управляемое скольжение
- Fly Vehicle, Auto Drive (машина едет сама), Drive to Waypoint (едет к точке маршрута)
- Full Beam (дальний свет), Keep Engine On (не глушить двигатель)
- Seatbelt, Vehicle Invisible, Delete Last Spawned
- Clean Vehicle, Fix Tyres, Stop Vehicle, Launch Vehicle, Enter Nearest Vehicle
- Open/Close Doors, Roll Windows Down/Up, Siren (выкл / только маячки / маячки со звуком),
  Next Radio Station

### Визуал и ESP (`Visuals & ESP`)
- **ESP: Pedestrians / Vehicles** — рамки вокруг ближайших пешеходов и транспорта: тёмная обводка,
  цветной контур, яркие уголки и засечка, заливка, полоса здоровья с бликом и подпись на тёмной
  плашке (тип, дистанция, здоровье). Плашки не наезжают друг на друга и не перекрывают рамку;
  обновление 4 раза в секунду, отрисовка в экранных координатах
- ESP: Show Health, ESP: Show Labels, ESP Range (50 / 100 / 150 / 250 / 400 м)
- **No Camera Shake** — убирает тряску камеры от взрывов, аварий и скорости
- **Crosshair** — прицел в центре экрана: Cross, Dot, Circle, Cross + Dot
- **Speedometer** — стеклянный спидометр в углу во время езды: скорость, название машины и её состояние
- Coords & Speed HUD — часы, координаты, курс, скорость и строка текущего транспорта

### Оружие (`Weapons & Aim`)
- Infinite Ammo, Infinite Reserve Ammo, **Rapid Fire**, Refill Ammo
- No Recoil, No Spread, Explosive Ammo, One Shot Kill, Perfect Accuracy
- **Give Weapon:** 15 категорий оружия

### Мир и NPC (`World & NPC`)
- **Weather** и **Time** — подменю внутри раздела (см. ниже)
- Dumb People, Disable NPC Reactions, Peds Flee, No Pedestrians, No Traffic
- Clear Area, Explosion Ahead
- Gravity, Game Speed, Night Vision, Thermal Vision

### Погода (`World & NPC → Weather`)
- Lock Weather, выбор погоды, **All Weather Types** (167 типов)
- Rain, Wind, Wind Direction (8 румбов), Waves
- Lightning Flash, Reset Weather

### Время (`World & NPC → Time`)
- Hour, Minute, Apply Time, Freeze Time
- Пресеты: Morning (08:00), Noon (12:00), Evening (20:00), Midnight (00:00)
- +1 Hour, +10 Minutes, -10 Minutes

### Деньги (`Player → Money`)
- Wallet Balance, Refresh Balance
- Add $250,000, Add $1,000,000, Add $5,000,000
- Cash Multiplier

### Телепорт (`Teleport`)
- **Teleport to Mission** — **149 точек старта миссий** из данных сюжета сборки 1.0.2.1
  (`include/missionlist.h`), разбитые на группы по буквам: `# / A-B`, `C`, `D-H`, `I-M`, `O-R`, `S-T`, `U-Z`.
  Выбор миссии безопасно телепортирует к ней (с ожиданием загрузки земли, как у точки маршрута),
  запоминает прошлое место для возврата и ставит **зелёную метку** на карте в точке старта миссии
- **Mission Points on Map** — переключатель: ставит **розовые точки** во всех 149 точках старта миссий,
  чтобы они были видны на карте; выключение убирает их
- **Clear Mission Pin** — убрать зелёную метку последней выбранной миссии
- Teleport to Waypoint, Return to Previous Spot, Cancel Teleport
- **3 сохранённых слота:** выбор слота, просмотр координат, Save Current Location,
  Teleport to Saved Location (координаты пишутся в `ViceCheats.ini`)

### Настройки (`Settings`)
- Language, Theme, UI Scale, Menu Opacity, Dim Background, Animations
- Header Clock, Show NEW Badges, Coords & Speed HUD (Speedometer также доступен на странице «Визуал и ESP»)
- **Active Effects Overlay** — список активных функций в правом верхнем углу при закрытом меню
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
3. Запустите игру. После загрузки появится уведомление `ViceCheats 1.2 loaded. Press F1.`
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

**Переключатели (47):** `god`, `semigod`, `focus`, `stamina`, `breath`, `nocops`, `dumbercops`, `gooddeeds`,
`invis`, `noragdoll`, `superjump`, `drunk`, `freeze`, `noclip`, `vgod`, `autorepair`, `vehreinforced`,
`drift`, `flyveh`, `seatbelt`, `vinvis`, `autodrive`, `fullbeam`, `keepengine`, `esppeds`, `espveh`,
`camshake`, `crosshair`, `speedo`, `infammo`, `infreserve`, `rapidfire`, `norecoil`, `nospread`,
`explosive`, `oneshot`, `accuracy`, `dumbpeople`, `npcignore`, `pedsflee`, `nopeds`, `notraffic`,
`nightvision`, `thermal`, `lockweather`, `freezetime`, `cashmult`.

**Действия (31):** `heal`, `repair`, `tpwaypoint`, `tpprev`, `saveloc`, `goloc`, `addcash`,
`cleararea`, `boost`, `flip`, `nearestcar`, `lightning`, `blink`, `tpfwd`, `tpup`, `bodyguards`,
`clean`, `refill`, `drivewp`, `cleancar`, `fixtyres`, `stopcar`, `opendoors`, `closedoors`,
`winopen`, `winclose`, `radionext`, `launchcar`, `siren`, `explode`, `panic`.

</details>

---

## Файл настроек `ViceCheats.ini`

Файл создаётся автоматически рядом с `ViceCheats.asi`. Пример:

```ini
# ViceCheats 1.2 settings (vunya100)
language=1
theme=4
ui_scale=1
opacity=0
dim_background=1
show_clock=1
show_badges=1
show_hud=0
show_speedo=0
active_list=1
autosave=1
animations=1
bind_noclip=113
bind_flyveh=114
loc1=123.450,-456.780,12.340
```

| Ключ | Значения | Описание |
| --- | --- | --- |
| `language` | `0` / `1` | `0` — English, `1` — Русский |
| `theme` | `0`–`11` | Индекс темы (порядок как в меню) |
| `ui_scale` | `0`–`2` | Мелкий / обычный / крупный интерфейс |
| `opacity` | `0`–`2` | Прозрачность фона: 85% / 92% / 100% |
| `dim_background`, `show_clock`, `show_badges`, `show_hud`, `show_speedo`, `active_list`, `autosave`, `animations` | `0` / `1` | Переключатели интерфейса (`speedometer` — синоним `show_speedo`; `active_list` — список активных функций) |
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
python build.py --release  # собрать и упаковать dist/ViceCheats-v1.2.zip
python tools/check_natives.py   # проверить, что все вызовы нативов есть в include/natives.h
```

Готовый `dist/ViceCheats.asi` скопируйте в `%LOCALAPPDATA%\VODKA\mods\`.

### Структура репозитория

```
build.py                 скрипт сборки (склейка + вызов Zig)
src/
  core/core1.txt…core6.txt   состояние, конфиг, нативы, функции, действия, движок клавиш, смена скинов
  ui/ui1.txt…ui6.txt         темы, страницы меню, ввод, отрисовка и анимации
  main.txt                   точка входа DllMain и главный цикл скрипта
include/
  natives.h                обёртки нативов (GTA VI NativeDB, CC BY 4.0)
  types.h, nativecaller.h  типы и вызов нативов ViceHook
  spawnlist.h, pedlist.h, weaponlist.h, weatherlist.h, missionlist.h   таблицы транспорта, персонажей, оружия, погоды и точек миссий
tools/check_natives.py     проверка используемых нативов
```

---

## Ограничения

- Только одиночная игра и сборка **1.0.2.1**; на других сборках часть функций может не работать.
- Трейнер не предназначен для онлайн-режимов.
- Некоторые функции (сирена, авто-вождение, ESP, макс. скорость) опираются на нативы, проверенные
  на сборке 1.0.2.1; на других версиях игры поведение не гарантируется. Если экранная проекция
  недоступна, ESP просто не рисуется и игра не затрагивается.
- Используйте на свой риск; делайте резервные копии сохранений.

---

## Лицензия и благодарности

- Код ViceCheats распространяется по лицензии **MIT** — см. [LICENSE](LICENSE).
- `include/natives.h` — база нативов GTA VI от ScriptHook VI под лицензией **CC BY 4.0**.
- Заголовки SDK и таблицы моделей/оружия/погоды основаны на **ViceHook** (MIT, © 2026 Ethan Aldrich).
- Подробности — в [NOTICE.md](NOTICE.md).

---

## English summary

**ViceCheats v1.2** is an open-source single-player trainer for **GTA VI (Xbox build 1.0.2.1)** running on
**VODKA + ViceHook 0.10.1+**. It features a cached, smooth animated dark UI, 12 themes, English/Russian
localisation, user-assigned keybinds (nothing is bound by default), 3 saved teleport slots, and 70+ cheats
covering player, movement, vehicles, weapons, NPCs, weather, time, money and teleportation — plus ESP boxes
for peds and vehicles (bright brackets, health bar, anti-overlap label plates), a custom crosshair, a glass
speedometer, an active-effects overlay, and arcade vehicle flight (W/S along the camera, SPACE/CTRL up/down,
SHIFT boost, smooth hover). New in this build: **Teleport to Mission** (149 mission start points in letter
groups, safe ground-snapping teleport, a green map pin at the chosen mission, and a **Mission Points on Map**
toggle that shows every mission start as a pink dot), **Skin Changer** inside Player (24 categories, 2715
character and animal models, Play as Nearest NPC / Wear their look, Back to My Own Character, save guard while
changed, survives an Insert reload), Infinite Breath, Rapid Fire, Reinforced Vehicle, Drift Mode, No Camera
Shake, Recruit Bodyguards, Teleport Forward/Up, and a consolidated main menu (Skin Changer and Money live in
Player, Spawn Vehicle and Fly Vehicle in Vehicle, Weather and Time in World & NPC).

- **Install:** copy `ViceCheats.asi` into `%LOCALAPPDATA%\VODKA\mods\`, start the game, press `F1`.
- **Controls:** `F1` toggle menu, arrows navigate/change, `Enter` select, `Esc` back; custom keys are set in
  `Settings → Keybinds` and work while the menu is closed.
- **Config:** `ViceCheats.ini` next to the ASI stores settings, keybinds and saved locations.
- **Build:** Python 3.9+ and Zig 0.17.x: `python build.py` → `dist/ViceCheats.asi`
  (set `ZIG` if `zig` is not in `PATH`).
- **License:** MIT (see [LICENSE](LICENSE)); third-party notices in [NOTICE.md](NOTICE.md).
- Single-player only. Not affiliated with Rockstar Games, Take-Two Interactive, VODKA or ViceHook.
