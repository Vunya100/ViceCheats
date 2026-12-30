# ViceCheats

**ViceCheats** — открытый трейнер для одиночной игры **GTA VI (Xbox-сборка 1.0.2.1)** под
[VODKA](https://vodka.build/) + **ViceHook 0.10.1+**. Анимированный интерфейс с вкладками и поиском по `F2`,
снежной темой по умолчанию, превью транспорта с реальными игровыми рендерами, русский и английский языки,
13 цветовых тем, 80+ функций, **изменение отношений** (Джейсон и Лусия, отношение NPC к игроку), **розыск на
6 звёзд**, ESP и HUD-оверлеи и собственные назначаемые клавиши (по умолчанию: F4 — невидимость,
F2 — ноклип при закрытом меню и поиск при открытом, F3 — лечение, Alt — ускорение транспорта).

- **Версия:** 1.4
- **GitHub / релизы:** https://github.com/Vunya100/ViceCheats/releases/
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
  часами и счётчиком страниц; подвал с чипами клавиш (`F2 Поиск`, `ENTER`, `ESC`, `Q/E`, `ВВЕРХ/ВНИЗ`) и
  кнопкой `F1 Закрыть`.
- **Вкладки категорий (v1.4):** на верхнем уровне меню под шапкой появляется лента вкладок: Main (Главная),
  Player (Игрок), Movement (Движение), Vehicle (Транспорт), Visuals (Визуал), Weapons (Оружие), World (Мир),
  Teleport (Телепорт), Settings (Настройки). Переключение — `Q`/`E` (также `PageUp`/`PageDown`, на геймпаде
  LB/RB); окно вкладок следует за активной, по краям — подсказки `Q`/`E`. Переключение вкладок мгновенное —
  без анимации слайда, затухания и каскада строк (анимации остались только при открытии меню и входе в
  подменю). `ESC` на любой вкладке сначала возвращает на «Главную», а на «Главной» закрывает меню. Вкладка
  «Главная» — прежняя страница со всеми разделами; при входе в подменю лента вкладок скрывается.
- **Поиск по F2 (v1.4):** нажмите `F2` при открытом меню — под шапкой появится строка поиска с курсором и
  счётчиком найденного. Запрос ищет без учёта регистра (латиница и кириллица; несколько слов — должны
  встретиться все) по названиям и описаниям всех страниц: функций, настроек, 45 категорий/325 машин, 24 групп/
  2715 скинов, 15 групп оружия, 167 погод и 149 миссий. Стрелки выбирают результат, `ENTER` открывает нужную
  страницу и выделяет найденную строку (в результате показан путь, например `Skin Changer → …`),
  `Backspace` удаляет символ, `Delete` очищает запрос, `ESC` или `F2` закрывают поиск. При закрытом меню
  `F2` по-прежнему переключает ноклип (`bind_noclip=113`); при открытом меню `F2` — только поиск.
- **Список активных функций** — компактная панель в правом верхнем углу с перечнем включённых
  функций, пока меню закрыто (включается в настройках, ключ `active_list`).
- **13 цветовых тем (v1.3):** новая светлая тема **«Снежная» / Snowfall** (по умолчанию, индекс `12`) —
  приятный светло-голубой фон, падающие снежинки внутри карточки и две гирлянды лампочек в шапке; плюс
  прежние 12 тёмных тем: Midnight Mint, Neon Violet, Crimson Night, Amber Dusk, Deep Ocean, Vice Rose,
  Graphite, Toxic Lime, Blood Moon, Sunset Drive, Arctic Frost, Royal Gold.
- **Превью транспорта (v1.3):** на страницах выбора транспорта (`Spawn Vehicle → категория`) и
  `Recently Spawned` карточка расширяется вправо (или влево при `Menu Side: справа`) и показывает
  выбранную модель: реальный игровой рендер из UI-текстур игры (`ttdb_ui.ttpf`, `GRID_SML_L_VEH_*`),
  имя модели и подпись «Игровой рендер». Для 47 моделей без арта (прицепы, поезда, инвалидная коляска и т.п.)
  выводится аккуратный зимний плейсхолдер с подписью «Нет игрового превью». Список остаётся слева у края
  экрана, панель превью — с внутренней стороны; описание и подвал не выходят за рамку карточки.
- Язык интерфейса и уведомлений: **English / Русский**.
- Масштаб интерфейса (мелкий / обычный / крупный), прозрачность карточки (85% / 92% / 100%),
  затемнение фона, часы в шапке (кэшируются, без вызовов каждый кадр), метки `NEW`, опциональный HUD
  с часами, координатами, курсом, скоростью и данными машины, а также стеклянный спидометр.
- **Сторона меню** (`Menu Side`): карточка открывается слева или справа (зеркальный слайд, описание
  и акценты остаются внутри рамки).
- Аккуратная отрисовка: тонкая внутренняя рамка по всем четырём сторонам карточки, деликатные
  разделители строк, тень под текстом выбранного пункта, зеркальная акцентная засечка справа у выбранной
  строки, блик на переключателях ON/OFF — всё строго внутри силуэта карточки, без полос в шапке.
- Снежная тема (v1.3): 40 детерминированных снежинок (точки и звёздочки) плавно опускаются в теле
  карточки, в шапке над текстом висят две провисающие нити гирлянд по 5 мерцающих лампочек; контент шапки
  сдвинут вниз на высоту гирлянд, гирлянды и снежинки не выходят за скруглённую рамку. При выключенных
  анимациях снег и лампочки статичны.
- Светлая тема использует собственные чернила (тёмно-синий текст, мягкие белые подложки, синие тени);
  все 12 тёмных тем выглядят как прежде.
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
- **Wanted Stars 0–6** (`NEW`, v1.4) — розыск теперь до **6 звёзд** (в игре 6 звёзд, а не 5): поднят лимит
  в установке звёзд, в `No Cops` (сохранение и восстановление максимума) и в подсказках
- Always Good Deeds, Invisible, No Ragdoll
- **No Fall Damage** (`NEW`) — запоминает здоровье до падения и возвращает его после приземления, урон от падения с любой высоты не остаётся
- **Force Parachute** (`NEW`) — принудительно раскрывает парашют в первую же секунду свободного падения
- **Clear Wanted** (`NEW`) — одно нажатие сбрасывает все звёзды розыска (и синхронизирует строку Wanted Stars)
- **Skin Changer** и **Money** — внутри раздела «Игрок» (см. ниже)

### Отношения (`Player → Relationships`, `NEW`)
- **Relationship Score** — текущий балл отношений Джейсона и Лусии, 0–100 (`VI_GET_LEADS_RELATIONSHIP_VALUE`)
- **Story Tier** — стадия, которую показывает игра: Running on Empty (1/4), Not So Hot (2/4),
  Crazy in Love (3/4), Hot Together (4/4) (`VI_GET_RELATIONSHIP_STAGE`)
- **Script Level** — уровень 0/1/2, который читают скрипты сюжета (`VI_GET_LEADS_RELATIONSHIP_LEVEL`)
- **Story Range** (`NEW`) — какие рамки балла сейчас разрешает сюжет и стоят ли флаги «изменения выключены» /
  «заблокировано» (поля `range_low`, `range_high`, changes-off и blocked объекта отношений). Если объект ещё не
  создан игрой, строка показывает «ещё нет данных»
- **Set Score** — меняет общий балл отношений шагом 10 (0…100, `VI_SET_LEADS_RELATIONSHIP_VALUE`). Перед вызовом
  игра сама снимает блокировку и расширяет сюжетные рамки объекта отношений до 0…100 (иначе игра молча игнорирует
  значение вне рамок или при включённых флагах), затем читает значение обратно и при отказе записывает его в объект
  напрямую; результат проверяется по факту принятого игрой значения
- **Relationship Tier Preset** — переключает стадию 1/4 → 2/4 → 3/4 → 4/4 («На честном слове», «Не так уж
  горячо», «Без памяти», «Не разлей вода») и выставляет соответствующий балл (`VI_SET_LEADS_RELATIONSHIP_VALUE`,
  затем `VI_SET_RELATIONSHIP_STAGE`; рамки и блокировка снимаются, стадия читается обратно)
- **Toward Jason / Toward Lucia** — отношение второго героя к Джейсону и к Лусии по отдельности, 0…100 шагом 10
  (`VI_SET_CHARACTER_RELATIONSHIP_VALUE`, `joaat("jason")` / `joaat("lucia")`)
- **Lock Relationship** — фиксирует отношения на текущем уровне (`VI_LOCK_RELATIONSHIP`); отдельного натива для
  снятия блокировки нет, но `Set Score` и пресет стадии перед записью сами снимают флаги изменений в объекте
  отношений (либо блокировка снимается перезагрузкой сохранения)
- **NPCs toward Player / Player toward NPCs** — как пешеходы, банды, охрана и полиция относятся к игроку и как
  игрок относится к ним: Adore (companion) / Respect / Like / Neutral / Dislike / Hostile (hate) — в русском
  интерфейсе «Обожают (друзья)», «Уважают», «Нравятся», «Нейтрально», «Не любят», **«Злые (ненавидят)»**.
  Меняются группы отношений педов через `SET_RELATIONSHIP_BETWEEN_GROUPS`: именованные группы (`CIVMALE`,
  `CIVFEMALE`, `GANG1`…`GANG3`, `SECURITY_GUARD`, `COP`, `ARMY`, `PRIVATE_SECURITY`, `AMBIENT_GANG_*`) и
  реальные группы ближайших педов (`GET_PED_RELATIONSHIP_GROUP_HASH` / `..._DEFAULT_HASH`), а также группа
  игрока. Выбранное отношение периодически (раз в 2 с) применяется заново, чтобы охватывать и новые группы.
  **Reset NPC Attitude** возвращает всем группам нейтральное отношение; Panic, «Reset Everything» и выгрузка
  плагина сбрасывают изменённые группы сами
- **Криминальный профиль** (Профессионал, Закалённый, Жестокий, Психопат, Неисправимый) в сборке 1.0.2.1 нельзя
  прочитать или изменить нативами — строка в меню показывает «не меняется». Для злых и непримиримых NPC
  используйте `NPCs toward Player → Hostile (hate)`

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
- **Fast Swim** (`NEW`) — плавание примерно в 1.75 раза быстрее (учитывает и Run Speed)
- **Slow Fall** (`NEW`) — плавное снижение пешком: скорость падения ограничена, игрок мягко опускается на землю
- **Teleport Down (25 м)** (`NEW`) — опускает игрока или транспорт на 25 метров вниз, но никогда ниже поверхности земли
- Полёт на транспорте вынесен в раздел «Транспорт» (см. **Fly Vehicle**)

### Транспорт (`Vehicle`)
- **Spawn Vehicle** — первый пункт раздела: 45 категорий и 325 моделей, а также страница **Recently Spawned**;
  в списках моделей и в «Недавно заспавненных» показывается панель **превью транспорта** (v1.3) с
  реальным игровым рендером выбранной модели (278 моделей с артом, 47 — с плейсхолдером)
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
- **Lock / Unlock Doors** (`NEW`) — блокирует двери текущего (или последнего используемого) транспорта;
  состояние переприменяется каждые полсекунды, пока включено
- **Kick Everyone Out** (`NEW`) — принудительно высаживает всех пассажиров из текущего транспорта
- **Delete Last Vehicle** (`NEW`) — удаляет последний транспорт, которым вы пользовались (сначала выйдите из него)

### Визуал и ESP (`Visuals & ESP`)
- **ESP: Pedestrians / Vehicles** — рамки вокруг ближайших пешеходов и транспорта: тёмная обводка,
  цветной контур, яркие уголки и засечка, заливка, полоса здоровья с бликом и подпись на тёмной
  плашке (тип, дистанция, здоровье). Плашки не наезжают друг на друга и не перекрывают рамку;
  обновление 4 раза в секунду, отрисовка в экранных координатах
- ESP: Show Health, ESP: Show Labels, ESP Range (50 / 100 / 150 / 250 / 400 м)
- **ESP: Snaplines** (`NEW`) — тонкие линии от нижнего центра экрана к нижней грани каждой рамки ESP
  (цвет по типу цели, тёмная подложка для читаемости; ключ `esp_snaplines` в `ViceCheats.ini`)
- **No Camera Shake** — убирает тряску камеры от взрывов, аварий и скорости
- **Crosshair** — прицел в центре экрана: Cross, Dot, Circle, Cross + Dot
- **Speedometer** — стеклянный спидометр в углу во время езды: скорость, название машины и её состояние
- Coords & Speed HUD — часы, координаты, курс, скорость и строка текущего транспорта

### Оружие (`Weapons & Aim`)
- Infinite Ammo, Infinite Reserve Ammo, **Rapid Fire**, Refill Ammo
- No Recoil, No Spread, Explosive Ammo, One Shot Kill, Perfect Accuracy
- **Give Weapon:** 15 категорий оружия
- **Give All Weapons** (`NEW`) — постепенно выдаёт всё оружие из списка по одному (по одному предмету
  за тик, с уведомлением о количестве выданного и недоступного; повторное нажатие во время выдачи игнорируется)
- **Refill All Ammo** (`NEW`) — пополняет магазины всего имеющегося оружия (`SET_AMMO_IN_CLIP`) и запас
  оружия в руках

### Мир и NPC (`World & NPC`)
- **Weather** и **Time** — подменю внутри раздела (см. ниже)
- Dumb People, Disable NPC Reactions, Peds Flee, No Pedestrians, No Traffic
- **Freeze Nearby NPCs** (`NEW`) — замораживает пешеходов в радиусе 45 м (до 96 целей); новые NPC рядом
  замораживаются автоматически каждые полсекунды; при выключении, Panic или выгрузке все размораживаются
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
- **Teleport Down (25 м)** (`NEW`) — на 25 метров вниз с проверкой земли (не ниже поверхности)
- **Teleport to Nearest Vehicle** (`NEW`) — безопасный телепорт к ближайшему транспорту в радиусе 100 м
  (в точку сбоку от машины, с ожиданием загрузки земли)
- **3 сохранённых слота:** выбор слота, просмотр координат, Save Current Location,
  Teleport to Saved Location (координаты пишутся в `ViceCheats.ini`)

### Настройки (`Settings`)
- Language, Theme, UI Scale, Menu Opacity, **Menu Side** (`NEW`: слева / справа), Dim Background, Animations
- Header Clock, Show NEW Badges, Coords & Speed HUD (Speedometer также доступен на странице «Визуал и ESP»)
- **Active Effects Overlay** — список активных функций в правом верхнем углу при закрытом меню
- **Keybinds** — назначение клавиш (см. ниже), сброс всех клавиш
- Auto-save, Save Settings Now, Reset Settings
- **Reset Everything** (`NEW`) — выключает все функции, сбрасывает настройки, клавиши, сохранённые места
  и недавние спавны к стандартным (в отличие от Reset Settings, который не трогает клавиши и места)
- **About ViceCheats** — версия, автор, **GitHub — https://github.com/Vunya100/ViceCheats/releases/**,
  версия ViceHook, сборка игры, количество тем, файл настроек, подсказка по клавишам

### Паника
- **Panic: Turn Everything Off** в главном меню — мгновенно выключает все активные функции и
  возвращает состояние игры (а также доступна как действие для привязки клавиши).

---

## Установка

1. Установите [VODKA](https://vodka.build/) и `ViceHook.dll` (0.10.1 или новее) в папку `mods`:
   `%LOCALAPPDATA%\VODKA\mods\`.
2. Скопируйте `ViceCheats.asi` из раздела **Releases** (или из `dist/` после сборки) в ту же папку `mods`.
   Для превью транспорта скопируйте рядом папку `ViceCheats\previews\vehicles\` со всеми 279 PNG
   (в архиве релиза она уже лежит в нужном месте: `mods\ViceCheats\previews\vehicles\`). Без неё меню
   работает как обычно, а на месте рендера показывается аккуратный векторный плейсхолдер.
3. Запустите игру. После загрузки появится уведомление `ViceCheats 1.4 loaded. Press F1.`
4. Нажмите **F1**, чтобы открыть или закрыть меню. Вкладки переключаются `Q`/`E`, поиск по всем страницам
   открывается клавишей `F2` при открытом меню.

При первом сохранении рядом с `ViceCheats.asi` создаётся `ViceCheats.ini`.

---

## Управление

| Клавиша | Действие |
| --- | --- |
| `F1` | Открыть / закрыть меню (зафиксировано, не переназначается) |
| `Q` / `E` | Переключить вкладку на верхнем уровне (`PageUp`/`PageDown`, геймпад LB/RB) |
| `F2` | Поиск по всем страницам при открытом меню; при закрытом меню — ноклип (`bind_noclip=113`) |
| `UP` / `DOWN` | Перемещение по пунктам (и по результатам поиска) |
| `LEFT` / `RIGHT` | Изменить значение: переключатель, выбор, ползунок |
| `ENTER` | Выбрать пункт / выполнить действие / открыть подменю / открыть результат поиска |
| `ESC` | Назад на уровень / на вкладке — на «Главную» / закрыть поиск / закрыть меню |
| `Backspace` / `Delete` | В поиске: удалить символ / очистить запрос |
| Геймпад | D-Pad — навигация, A — выбрать, B — назад, LB/RB — вкладки |

### Свои клавиши (Keybinds)

- В меню: **Настройки → Клавиши** (`Settings → Keybinds`).
- Выберите функцию или действие, нажмите `ENTER` — откроется окно **«Назначение клавиши»**.
- Нажмите нужную клавишу: она будет назначена. `ESC` — отмена, `DELETE` или `BACKSPACE` — очистить.
- `F1` зарезервирована за меню; кнопки геймпада не назначаются.
- Одна клавиша — одна привязка: если клавиша уже была занята, она снимается с прошлой функции.
- **Клавиши по умолчанию (v1.3):** `F4` — Невидимость (`invis`), `F2` — Ноклип (`noclip`), `F3` — Лечение
  (`heal`), `Alt` — Ускорение транспорта (`boost`). Остальные действия по умолчанию не назначены.
  Привязанные клавиши работают при **закрытом** меню: переключатели включают/выключают функцию,
  действия выполняются сразу. В v1.4 при **открытом** меню `F2` открывает поиск (привязка `bind_noclip=113`
  при этом не меняется и снова работает, как только меню закрыто).
- Привязки сохраняются в `ViceCheats.ini` как `bind_<id>=<виртуальный код клавиши>` и загружаются при старте.
  Явное `bind_<id>=0` очищает даже клавишу по умолчанию, отсутствие ключа — возвращает стандартную.
- **Reset All Keybinds** возвращает стандартные клавиши (`F4`, `F2`, `F3`, `Alt`) и убирает все остальные.

<details>
<summary>ID для <code>bind_</code> (для ручного редактирования INI)</summary>

**Переключатели (54):** `god`, `semigod`, `focus`, `stamina`, `breath`, `nocops`, `dumbercops`, `gooddeeds`,
`invis`, `noragdoll`, `superjump`, `drunk`, `freeze`, `noclip`, `vgod`, `autorepair`, `vehreinforced`,
`drift`, `flyveh`, `seatbelt`, `vinvis`, `autodrive`, `fullbeam`, `keepengine`, `esppeds`, `espveh`,
`camshake`, `crosshair`, `speedo`, `infammo`, `infreserve`, `rapidfire`, `norecoil`, `nospread`,
`explosive`, `oneshot`, `accuracy`, `dumbpeople`, `npcignore`, `pedsflee`, `nopeds`, `notraffic`,
`nightvision`, `thermal`, `lockweather`, `freezetime`, `cashmult`, `nofalldamage`, `parachute`,
`fastswim`, `slowfall`, `doorslock`, `espsnaplines`, `freezenpcs`.

**Действия (38):** `heal`, `repair`, `tpwaypoint`, `tpprev`, `saveloc`, `goloc`, `addcash`,
`cleararea`, `boost`, `flip`, `nearestcar`, `lightning`, `blink`, `tpfwd`, `tpup`, `bodyguards`,
`clean`, `refill`, `drivewp`, `cleancar`, `fixtyres`, `stopcar`, `opendoors`, `closedoors`,
`winopen`, `winclose`, `radionext`, `launchcar`, `siren`, `explode`, `panic`, `clearwanted`, `tpdown`,
`tpnearestcar`, `kickall`, `deletelastcar`, `giveall`, `refillall`.

</details>

---

## Файл настроек `ViceCheats.ini`

Файл создаётся автоматически рядом с `ViceCheats.asi`. Пример:

```ini
# ViceCheats 1.4 settings (vunya100)
language=1
theme=12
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
menu_side=0
esp_snaplines=1
bind_invis=115
bind_noclip=113
bind_heal=114
bind_boost=18
loc1=123.450,-456.780,12.340
```

| Ключ | Значения | Описание |
| --- | --- | --- |
| `language` | `0` / `1` | `0` — English, `1` — Русский |
| `theme` | `0`–`12` | Индекс темы (порядок как в меню); `12` — «Снежная» (по умолчанию), `0`–`11` — прежние тёмные темы |
| `ui_scale` | `0`–`2` | Мелкий / обычный / крупный интерфейс |
| `opacity` | `0`–`2` | Прозрачность фона: 85% / 92% / 100% |
| `dim_background`, `show_clock`, `show_badges`, `show_hud`, `show_speedo`, `active_list`, `autosave`, `animations` | `0` / `1` | Переключатели интерфейса (`speedometer` — синоним `show_speedo`; `active_list` — список активных функций) |
| `menu_side` | `0` / `1` | Сторона экрана для меню: `0` — слева, `1` — справа |
| `esp_snaplines` | `0` / `1` | Линии от нижнего центра экрана к рамкам ESP |
| `bind_<id>` | `0`–`255` | Виртуальный код клавиши Windows (например, `113` = F2: ноклип при закрытом меню, поиск при открытом); отсутствие ключа = не назначено (для `invis`, `noclip`, `heal`, `boost` — стандартная клавиша), `0` — явно снято |
| `loc1`–`loc3` | `x,y,z` | Сохранённые координаты телепорта |

**Совместимость с INI прошлых версий (v1.4).** Конфиги прошлых версий читаются как есть: все ключи,
включая `bind_*`, `loc1`–`loc3` и `esp_*`, сохраняются. Если в файле стоит старая строка-заголовок
`# ViceCheats <версия> settings` версии **старше 1.3** (например, `1.1.2` или `1.2`) и `theme=0` (прежняя
тема по умолчанию Midnight Mint), то при загрузке выбирается светлая тема «Снежная» (`theme=12`). Любой
другой старый индекс `theme=1…11` указывает на ту же тему, что и раньше. Конфиги 1.3 и новее не мигрируются:
явно выбранный `theme=0` (Midnight Mint) в них остаётся как есть. При сохранении из 1.4 в файл пишется
заголовок `# ViceCheats 1.4 settings`.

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
python build.py --release  # собрать и упаковать dist/ViceCheats-v1.4.zip
python tools/check_natives.py   # проверить, что все вызовы нативов есть в include/natives.h
```

Готовый `dist/ViceCheats.asi` скопируйте в `%LOCALAPPDATA%\VODKA\mods\`, а папку `assets/previews/vehicles`
(она же лежит в архиве релиза как `ViceCheats/previews/vehicles`) — в `%LOCALAPPDATA%\VODKA\mods\ViceCheats\previews\vehicles\`.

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
assets/previews/vehicles/  279 PNG 384x192: 278 превью GRID_SML_L_VEH_* + placeholder.png (упаковываются в архив как ViceCheats/previews/vehicles/)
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
- Заголовки SDK и таблицы моделей/оружия/погоды основаны на **ViceHook** (MIT); превью транспорта
  получены из игровых UI-текстур (`ttdb_ui.ttpf`).
- Подробности и тексты сторонних лицензий — в [NOTICE.md](NOTICE.md) и [LICENSE](LICENSE).

---

## Что нового в 1.4

- **Отношения (`Player → Relationships`, метка `NEW`):**
  - `Relationship Score` (0–100), `Story Tier` (1/4…4/4), `Script Level` (0–2), `Story Range` (рамки сюжета и
    флаги changes-off/blocked) — чтение текущих значений;
  - `Set Score` — изменение общего балла отношений Джейсона и Лусии шагом 10 (`VI_SET_LEADS_RELATIONSHIP_VALUE`);
    перед вызовом снимаются флаги changes-off/blocked и рамки расширяются до 0…100, значение читается обратно
    (и при отказе игры пишется в объект отношений напрямую) — теперь изменение реально применяется в игре;
  - `Relationship Tier Preset` — переключение стадии сюжета 1/4 → 2/4 → 3/4 → 4/4 с подбором соответствующего
    балла (`VI_SET_LEADS_RELATIONSHIP_VALUE`, затем `VI_SET_RELATIONSHIP_STAGE`, с проверкой чтением);
  - `Toward Jason` / `Toward Lucia` — чувства второго героя к каждому из героев по отдельности, 0–100 шагом 10
    (`VI_SET_CHARACTER_RELATIONSHIP_VALUE`);
  - `Lock Relationship` — фиксация отношений на текущем уровне (`VI_LOCK_RELATIONSHIP`); `Set Score` и пресет
    стадии снимают флаги изменений перед записью;
  - `NPCs toward Player` / `Player toward NPCs` — отношение групп NPC (пешеходы, банды, охрана, полиция) к
    игроку и игрока к ним: Adore (companion), Respect, Like, Neutral, Dislike, **Hostile (hate)** («Злые
    (ненавидят)»); кроме именованных групп учитываются реальные группы ближайших педов, отношение периодически
    переприменяется; `Reset NPC Attitude` и Panic возвращают нейтральное отношение;
  - строка `Criminal Profile` честно сообщает, что криминальный профиль (Профессионал … Неисправимый) в сборке
    1.0.2.1 нативами не меняется.
- **Розыск на 6 звёзд:** `Wanted Stars` теперь переключается 0–6 (в игре 6 звёзд, а не 5); поднят лимит в
  `setWantedStars`, в `No Cops` (сохранение/восстановление максимума) и в подсказках; строка отмечена `NEW`.
- **Вкладки категорий:** на верхнем уровне меню под шапкой — лента вкладок Main, Player, Movement, Vehicle,
  Visuals, Weapons, World, Teleport, Settings; переключение `Q`/`E` (также `PageUp`/`PageDown`, геймпад LB/RB),
  **без анимации перехода** (страница и строки появляются сразу, без слайда, затухания и каскада);
  `ESC` с вкладки возвращает на «Главную», на «Главной» закрывает меню; подменю открываются как раньше.
- **Поиск по `F2`:** при открытом меню `F2` открывает строку поиска; индекс строится один раз на язык по всем
  страницам (функции, настройки, 325 машин, 2715 скинов, 15 групп оружия, 167 погод, 149 миссий), запрос ищет
  без учёта регистра (латиница и кириллица, несколько слов), результаты показывают путь по меню; `ENTER`
  открывает страницу и выделяет найденную строку; `Backspace` удаляет символ, `Delete` очищает запрос,
  `ESC`/`F2` закрывают поиск. При закрытом меню `F2` по-прежнему ноклип (`bind_noclip=113` не изменён).
- **INI:** конфиги 1.3 и новее больше не мигрируют `theme=0` в «Снежную» (миграция только для заголовков
  старше 1.3); версия в заголовке и уведомлении — `1.4`.
- В подвале меню добавлены чипы `F2 Поиск` и `Q/E Вкладки`, обновлены подсказки на страницах «О меню» и
  «Клавиши», в шапке — чип версии `1.4`.

---

## Что нового в 1.3

- **Превью транспорта:** в списках `Spawn Vehicle → <категория>` и `Recently Spawned` карточка расширяется
  на панель превью (0.210 масштаба), показывающую выбранную модель: реальный игровой рендер 384×192 из
  `ttdb_ui.ttpf` (278 моделей), зимний плейсхолдер для 47 моделей без арта, имя модели и подпись
  «Игровой рендер» / «Нет игрового превью». Картинки декодирует ViceHook (`createTexture`/`drawImage`,
  0.10.1+), пути кэшируются, при отсутствии папки `previews` рисуется векторный плейсхолдер.
- **Снежная тема по умолчанию:** светлая тема «Снежная» (индекс `12`) с 40 снежинками в теле карточки и
  двумя гирляндами лампочек в шапке; 12 прежних тёмных тем сохранены, всего тем 13.
- **Совместимость INI:** старый `theme=0` из конфигов 1.1.2 и старше автоматически становится «Снежной»,
  остальные ключи и бинды не трогаются (подробнее — в разделе про `ViceCheats.ini`).
- **Клавиши по умолчанию:** `F4` — Невидимость, `F2` — Ноклип, `F3` — Лечение, `Alt` — Ускорение
  транспорта; `Reset All Keybinds` возвращает именно их, явное `bind_<id>=0` снимает клавишу навсегда.
- **Исправленные баги:**
  - заголовок страницы больше не наезжает на название и чип версии в шапке (длинные заголовки вроде
    «Телепорт к миссиям» аккуратно укорачиваются под свободное место);
  - `No Fall Damage` при выключении и быстром включении мог восстановить устаревшее (завышенное) здоровье —
    базовое здоровье теперь сбрасывается сразу при выключении функции;
  - снятая клавиша по умолчанию (`bind_x=0`) не сохранялась в INI и возвращалась после перезапуска — теперь
    явный ноль пишется в файл;
  - `Reset Everything` / `Reset All Keybinds` теперь восстанавливают стандартные клавиши, а не оставляют
    все действия без привязки;
  - светлая тема получила собственные цвета текста, подложек, теней, скроллбара, спидометра, HUD и
    списка активных функций (раньше белый текст и тёмные подложки были зашиты под тёмные темы);
  - панель превью и описание на страницах с превью не выходят за рамку карточки при любой стороне меню
    (`Menu Side: слева / справа`), ширина списка остаётся прежней.

---

## English summary

**ViceCheats v1.4** is an open-source single-player trainer for **GTA VI (Xbox build 1.0.2.1)** running on
**VODKA + ViceHook 0.10.1+**. It features a cached, smooth animated UI with category **tabs** (`Q`/`E`) and
live **`F2` search** across every page, a default light-blue **Snowfall** theme alongside the 12 classic dark
themes (13 total), real in-game **vehicle previews** (renders from the game's own UI textures,
`ttdb_ui.ttpf` / `GRID_SML_L_VEH_*`: 278 models with art, 47 with a winter placeholder) on the vehicle spawn and
Recently Spawned pages, English/Russian localisation, default keybinds (`F4` Invisible, `F2` Noclip while the
menu is closed / Search while it is open, `F3` Heal, `Alt` Vehicle Boost) plus user-assigned keys, 3 saved
teleport slots, and 80+ cheats covering player, movement, vehicles, weapons, NPCs, weather, time, money and
teleportation — plus ESP boxes for peds and vehicles, a custom crosshair, a glass speedometer, an
active-effects overlay, and arcade vehicle flight.
**New in v1.4:** **Relationships** page inside Player — Jason & Lucia relationship score (`Set Score`),
story tier presets (1/4 Running on Empty … 4/4 Hot Together), each lead's side toward the other
(`Toward Jason` / `Toward Lucia`), `Lock Relationship`, plus **NPC attitude** (how pedestrians, gangs, security
and police treat the player and vice versa: Adore, Respect, Like, Neutral, Dislike, Hostile/hate) with an
automatic reset on Panic; the criminal profile itself cannot be changed by natives on build 1.0.2.1 and the
menu says so. **6-star wanted level** (`Wanted Stars` 0–6 everywhere, including `No Cops`). Category **tabs**
on the top level (Main, Player, Movement, Vehicle, Visuals, Weapons, World, Teleport, Settings) switched with
`Q`/`E`; `ESC` on a tab returns to Main first. **F2 search** builds a per-language index of all pages
(features, settings, 325 vehicles, 2715 skins, 15 weapon groups, 167 weather types, 149 missions), matches
case-insensitively in Latin and Cyrillic with multi-word queries, shows the page path in results, and `ENTER`
jumps to the page with the found row selected. INI configs from 1.3+ keep an explicit `theme=0` (Midnight
Mint); only headers older than 1.3 are migrated to Snowfall.
Also included from earlier builds: **New in v1.3** — vehicle preview panel (real renders via ViceHook
`createTexture`/`drawImage`, placeholder for models without art, vector fallback when the
`ViceCheats\previews\vehicles` folder is missing); Snowfall theme as the default (index 12); default keybinds
restored by `Reset All Keybinds` and explicitly cleared keys persisted as `bind_<id>=0`; bug fixes for long
page titles, No Fall Damage and light-theme inks. Earlier: **Teleport to Mission** (149 mission start points
in letter groups, safe ground-snapping teleport, green map pin, **Mission Points on Map** pink dots),
**Skin Changer** inside Player (24 categories, 2715 models, save guard, survives reload), 45 vehicle
categories / 325 spawn models, 167 weather types, 15 weapon groups, Infinite Breath, Rapid Fire, Reinforced
Vehicle, Drift Mode, No Camera Shake, Recruit Bodyguards, No Fall Damage, Force Parachute, Clear Wanted, Fast
Swim, Slow Fall, Teleport Down, Lock / Unlock Doors, Kick Everyone Out, Delete Last Vehicle, ESP: Snaplines,
Give All Weapons, Refill All Ammo, Freeze Nearby NPCs, Teleport to Nearest Vehicle, Menu Side, Reset
Everything, and the About page with the dedicated **GitHub** row
(**https://github.com/Vunya100/ViceCheats/releases/**).
Also included from earlier builds: **Teleport to Mission** (149 mission start points in letter groups, safe
ground-snapping teleport, green map pin, **Mission Points on Map** pink dots), **Skin Changer** inside Player
(24 categories, 2715 models, save guard, survives reload), 45 vehicle categories / 325 spawn models, 167
weather types, 15 weapon groups, Infinite Breath, Rapid Fire, Reinforced Vehicle, Drift Mode, No Camera
Shake, Recruit Bodyguards, No Fall Damage, Force Parachute, Clear Wanted, Fast Swim, Slow Fall, Teleport
Down, Lock / Unlock Doors, Kick Everyone Out, Delete Last Vehicle, ESP: Snaplines, Give All Weapons, Refill
All Ammo, Freeze Nearby NPCs, Teleport to Nearest Vehicle, Menu Side, Reset Everything, and the About page
with the dedicated **GitHub** row (**https://github.com/Vunya100/ViceCheats/releases/**).

- **Install:** copy `ViceCheats.asi` into `%LOCALAPPDATA%\VODKA\mods\` and the `ViceCheats\previews\vehicles\`
  folder (shipped in the release zip) into the same `mods` folder, start the game, press `F1`.
- **Controls:** `F1` toggle menu, `Q`/`E` switch category tabs, `F2` opens search while the menu is open
  (with the menu closed `F2` still toggles Noclip), arrows navigate/change, `Enter` select, `Esc` back, in search
  `Backspace` deletes and `Delete` clears; default keys `F4` Invisible, `F2` Noclip, `F3` Heal, `Alt` Vehicle
  Boost; custom keys are set in `Settings → Keybinds` and work while the menu is closed.
- **Config:** `ViceCheats.ini` next to the ASI stores settings, keybinds and saved locations (configs older
  than 1.3 are migrated: `theme=0` becomes Snowfall `theme=12`; 1.3+ configs keep any theme including
  `theme=0`).
- **Build:** Python 3.9+ and Zig 0.17.x: `python build.py --release` → `dist/ViceCheats-v1.4.zip`
  (set `ZIG` if `zig` is not in `PATH`).
- **License:** MIT (see [LICENSE](LICENSE)); third-party notices in [NOTICE.md](NOTICE.md).
- Single-player only. Not affiliated with Rockstar Games, Take-Two Interactive, VODKA or ViceHook.
