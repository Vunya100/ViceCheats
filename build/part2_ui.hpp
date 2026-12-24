// ViceCheats - UI, themes, pages and input handling (v0.2, by vunya100).
// Coordinates are 0..1 of the window (ViceHook overlay): origin top-left.

#pragma once

// ---------------------------------------------------------------------------
// Themes (all dark; the accent and surfaces come from here)
// ---------------------------------------------------------------------------
struct Theme {
    const char* nameEn;
    const char* nameRu;
    uint32_t bg;
    uint32_t header;
    uint32_t sel;
    uint32_t accent;
    uint32_t text;
    uint32_t dim;
    uint32_t soft;
};

static const Theme kThemes[] = {
    {"Midnight Mint", "Тёмная мята", 0x0A0E14FF, 0x111925FF, 0x173A36FF, 0x2EE6A8FF, 0xE6EDF5FF, 0x8494A8FF, 0xB8C6D6FF},
    {"Neon Violet", "Неоновая фиалка", 0x0B0916FF, 0x16122AFF, 0x2A2152FF, 0xB388FFFF, 0xECE8FFFF, 0x8F88ABFF, 0xC6BFE3FF},
    {"Crimson Night", "Багровая ночь", 0x120A0EFF, 0x211118FF, 0x3D1B27FF, 0xFF5A6EFF, 0xF5E6EAFF, 0xA58B93FF, 0xD9BEC6FF},
    {"Amber Dusk", "Янтарные сумерки", 0x100E0AFF, 0x201B11FF, 0x3A2C15FF, 0xFFB547FF, 0xF5EEDFFF, 0xA89B85FF, 0xD9CFBCFF},
    {"Deep Ocean", "Глубокий океан", 0x08101AFF, 0x0F1E30FF, 0x163650FF, 0x4FC3F7FF, 0xE4F1FAFF, 0x86A0B5FF, 0xB9D1E2FF},
    {"Vice Rose", "Vice Rose", 0x100A18FF, 0x20112EFF, 0x3B1A4AFF, 0xFF4FD8FF, 0xF5E8FAFF, 0xA08DAEFF, 0xD7C2E3FF},
    {"Graphite", "Графит", 0x0D0F12FF, 0x181B20FF, 0x2B313BFF, 0xE6EDF3FF, 0xF2F5F8FF, 0x8D97A3FF, 0xC2CAD3FF},
    {"Toxic Lime", "Токсичный лайм", 0x0A100BFF, 0x132115FF, 0x1F3A22FF, 0xB6FF3BFF, 0xEDF5E1FF, 0x8FA784FF, 0xC5D6BAFF},
    {"Blood Moon", "Кровавая луна", 0x140A0AFF, 0x251313FF, 0x431B1BFF, 0xFF4747FF, 0xF7E6E6FF, 0xAE8A8AFF, 0xDFBEBEFF},
};
static_assert(sizeof(kThemes) / sizeof(kThemes[0]) == kThemeCount, "theme table size");

static const Theme& currentTheme() { return kThemes[clampi(C.theme, 0, kThemeCount - 1)]; }
static const char* themeName(int i) {
    i = clampi(i, 0, kThemeCount - 1);
    return g_language == 1 ? kThemes[i].nameRu : kThemes[i].nameEn;
}

static const float kUiScales[] = {0.90f, 1.0f, 1.12f};
static const char* const kUiScaleNamesEn[] = {"Small (90%)", "Normal (100%)", "Large (112%)"};
static const char* const kUiScaleNamesRu[] = {"Мелкий (90%)", "Обычный (100%)", "Крупный (112%)"};
static const float kOpacityPct[] = {85.0f, 92.0f, 100.0f};
static const char* const kOpacityNamesEn[] = {"85%", "92%", "100%"};
static const char* const kOpacityNamesRu[] = {"85%", "92%", "100%"};

static const char* uiScaleName(int i) {
    i = clampi(i, 0, 2);
    return g_language == 1 ? kUiScaleNamesRu[i] : kUiScaleNamesEn[i];
}
static const char* opacityName(int i) {
    i = clampi(i, 0, 2);
    return g_language == 1 ? kOpacityNamesRu[i] : kOpacityNamesEn[i];
}
static inline float uiScale() { return kUiScales[clampi(C.uiScale, 0, 2)]; }

// ---------------------------------------------------------------------------
// Text measuring helpers (cached: getTextWidth builds a DirectWrite layout)
// ---------------------------------------------------------------------------
static std::unordered_map<int, std::unordered_map<std::string, float>> g_wcache;

static float textW(const char* s, float size) {
    if (!s || !*s) return 0.0f;
    const int sk = static_cast<int>(std::lround(size * 100000.0f));
    auto outer = g_wcache.find(sk);
    if (outer != g_wcache.end()) {
        auto it = outer->second.find(s);
        if (it != outer->second.end()) return it->second;
    }
    float w = pGetTextWidth ? pGetTextWidth(s, size) : 0.0f;
    if (w > 0.0f) {
        auto& m = g_wcache[sk];
        if (m.size() > 6000) m.clear();
        m.emplace(s, w);
        return w;
    }
    // Fallback estimate for a 16:9 window (size is a fraction of height, result of width).
    return static_cast<float>(std::strlen(s)) * size * 0.31f;
}

static size_t utf8SafeLen(const std::string& s, size_t len) {
    if (len >= s.size()) return s.size();
    while (len > 0 && (static_cast<unsigned char>(s[len]) & 0xC0) == 0x80) --len;
    return len;
}

static std::string fitText(const std::string& text, float size, float maxW) {
    if (text.empty()) return std::string();
    if (maxW <= 0.0f) return "...";
    if (textW(text.c_str(), size) <= maxW) return text;
    size_t lo = 0, hi = text.size();
    while (lo < hi) {
        size_t mid = (lo + hi + 1) / 2;
        mid = utf8SafeLen(text, mid);
        if (mid <= lo) {
            hi = mid > 0 ? mid - 1 : 0;
            continue;
        }
        const std::string cand = text.substr(0, mid) + "...";
        if (textW(cand.c_str(), size) <= maxW) lo = mid;
        else hi = mid - 1;
    }
    if (lo == 0) return "...";
    return text.substr(0, utf8SafeLen(text, lo)) + "...";
}

static std::vector<std::string> wrapText(const std::string& text, float size, float maxW, int maxLines) {
    std::vector<std::string> lines;
    if (text.empty()) return lines;
    std::string cur;
    size_t i = 0;
    while (i < text.size()) {
        while (i < text.size() && text[i] == ' ') ++i;
        size_t j = i;
        while (j < text.size() && text[j] != ' ') ++j;
        if (j == i) break;
        const std::string word = text.substr(i, j - i);
        i = j;
        if (cur.empty()) {
            cur = word;
        } else if (textW((cur + " " + word).c_str(), size) <= maxW) {
            cur += " ";
            cur += word;
        } else {
            lines.push_back(cur);
            cur = word;
        }
    }
    if (!cur.empty()) lines.push_back(cur);
    if (static_cast<int>(lines.size()) > maxLines) {
        lines.resize(static_cast<size_t>(maxLines));
        lines.back() = fitText(lines.back() + " ...", size, maxW);
    }
    for (std::string& l : lines) l = fitText(l, size, maxW);
    return lines;
}

static std::string formatMoney(int v) {
    if (v < 0) return L("unavailable", "недоступно");
    char raw[32];
    std::snprintf(raw, sizeof(raw), "%d", v);
    std::string digits(raw);
    std::string out;
    int count = 0;
    for (int i = static_cast<int>(digits.size()) - 1; i >= 0; --i) {
        out.push_back(digits[static_cast<size_t>(i)]);
        ++count;
        if (count % 3 == 0 && i > 0) out.push_back(',');
    }
    std::reverse(out.begin(), out.end());
    return "$" + out;
}

// ---------------------------------------------------------------------------
// Menu model
// ---------------------------------------------------------------------------
struct Page;
using PagePtr = std::shared_ptr<Page>;

enum class RowKind { Action, Toggle, Choice, Submenu, Info };

struct Row {
    RowKind kind = RowKind::Action;
    std::string label;
    std::string desc;
    std::string badge;
    std::function<bool()> toggleGet;
    std::function<void(bool)> toggleSet;
    std::function<std::string()> valueFn;
    std::function<void(int)> change;
    std::function<void()> action;
    std::function<PagePtr()> open;
};

struct Page {
    std::string title;
    std::vector<Row> rows;
};

static bool g_pageNeedsRebuild = false;

static Row makeAction(const std::string& label, const std::string& desc, std::function<void()> fn,
                      const char* badge = nullptr) {
    Row r;
    r.kind = RowKind::Action;
    r.label = label;
    r.desc = desc;
    r.action = std::move(fn);
    if (badge) r.badge = badge;
    return r;
}

// apply returns false when it failed and already reported; the ON/OFF notice is then skipped.
static Row makeToggle(const std::string& label, const std::string& desc, bool* flag,
                      std::function<bool(bool)> apply = {}, const char* badge = nullptr) {
    Row r;
    r.kind = RowKind::Toggle;
    r.label = label;
    r.desc = desc;
    if (badge) r.badge = badge;
    r.toggleGet = [flag]() { return *flag; };
    r.toggleSet = [flag, apply, label](bool on) {
        *flag = on;
        bool ok = true;
        if (apply) ok = apply(on);
        if (ok) notifyf2("%s: %s", "%s: %s", label.c_str(), on ? stateOn() : stateOff());
    };
    return r;
}

static Row makeChoice(const std::string& label, const std::string& desc, std::function<std::string()> valueFn,
                      std::function<void(int)> change, const char* badge = nullptr) {
    Row r;
    r.kind = RowKind::Choice;
    r.label = label;
    r.desc = desc;
    r.valueFn = std::move(valueFn);
    r.change = std::move(change);
    if (badge) r.badge = badge;
    return r;
}

static Row makeSub(const std::string& label, const std::string& desc, std::function<PagePtr()> open,
                   const char* badge = nullptr) {
    Row r;
    r.kind = RowKind::Submenu;
    r.label = label;
    r.desc = desc;
    r.open = std::move(open);
    if (badge) r.badge = badge;
    return r;
}

static Row makeInfo(const std::string& label, const std::string& desc, std::function<std::string()> valueFn,
                    std::function<void()> action = {}, const char* badge = nullptr) {
    Row r;
    r.kind = RowKind::Info;
    r.label = label;
    r.desc = desc;
    r.valueFn = std::move(valueFn);
    r.action = std::move(action);
    if (badge) r.badge = badge;
    return r;
}

// ---------------------------------------------------------------------------
// Page declarations
// ---------------------------------------------------------------------------
static PagePtr pageRoot();
static PagePtr pagePlayer();
static PagePtr pageMovement();
static PagePtr pageVehicle();
static PagePtr pageWeapons();
static PagePtr pageSpawnGroups();
static PagePtr pageSpawnModels(int group);
static PagePtr pageRecentSpawns();
static PagePtr pageWeaponGroups();
static PagePtr pageWeaponModels(int group);
static PagePtr pageWorld();
static PagePtr pageWeather();
static PagePtr pageAllWeathers();
static PagePtr pageTime();
static PagePtr pageMoney();
static PagePtr pageTeleport();
static PagePtr pageSettings();
static PagePtr pageKeybinds();
static PagePtr pageAbout();

// Defined in ui5 (input); declared here for page actions.
static void clearPendingHits();

static const char* spawnGroupTitleRu(int i) {
    static const char* const ru[kSpawnGroupCount] = {
        "Скорая помощь", "Велосипеды и самокаты", "Лодки для рыбалки", "Лодки разные", "Парусные лодки",
        "Малые лодки", "Скоростные лодки", "Спортивные лодки", "Болотоходы", "Туристические лодки",
        "Рабочие лодки", "Яхты", "Автобусы", "Классические авто", "Компактные авто",
        "Кабриолеты", "Купе", "Кастомные авто", "Электроавто", "Гиперкары",
        "Люкс-авто", "Маскл-кары", "Внедорожники", "Пикапы", "Седаны",
        "Спорткары", "Классические спорткары", "Суперкары", "Кроссоверы", "Береговая охрана",
        "Стройтехника", "Сельхозтехника", "Пожарные", "Самолёты и вертолёты", "Промышленный транспорт",
        "Военный транспорт", "Мотоциклы", "Полиция", "Квадроциклы", "Охрана",
        "Прицепы", "Поезда", "Грузовики", "Спецтехника", "Фургоны"
    };
    if (i < 0 || i >= kSpawnGroupCount) return "";
    return g_language == 1 ? ru[i] : kSpawnGroups[i].title;
}

static const char* weaponGroupTitleRu(int i) {
    static const char* const ru[] = {
        "Пистолеты", "Револьверы", "ПП", "Дробовики", "Автоматы", "Тактические винтовки",
        "Снайперские винтовки", "Пулемёты", "Ракетницы", "Метательное", "Особое",
        "Ближний бой", "Инструменты", "Спортивное", "Прочее"
    };
    const int n = static_cast<int>(sizeof(kWeapons) / sizeof(kWeapons[0]));
    if (i < 0 || i >= n) return "";
    if (g_language != 1) return kWeapons[i].title;
    return i < static_cast<int>(sizeof(ru) / sizeof(ru[0])) ? ru[i] : kWeapons[i].title;
}

// ---------------------------------------------------------------------------
// Pages: Root, Player, Movement, Vehicle, Weapons, Spawn/Give lists
// ---------------------------------------------------------------------------
static PagePtr pageRoot() {
    auto p = std::make_shared<Page>();
    p->title = L("Main Menu", "Главное меню");
    p->rows.push_back(makeSub(L("Player", "Игрок"),
                              L("Health, focus, stamina, police, wanted level and good deeds.",
                                "Здоровье, фокус, выносливость, полиция, розыск и хорошие поступки."),
                              pagePlayer));
    p->rows.push_back(makeSub(L("Movement", "Передвижение"),
                              L("Noclip, run speed, fly speed, super jump and flying vehicles.",
                                "Ноклип, скорость бега и полёта, супер-прыжок и полёт на транспорте."),
                              pageMovement));
    p->rows.push_back(makeSub(L("Vehicle", "Транспорт"),
                              L("Repair, god mode, auto repair, power, boost, invisibility and more.",
                                "Ремонт, неуязвимость, авторемонт, мощность, ускорение, невидимость и другое."),
                              pageVehicle));
    p->rows.push_back(makeSub(L("Weapons & Aim", "Оружие и прицел"),
                              L("Infinite ammo, recoil, spread, explosive shots, accuracy and giving weapons.",
                                "Бесконечные патроны, отдача, разброс, взрывные патроны, точность и выдача оружия."),
                              pageWeapons));
    p->rows.push_back(makeSub(L("Spawn Vehicle", "Заспавнить транспорт"),
                              L("Choose a category, then pick a vehicle to spawn and enter.",
                                "Выберите категорию, затем модель — транспорт появится перед вами."),
                              pageSpawnGroups, "NEW"));
    p->rows.push_back(makeSub(L("World & NPC", "Мир и NPC"),
                              L("NPC behaviour, density, clear area, gravity, game speed and vision.",
                                "Поведение NPC, плотность, очистка области, гравитация, скорость игры и зрение."),
                              pageWorld));
    p->rows.push_back(makeSub(L("Weather", "Погода"),
                              L("Weather presets, all weather types, rain, wind, waves and lightning.",
                                "Пресеты погоды, все типы погоды, дождь, ветер, волны и молнии."),
                              pageWeather, "NEW"));
    p->rows.push_back(makeSub(L("Time", "Время"),
                              L("Set the clock, jump to presets or freeze time.", "Настройка часов, пресеты и заморозка времени."),
                              pageTime, "NEW"));
    p->rows.push_back(makeSub(L("Money", "Деньги"),
                              L("Wallet balance, story cash and the cash multiplier.", "Баланс кошелька, выдача наличных и множитель."),
                              pageMoney, "NEW"));
    p->rows.push_back(makeSub(L("Teleport", "Телепорт"),
                              L("Teleport to a map waypoint or return to the previous spot.",
                                "Телепорт к точке маршрута и возврат на прошлое место."),
                              pageTeleport));
    p->rows.push_back(makeSub(L("Settings", "Настройки"),
                              L("Theme, language, animations, keybinds, UI scale, opacity, HUD, saved settings and About.",
                                "Тема, язык, анимации, клавиши, масштаб, прозрачность, HUD, сохранение настроек и «О программе»."),
                              pageSettings, "NEW"));
    p->rows.push_back(makeAction(L("Panic: Turn Everything Off", "Паника: выключить всё"),
                                 L("Instantly disables every active feature and restores the game state.",
                                   "Мгновенно выключает все активные функции и возвращает состояние игры."),
                                 []() {
                                     turnOffAllFeatures();
                                     notifyMsg("All features turned off", "Все функции выключены");
                                 }, "NEW"));
    return p;
}

static std::string wantedText(int stars) {
    if (stars <= 0) return L("None", "Нет");
    char b[40];
    if (g_language == 1) {
        const char* w = stars == 1 ? "звезда" : ((stars >= 2 && stars <= 4) ? "звезды" : "звёзд");
        std::snprintf(b, sizeof(b), "%d %s", stars, w);
    } else {
        std::snprintf(b, sizeof(b), "%d %s", stars, stars == 1 ? "star" : "stars");
    }
    return b;
}

static PagePtr pagePlayer() {
    auto p = std::make_shared<Page>();
    p->title = L("Player", "Игрок");
    p->rows.push_back(makeToggle(L("God Mode", "Режим бога"),
                                 L("Makes the player invincible and immune to damage.",
                                   "Игрок становится неуязвимым и не получает урона."),
                                 &S.god, [](bool on) -> bool { applyGod(on); return true; }));
    p->rows.push_back(makeToggle(L("Semi God Mode", "Полу-режим бога"),
                                 L("Restores half of every hit instead of blocking damage.",
                                   "Восстанавливает половину полученного урона вместо полной блокировки."),
                                 &S.semiGod, [](bool on) -> bool {
                                     g_semiLastHealth = -1;
                                     if (on && S.god)
                                         notifyMsg("Semi God works while God Mode is off",
                                                   "Полу-режим работает, когда режим бога выключен");
                                     return true;
                                 }));
    p->rows.push_back(makeToggle(L("Full Focus", "Полный фокус"),
                                 L("Keeps the special ability meter full and ready.",
                                   "Держит шкалу спецспособности заполненной."),
                                 &S.fullFocus, [](bool on) -> bool { applyFocus(on); return true; }));
    p->rows.push_back(makeAction(L("Heal Player", "Вылечить игрока"),
                                 L("Restores the player to full health.", "Восстанавливает здоровье игрока до максимума."),
                                 []() { healPlayer(); }));
    p->rows.push_back(makeAction(L("Clean Player", "Очистить игрока"),
                                 L("Removes blood, dirt and water from the player model.",
                                   "Убирает кровь, грязь и воду с модели игрока."),
                                 []() { cleanPlayer(); }, "NEW"));
    p->rows.push_back(makeChoice(
        L("Health Regeneration", "Регенерация здоровья"),
        L("Off, normal, or fast menu-driven healing: x2, x5 or x10 HP per second.",
          "Выкл., обычная или быстрая регенерация от меню: x2, x5 или x10 HP в секунду."),
        []() -> std::string { return regenName(S.regenIdx); },
        [](int d) { cycleRegen(d); }, "NEW"));
    p->rows.push_back(makeChoice(
        L("Max Health", "Макс. здоровье"),
        L("Raises the player's maximum health. Choose Default to restore the original value.",
          "Повышает максимальное здоровье игрока. «Стандартное» возвращает исходное значение."),
        []() -> std::string { return maxHealthName(S.maxHealthIdx); },
        [](int d) { cycleMaxHealth(d); }, "NEW"));
    p->rows.push_back(makeToggle(L("Drunk Mode", "Пьяный режим"),
                                 L("Makes the player walk as if heavily drunk.",
                                   "Игрок начинает идти как сильно пьяный."),
                                 &S.drunkMode, [](bool on) -> bool { return setDrunkState(on); }, "NEW"));
    p->rows.push_back(makeToggle(L("Freeze Position", "Заморозить позицию"),
                                 L("Locks the player or current vehicle in place.",
                                   "Фиксирует игрока или текущий транспорт на месте."),
                                 &S.freezePosition, [](bool on) -> bool { return setFreezeState(on); }, "NEW"));
    p->rows.push_back(makeToggle(L("Infinite Stamina", "Бесконечная выносливость"),
                                 L("Restores stamina while running and swimming.", "Восстанавливает выносливость при беге и плавании."),
                                 &S.infiniteStamina, [](bool on) -> bool { applyInfiniteStamina(on); return true; }, "NEW"));
    p->rows.push_back(makeToggle(L("No Cops", "Без полиции"),
                                 L("Blocks wanted levels and stops random police from spawning.",
                                   "Блокирует розыск и спавн случайной полиции."),
                                 &S.noCops, [](bool on) -> bool { applyNoCops(on); return true; }));
    p->rows.push_back(makeToggle(L("Dumber Cops", "Тупая полиция"),
                                 L("Police ignores the player while active.", "Полиция игнорирует игрока."),
                                 &S.dumberCops, [](bool on) -> bool { applyDumberCops(on); return true; }));
    p->rows.push_back(makeChoice(
        L("Wanted Stars", "Уровень розыска"),
        L("Set the current wanted level. ENTER cycles, LEFT/RIGHT adjusts.",
          "Установите уровень розыска. ENTER переключает, ВЛЕВО/ВПРАВО меняет."),
        []() -> std::string { return wantedText(S.wanted); },
        [](int d) {
            int v = S.wanted + d;
            if (v > 5) v = 0;
            if (v < 0) v = 5;
            setWantedStars(v);
        }));
    p->rows.push_back(makeToggle(L("Always Good Deeds", "Всегда хорошие поступки"),
                                 L("Keeps the player's good deeds status from dropping.",
                                   "Не даёт статусу хороших поступков снижаться."),
                                 &S.goodDeeds, [](bool on) -> bool { applyGoodDeeds(on); return true; }));
    p->rows.push_back(makeToggle(L("Invisible", "Невидимость"),
                                 L("Hides the player model from view.", "Скрывает модель игрока."),
                                 &S.invisible, [](bool on) -> bool { applyInvisible(on); return true; }));
    p->rows.push_back(makeToggle(L("No Ragdoll", "Без рэгдолла"),
                                 L("Prevents the player from ragdolling when hit.",
                                   "Игрок не падает в рэгдолл от ударов."),
                                 &S.noRagdoll, [](bool on) -> bool { applyNoRagdoll(on); return true; }));
    p->rows.push_back(makeChoice(
        L("Run Speed", "Скорость бега"),
        L("Movement speed multiplier: 1.00x to 3.00x in quarter steps.",
          "Множитель скорости передвижения: от 1.00x до 3.00x с шагом 0.25."),
        []() -> std::string {
            char b[24];
            std::snprintf(b, sizeof(b), "%.2fx", S.runSpeed);
            return b;
        },
        [](int d) { setRunSpeedIndexDelta(d); }));
    return p;
}

static PagePtr pageMovement() {
    auto p = std::make_shared<Page>();
    p->title = L("Movement", "Передвижение");
    p->rows.push_back(makeToggle(
        L("Noclip", "Ноклип"),
        L("Fly through everything: W/S move, SPACE/CTRL up/down, SHIFT speeds up.",
          "Полёт сквозь всё: W/S — вперёд/назад, SPACE/CTRL — вверх/вниз, SHIFT — ускорение."),
        &S.noclip, [](bool on) -> bool { return setNoclipState(on); }, "NEW"));
    p->rows.push_back(makeChoice(
        L("Fly Speed", "Скорость полёта"),
        L("Speed of Noclip and Fly Vehicle. Hold SHIFT to go faster.",
          "Скорость ноклипа и полёта транспорта. Удерживайте SHIFT для ускорения."),
        []() -> std::string { return std::to_string(static_cast<int>(S.flySpeed)) + " m/s"; },
        [](int d) { setFlySpeedDelta(d); }));
    p->rows.push_back(makeChoice(
        L("Run Speed", "Скорость бега"),
        L("Movement speed multiplier: 1.00x to 3.00x in quarter steps.",
          "Множитель скорости передвижения: от 1.00x до 3.00x с шагом 0.25."),
        []() -> std::string {
            char b[24];
            std::snprintf(b, sizeof(b), "%.2fx", S.runSpeed);
            return b;
        },
        [](int d) { setRunSpeedIndexDelta(d); }));
    p->rows.push_back(makeToggle(L("Super Jump", "Супер-прыжок"),
                                 L("Boosts jumps into high, long leaps.", "Превращает прыжки в высокие и длинные."),
                                 &S.superJump, [](bool on) -> bool {
                                     if (!on) g_jumpBoosted = false;
                                     return true;
                                 }));
    p->rows.push_back(makeToggle(
        L("Fly Vehicle", "Полёт на транспорте"),
        L("Hold W/S to move the current vehicle along the camera aim, SHIFT to boost.",
          "Удерживайте W/S для движения по направлению камеры, SHIFT — ускорение."),
        &S.flyVehicle, [](bool on) -> bool { return setFlyVehicleState(on); }, "NEW"));
    p->rows.push_back(makeAction(
        L("Blink Forward (10 m)", "Рывок вперёд (10 м)"),
        L("Instantly moves the player or current vehicle 10 metres forward.",
          "Мгновенно перемещает игрока или транспорт на 10 метров вперёд."),
        []() { blinkForward(); }, "NEW"));
    return p;
}

static PagePtr pageVehicle() {
    auto p = std::make_shared<Page>();
    p->title = L("Vehicle", "Транспорт");
    p->rows.push_back(makeAction(L("Repair Vehicle", "Починить транспорт"),
                                 L("Fully repairs the vehicle you are sitting in.",
                                   "Полностью ремонтирует транспорт, в котором вы сидите."),
                                 []() { repairCurrentVehicle(false); }));
    p->rows.push_back(makeToggle(L("Vehicle God Mode", "Неуязвимый транспорт"),
                                 L("Makes the current vehicle invincible and protects tyres and tank.",
                                   "Транспорт становится неуязвимым, шины и бак защищены."),
                                 &S.vehicleGod, [](bool on) -> bool { applyVehicleGod(on); return true; }));
    p->rows.push_back(makeToggle(L("Auto Repair", "Авторемонт"),
                                 L("Repairs the current vehicle every half second.", "Ремонтирует транспорт каждые полсекунды."),
                                 &S.autoRepair, [](bool on) -> bool {
                                     if (on) repairCurrentVehicle(true);
                                     return true;
                                 }));
    p->rows.push_back(makeToggle(
        L("Fly Vehicle", "Полёт на транспорте"),
        L("Hold W/S to move the current vehicle along the camera aim, SHIFT to boost.",
          "Удерживайте W/S для движения по направлению камеры, SHIFT — ускорение."),
        &S.flyVehicle, [](bool on) -> bool { return setFlyVehicleState(on); }, "NEW"));
    p->rows.push_back(makeToggle(
        L("Auto Drive", "Автопилот"),
        L("The player's vehicle cruises around on its own (same style ViceMenu verified).",
          "Транспорт игрока едет сам по себе (стиль вождения, проверенный в ViceMenu)."),
        &S.autoDrive, [](bool on) -> bool { return setAutoDriveState(on); }, "NEW"));
    p->rows.push_back(makeAction(
        L("Drive to Waypoint", "Ехать к точке маршрута"),
        L("The game drives the current vehicle to the map waypoint.",
          "Игра сама везёт транспорт к точке маршрута на карте."),
        []() { driveToWaypoint(); }, "NEW"));
    p->rows.push_back(makeChoice(
        L("Vehicle Power", "Мощность транспорта"),
        L("Engine power multiplier for the current vehicle: normal, x2, x5 or x10.",
          "Множитель мощности двигателя текущего транспорта: обычный, x2, x5 или x10."),
        []() -> std::string { return vehPowerName(S.vehiclePower); },
        [](int d) { applyVehiclePower(S.vehiclePower + d); }, "NEW"));
    p->rows.push_back(makeAction(L("Vehicle Boost", "Ускорение транспорта"),
                                 L("Adds +30 speed units to the current vehicle.", "Добавляет +30 к скорости текущего транспорта."),
                                 []() { boostCurrentVehicle(); }));
    p->rows.push_back(makeAction(L("Flip Vehicle", "Перевернуть транспорт"),
                                 L("Sets upright the vehicle you are sitting in.", "Ставит транспорт, в котором вы сидите, на колёса."),
                                 []() { flipCurrentVehicle(); }));
    p->rows.push_back(makeToggle(L("Seatbelt", "Ремень безопасности"),
                                 L("Keeps the player from being knocked out of the vehicle.",
                                   "Не даёт выбросить игрока из транспорта."),
                                 &S.seatbelt, [](bool on) -> bool { applySeatbelt(on); return true; }));
    p->rows.push_back(makeToggle(L("Vehicle Invisible", "Невидимый транспорт"),
                                 L("Hides the current vehicle from view.", "Скрывает текущий транспорт."),
                                 &S.vehicleInvisible, [](bool on) -> bool { applyVehicleInvisible(on); return true; }, "NEW"));
    p->rows.push_back(makeAction(L("Delete Last Spawned", "Удалить последнее авто"),
                                 L("Deletes the last vehicle spawned from this menu (exit it first).",
                                   "Удаляет последний заспавненный транспорт (сначала выйдите из него)."),
                                 []() { deleteLastSpawnedVehicle(); }));
    p->rows.push_back(makeAction(L("Clean Vehicle", "Очистить транспорт"),
                                 L("Removes dirt and washes decals off the current vehicle.",
                                   "Убирает грязь и отмывает наклейки с текущего транспорта."),
                                 []() { cleanVehicle(); }, "NEW"));
    p->rows.push_back(makeAction(L("Fix Tyres", "Починить шины"),
                                 L("Repairs every wheel of the current vehicle.",
                                   "Чинит все колёса текущего транспорта."),
                                 []() { fixVehicleTyres(); }, "NEW"));
    p->rows.push_back(makeAction(L("Stop Vehicle", "Остановить транспорт"),
                                 L("Instantly zeroes the vehicle's speed and spin.",
                                   "Мгновенно сбрасывает скорость и вращение транспорта."),
                                 []() { stopVehicle(); }, "NEW"));
    p->rows.push_back(makeAction(L("Launch Vehicle", "Подбросить транспорт"),
                                 L("Throws the current vehicle up and forward.",
                                   "Подбрасывает текущий транспорт вверх и вперёд."),
                                 []() { launchVehicle(); }, "NEW"));
    p->rows.push_back(makeAction(L("Enter Nearest Vehicle", "Сесть в ближайший транспорт"),
                                 L("Puts the player into the closest vehicle within 50 m.",
                                   "Сажает игрока в ближайший транспорт в радиусе 50 м."),
                                 []() { enterNearestVehicle(); }, "NEW"));
    p->rows.push_back(makeAction(L("Open Doors", "Открыть двери"),
                                 L("Opens all doors of the current vehicle.",
                                   "Открывает все двери текущего транспорта."),
                                 []() { setVehicleDoors(true); }, "NEW"));
    p->rows.push_back(makeAction(L("Close Doors", "Закрыть двери"),
                                 L("Shuts all doors of the current vehicle.",
                                   "Закрывает все двери текущего транспорта."),
                                 []() { setVehicleDoors(false); }));
    p->rows.push_back(makeAction(L("Roll Windows Down", "Опустить стёкла"),
                                 L("Rolls down every window of the current vehicle.",
                                   "Опускает все стёкла текущего транспорта."),
                                 []() { rollWindows(true); }, "NEW"));
    p->rows.push_back(makeAction(L("Roll Windows Up", "Поднять стёкла"),
                                 L("Rolls up every window of the current vehicle.",
                                   "Поднимает все стёкла текущего транспорта."),
                                 []() { rollWindows(false); }, "NEW"));
    p->rows.push_back(makeChoice(
        L("Siren", "Сирена"),
        L("Siren mode for the current vehicle: off, lights only or lights and sound.",
          "Режим сирены текущего транспорта: выкл, только маячки или маячки со звуком."),
        []() -> std::string { return sirenName(S.sirenStage); },
        [](int d) { setSirenStage(S.sirenStage + d); }, "NEW"));
    p->rows.push_back(makeAction(L("Next Radio Station", "Следующая радиостанция"),
                                 L("Skips to the next radio station.", "Переключает на следующую радиостанцию."),
                                 []() { radioNext(); }, "NEW"));
    p->rows.push_back(makeSub(L("Spawn Vehicle", "Заспавнить транспорт"),
                              L("Choose a category, then pick a vehicle to spawn and enter.",
                                "Выберите категорию, затем модель — транспорт появится перед вами."),
                              pageSpawnGroups, "NEW"));
    return p;
}

static PagePtr pageWeapons() {
    auto p = std::make_shared<Page>();
    p->title = L("Weapons & Aim", "Оружие и прицел");
    p->rows.push_back(makeToggle(L("Infinite Ammo", "Бесконечные патроны"),
                                 L("Never runs out of ammo in the clip.", "Патроны в магазине никогда не заканчиваются."),
                                 &S.infiniteAmmo, [](bool on) -> bool { applyInfiniteAmmo(on); return true; }));
    p->rows.push_back(makeToggle(L("Infinite Reserve Ammo", "Бесконечный запас патронов"),
                                 L("Sets the infinite-ammo flag for every weapon the player carries.",
                                   "Включает бесконечный запас патронов для всего оружия игрока."),
                                 &S.infiniteReserve, [](bool on) -> bool { return setInfiniteReserveState(on); }, "NEW"));
    p->rows.push_back(makeAction(L("Refill Ammo", "Пополнить патроны"),
                                 L("Refills ammo in the weapon currently held in hand.",
                                   "Пополняет патроны в оружии, которое сейчас в руках."),
                                 []() { refillCurrentWeaponAmmo(); }, "NEW"));
    p->rows.push_back(makeToggle(
        L("No Recoil", "Без отдачи"),
        L("Zeroes weapon recoil on every weapon type (applied through weapon stats).",
          "Убирает отдачу всех типов оружия (через параметры оружия)."),
        &S.noRecoil,
        [](bool on) -> bool {
            if (!applyWeaponStats(true)) {
                S.noRecoil = false;
                restoreWeaponStats(0xFu);
                return false;
            }
            return true;
        },
        "NEW"));
    p->rows.push_back(makeToggle(
        L("No Spread", "Без разброса"),
        L("Zeroes accuracy spread on every weapon type (applied through weapon stats).",
          "Убирает разброс всех типов оружия (через параметры оружия)."),
        &S.noSpread,
        [](bool on) -> bool {
            if (!applyWeaponStats(true)) {
                S.noSpread = false;
                restoreWeaponStats(0xFu);
                return false;
            }
            return true;
        },
        "NEW"));
    p->rows.push_back(makeToggle(L("Explosive Ammo", "Взрывные патроны"),
                                 L("Shots at a target you aim at trigger an explosion.",
                                   "Выстрелы по цели, на которую вы целитесь, вызывают взрыв."),
                                 &S.explosiveAmmo, {}, "NEW"));
    p->rows.push_back(makeToggle(L("One Shot Kill", "Убийство с одного выстрела"),
                                 L("Every hit on a ped you are free-aiming at kills instantly.",
                                   "Любое попадание в NPC, на которого вы целитесь, убивает мгновенно."),
                                 &S.oneShot, {}, "NEW"));
    p->rows.push_back(makeToggle(L("Perfect Accuracy", "Идеальная точность"),
                                 L("Sets the player's accuracy to 100 (original value restored on OFF).",
                                   "Устанавливает точность игрока на 100 (исходное значение вернётся при выключении)."),
                                 &S.perfectAccuracy,
                                 [](bool on) -> bool {
                                     applyPerfectAccuracy(on);
                                     return true;
                                 },
                                 "NEW"));
    p->rows.push_back(makeSub(L("Give Weapon", "Выдать оружие"),
                              L("Choose a category, then pick a weapon to receive and equip.",
                                "Выберите категорию, затем оружие — оно появится и сразу экипируется."),
                              pageWeaponGroups));
    return p;
}

static PagePtr pageRecentSpawns() {
    auto p = std::make_shared<Page>();
    p->title = L("Recently Spawned", "Недавно заспавненные");
    if (g_recentSpawns.empty()) {
        p->rows.push_back(makeInfo(
            L("No recent vehicles", "Нет недавних машин"),
            L("Vehicles you spawn will appear here for quick access.",
              "Заспавненный транспорт появится здесь для быстрого доступа."),
            []() -> std::string { return L("empty", "пусто"); }));
        return p;
    }
    for (const SpawnModel& m : g_recentSpawns) {
        const SpawnModel copy = m;
        p->rows.push_back(makeAction(m.name,
                                     L("Spawns this recently used vehicle right in front of you.",
                                       "Спавнит эту недавно использованную машину прямо перед вами."),
                                     [copy]() { spawnVehicleFromModel(copy); }));
    }
    return p;
}

static PagePtr pageSpawnGroups() {
    auto p = std::make_shared<Page>();
    p->title = L("Spawn Vehicle", "Заспавнить транспорт");
    p->rows.push_back(makeSub(L("Recently Spawned", "Недавно заспавненные"),
                              L("Quick access to the last 10 vehicle models you spawned.",
                                "Быстрый доступ к последним 10 моделям, которые вы спавнили."),
                              pageRecentSpawns, "NEW"));
    for (int i = 0; i < kSpawnGroupCount; ++i) {
        const SpawnGroup& g = kSpawnGroups[i];
        char desc[160];
        if (g_language == 1)
            std::snprintf(desc, sizeof(desc), "Моделей в категории: %d. ENTER — открыть список.", g.count);
        else
            std::snprintf(desc, sizeof(desc), "%d vehicle%s in this category. ENTER opens the list.", g.count,
                          g.count == 1 ? "" : "s");
        p->rows.push_back(makeSub(spawnGroupTitleRu(i), desc, [i]() { return pageSpawnModels(i); }));
    }
    return p;
}

static PagePtr pageSpawnModels(int group) {
    auto p = std::make_shared<Page>();
    if (group < 0 || group >= kSpawnGroupCount) {
        p->title = L("Spawn Vehicle", "Заспавнить транспорт");
        p->rows.push_back(makeAction("Back", "Return to the previous page.", []() {}));
        return p;
    }
    const SpawnGroup& g = kSpawnGroups[group];
    p->title = std::string(L("Spawn: ", "Спавн: ")) + spawnGroupTitleRu(group);
    for (int i = 0; i < g.count; ++i) {
        const SpawnModel m = g.models[i];
        p->rows.push_back(makeAction(m.name,
                                     L("Spawns this vehicle in front of you and puts you in the driver seat.",
                                       "Спавнит транспорт перед вами и сажает вас за руль."),
                                     [m]() { spawnVehicleFromModel(m); }));
    }
    return p;
}

static PagePtr pageWeaponGroups() {
    auto p = std::make_shared<Page>();
    p->title = L("Give Weapon", "Выдать оружие");
    const int n = static_cast<int>(sizeof(kWeapons) / sizeof(kWeapons[0]));
    for (int i = 0; i < n; ++i) {
        const WeaponGroup& g = kWeapons[i];
        char desc[160];
        if (g_language == 1)
            std::snprintf(desc, sizeof(desc), "Оружия в категории: %d. ENTER — открыть список.", g.count);
        else
            std::snprintf(desc, sizeof(desc), "%d weapon%s in this category. ENTER opens the list.", g.count,
                          g.count == 1 ? "" : "s");
        p->rows.push_back(makeSub(weaponGroupTitleRu(i), desc, [i]() { return pageWeaponModels(i); }));
    }
    return p;
}

static PagePtr pageWeaponModels(int group) {
    auto p = std::make_shared<Page>();
    p->title = L("Give Weapon", "Выдать оружие");
    if (group < 0 || group >= static_cast<int>(sizeof(kWeapons) / sizeof(kWeapons[0]))) return p;
    const WeaponGroup& g = kWeapons[group];
    p->title = std::string(L("Give: ", "Выдать: ")) + weaponGroupTitleRu(group);
    for (int i = 0; i < g.count; ++i) {
        const GiveWeapon w = g.weapons[i];
        p->rows.push_back(makeAction(w.name,
                                     L("Gives this weapon to the player and equips it immediately.",
                                       "Выдаёт это оружие игроку и сразу экипирует."),
                                     [w]() { giveWeaponByEntry(w); }));
    }
    return p;
}

static const char* const kGravityNamesEn[] = {"Normal (0)", "Low (1)", "Very low (2)", "Zero gravity (3)"};
static const char* const kGravityNamesRu[] = {"Обычная (0)", "Низкая (1)", "Очень низкая (2)", "Невесомость (3)"};
static const int kGravityCount = 4;

static const char* gravityName(int i) {
    i = clampi(i, 0, kGravityCount - 1);
    return g_language == 1 ? kGravityNamesRu[i] : kGravityNamesEn[i];
}
static const char* timeScaleName(int i) {
    i = ((i % kTimeScaleCount) + kTimeScaleCount) % kTimeScaleCount;
    return kTimeScaleNames[i];
}

static PagePtr pageWorld() {
    auto p = std::make_shared<Page>();
    p->title = L("World & NPC", "Мир и NPC");
    p->rows.push_back(makeToggle(
        L("Dumb People", "Тупые NPC"),
        L("Ambient NPCs ignore events and stop reacting to the world around them.",
          "Окружающие NPC игнорируют события и перестают реагировать на происходящее."),
        &S.dumbPeople));
    p->rows.push_back(makeToggle(
        L("Disable NPC Reactions", "Отключить реакцию NPC"),
        L("Everyone ignores the player: NPCs and traffic do not react to you.",
          "Все игнорируют игрока: NPC и транспорт не реагируют на вас."),
        &S.npcReactionsOff, [](bool on) -> bool { applyNpcReactions(on); return true; }));
    p->rows.push_back(makeToggle(
        L("Peds Flee", "NPC убегают"),
        L("All random pedestrians run away from the player while active.",
          "Все случайные прохожие убегают от игрока, пока режим включён."),
        &S.pedsFlee, {}, "NEW"));
    p->rows.push_back(makeToggle(
        L("No Pedestrians", "Без пешеходов"),
        L("Drops the ambient pedestrian density to zero while active.",
          "Снижает плотность случайных пешеходов до нуля."),
        &S.noPeds, {}, "NEW"));
    p->rows.push_back(makeToggle(
        L("No Traffic", "Без транспорта"),
        L("Drops traffic, parked cars, trains and boats to zero while active.",
          "Убирает случайный транспорт, припаркованные авто, поезда и лодки."),
        &S.noTraffic, {}, "NEW"));
    p->rows.push_back(makeAction(
        L("Clear Area", "Очистить область"),
        L("Removes peds and vehicles within 40 m around the player.",
          "Убирает пешеходов и транспорт в радиусе 40 м вокруг игрока."),
        []() { clearAreaAround(); }));
    p->rows.push_back(makeAction(
        L("Explosion Ahead", "Взрыв впереди"),
        L("Detonates a grenade-style explosion 8 m in front of the player or vehicle.",
          "Устраивает взрыв на 8 м впереди игрока или транспорта."),
        []() { explosionAhead(); }, "NEW"));
    p->rows.push_back(makeChoice(
        L("Gravity", "Гравитация"),
        L("World gravity level. Default is Normal; restored to Normal when the menu unloads.",
          "Уровень гравитации мира. По умолчанию «Обычная»; сбрасывается при выгрузке меню."),
        []() -> std::string { return gravityName(S.gravity); },
        [](int d) {
            applyGravity(S.gravity + d);
            notifyf2("Gravity: %s", "Гравитация: %s", gravityName(S.gravity));
        },
        "NEW"));
    p->rows.push_back(makeChoice(
        L("Game Speed", "Скорость игры"),
        L("Time scale of the whole game: 0.5x slow motion up to 2x fast forward.",
          "Масштаб времени всей игры: от замедления 0.5x до ускорения 2x."),
        []() -> std::string { return timeScaleName(S.timeScaleIdx); },
        [](int d) {
            applyTimeScale(S.timeScaleIdx + d);
            notifyf2("Game speed: %s", "Скорость игры: %s", timeScaleName(S.timeScaleIdx));
        },
        "NEW"));
    p->rows.push_back(makeToggle(
        L("Night Vision", "Ночное зрение"),
        L("Turns on the night vision screen filter.", "Включает экранный фильтр ночного зрения."),
        &S.nightVision, [](bool on) -> bool { return setNightVisionState(on); }));
    p->rows.push_back(makeToggle(
        L("Thermal Vision", "Тепловизор"),
        L("Turns on the thermal (see-through) screen filter.", "Включает экранный фильтр тепловизора."),
        &S.thermalVision, [](bool on) -> bool { return setThermalState(on); }));
    return p;
}

static PagePtr pageWeather() {
    auto p = std::make_shared<Page>();
    p->title = L("Weather", "Погода");
    p->rows.push_back(makeToggle(
        L("Lock Weather", "Закрепить погоду"),
        L("Keeps the current weather active until this is turned off.",
          "Удерживает выбранную погоду, пока режим не будет выключен."),
        &S.keepWeather,
        [](bool on) -> bool {
            if (on) {
                if (g_currentWeather.empty()) g_currentWeather = "sunny";
                setWeatherName(g_currentWeather.c_str(), false);
            }
            return true;
        }));
    p->rows.push_back(makeChoice(
        L("Weather", "Погода"),
        L("Quick weather presets. Selecting one also locks the weather.",
          "Быстрые пресеты погоды. Выбор пресета также закрепляет погоду."),
        []() -> std::string { return quickWeatherName(S.weatherIdx); },
        [](int d) { setQuickWeather(S.weatherIdx + d); }));
    p->rows.push_back(makeSub(
        L("All Weather Types", "Все типы погоды"),
        L("Browse all 167 weather presets available in build 1.0.2.1.",
          "Все 167 пресетов погоды, доступных в сборке 1.0.2.1."),
        pageAllWeathers, "NEW"));
    p->rows.push_back(makeChoice(
        L("Rain", "Дождь"),
        L("Rain intensity.", "Интенсивность дождя."),
        []() -> std::string { return rainName(S.rainIdx); },
        [](int d) { setRain(S.rainIdx + d); }));
    p->rows.push_back(makeChoice(
        L("Wind", "Ветер"),
        L("Wind speed.", "Скорость ветра."),
        []() -> std::string { return windName(S.windIdx); },
        [](int d) { setWind(S.windIdx + d); }));
    p->rows.push_back(makeChoice(
        L("Wind Direction", "Направление ветра"),
        L("Direction the wind blows from (8 compass points).",
          "Направление, откуда дует ветер (8 румбов)."),
        []() -> std::string { return windDirName(S.windDirIdx); },
        [](int d) { setWindDir(S.windDirIdx + d); }, "NEW"));
    p->rows.push_back(makeChoice(
        L("Waves", "Волны"),
        L("Ocean wave strength.", "Сила океанских волн."),
        []() -> std::string { return wavesName(S.wavesIdx); },
        [](int d) { setWaves(S.wavesIdx + d); }));
    p->rows.push_back(makeAction(
        L("Lightning Flash", "Вспышка молнии"),
        L("Forces a lightning flash at the player's position.", "Вызывает вспышку молнии у игрока."),
        []() {
            MISC::FORCE_LIGHTNING_FLASH();
            notifyMsg("Lightning flash", "Вспышка молнии");
        }));
    p->rows.push_back(makeAction(
        L("Reset Weather", "Сбросить погоду"),
        L("Clears the weather lock and returns to the natural weather cycle.",
          "Снимает закрепление погоды и возвращает обычный цикл."),
        []() { normalWeather(); }));
    return p;
}

static PagePtr pageAllWeathers() {
    auto p = std::make_shared<Page>();
    p->title = L("All Weather Types", "Все типы погоды");
    for (int i = 0; i < kAllWeatherCount; ++i) {
        const char* name = kAllWeathers[i];
        p->rows.push_back(makeAction(
            name,
            L("Sets this weather preset and locks it in place.",
              "Устанавливает этот пресет погоды и закрепляет его."),
            [name]() {
                S.keepWeather = true;
                setWeatherName(name, true);
            }));
    }
    return p;
}

static PagePtr pageTime() {
    auto p = std::make_shared<Page>();
    p->title = L("Time", "Время");
    p->rows.push_back(makeChoice(
        L("Hour", "Часы"),
        L("Set the hour of the in-game clock.", "Установите час игровых часов."),
        []() -> std::string {
            char b[16];
            std::snprintf(b, sizeof(b), "%02d:00", S.hour);
            return b;
        },
        [](int d) {
            S.hour = ((S.hour + d) % 24 + 24) % 24;
            applyGameTime(S.hour, S.minute, false);
        }));
    p->rows.push_back(makeChoice(
        L("Minute", "Минуты"),
        L("Set the minute of the in-game clock in 5-minute steps.",
          "Установите минуты игровых часов с шагом 5 минут."),
        []() -> std::string {
            char b[16];
            std::snprintf(b, sizeof(b), ": %02d", S.minute);
            return b;
        },
        [](int d) {
            int step = S.minute / 5;
            step = ((step + d) % 12 + 12) % 12;
            S.minute = step * 5;
            applyGameTime(S.hour, S.minute, false);
        }));
    p->rows.push_back(makeAction(
        L("Apply Time", "Применить время"),
        L("Applies the selected hour and minute to the game clock.",
          "Применяет выбранные часы и минуты к игровым часам."),
        []() { applyGameTime(S.hour, S.minute, true); }));
    p->rows.push_back(makeToggle(
        L("Freeze Time", "Заморозить время"),
        L("Pauses the in-game clock at the selected time.",
          "Останавливает игровые часы на выбранном времени."),
        &S.freezeTime,
        [](bool on) -> bool {
            if (on) {
                applyGameTime(S.hour, S.minute, false);
                CLOCK::PAUSE_CLOCK(TRUE, TRUE);
            } else {
                CLOCK::PAUSE_CLOCK(FALSE, FALSE);
            }
            return true;
        },
        "NEW"));
    p->rows.push_back(makeAction(
        L("Morning (08:00)", "Утро (08:00)"),
        L("Jump to 08:00 in the morning.", "Перевести часы на 08:00 утра."),
        []() { applyGameTime(8, 0, true); }));
    p->rows.push_back(makeAction(
        L("Noon (12:00)", "Полдень (12:00)"),
        L("Jump to midday.", "Перевести часы на полдень."),
        []() { applyGameTime(12, 0, true); }));
    p->rows.push_back(makeAction(
        L("Evening (20:00)", "Вечер (20:00)"),
        L("Jump to 20:00 in the evening.", "Перевести часы на 20:00 вечера."),
        []() { applyGameTime(20, 0, true); }));
    p->rows.push_back(makeAction(
        L("Midnight (00:00)", "Полночь (00:00)"),
        L("Jump to midnight.", "Перевести часы на полночь."),
        []() { applyGameTime(0, 0, true); }));
    p->rows.push_back(makeAction(
        L("+1 Hour", "+1 час"),
        L("Move the in-game clock one hour forward.", "Перевести игровые часы на час вперёд."),
        []() { addTime(1, 0); }, "NEW"));
    p->rows.push_back(makeAction(
        L("+10 Minutes", "+10 минут"),
        L("Move the in-game clock ten minutes forward.", "Перевести игровые часы на 10 минут вперёд."),
        []() { addTime(0, 10); }, "NEW"));
    p->rows.push_back(makeAction(
        L("-10 Minutes", "-10 минут"),
        L("Move the in-game clock ten minutes back.", "Перевести игровые часы на 10 минут назад."),
        []() { addTime(0, -10); }, "NEW"));
    return p;
}

static PagePtr pageMoney() {
    auto p = std::make_shared<Page>();
    p->title = L("Money", "Деньги");
    p->rows.push_back(makeInfo(
        L("Wallet Balance", "Баланс кошелька"),
        L("Current cash in the player's wallet. ENTER refreshes it.",
          "Текущие наличные в кошельке игрока. ENTER — обновить."),
        []() -> std::string { return formatMoney(cashBalance()); },
        []() {
            const int v = cashBalance();
            if (v >= 0) {
                g_cash = v;
                g_lastCash = v;
                g_haveCashBaseline = true;
            }
            notifyf2("Wallet: %s", "Кошелёк: %s", formatMoney(v).c_str());
        }));
    p->rows.push_back(makeAction(
        L("Add $250,000", "Добавить $250,000"),
        L("Adds one story cash stack (+$250,000) to the wallet.",
          "Добавляет в кошелёк одну порцию наличных (+$250,000)."),
        []() { giveCash(1); }, "NEW"));
    p->rows.push_back(makeAction(
        L("Add $1,000,000", "Добавить $1,000,000"),
        L("Adds four story cash stacks (+$1,000,000) to the wallet.",
          "Добавляет в кошелёк четыре порции наличных (+$1,000,000)."),
        []() { giveCash(4); }, "NEW"));
    p->rows.push_back(makeAction(
        L("Add $5,000,000", "Добавить $5,000,000"),
        L("Adds twenty story cash stacks (+$5,000,000) to the wallet (stops at the wallet cap).",
          "Добавляет двадцать порций наличных (+$5,000,000) в кошелёк (до лимита кошелька)."),
        []() { giveCash(20); }, "NEW"));
    p->rows.push_back(makeToggle(
        L("Cash Multiplier", "Множитель наличных"),
        L("Every natural increase of the wallet (jobs, pickups) adds a +$250,000 bonus.",
          "Каждое естественное пополнение кошелька (работа, подбор) добавляет бонус +$250,000."),
        &S.cashMultiplier, {}, "NEW"));
    p->rows.push_back(makeAction(
        L("Refresh Balance", "Обновить баланс"),
        L("Reads the wallet balance again.", "Повторно считывает баланс кошелька."),
        []() {
            const int v = cashBalance();
            g_cash = v;
            if (v >= 0) {
                g_lastCash = v;
                g_haveCashBaseline = true;
            }
            notifyf2("Wallet: %s", "Кошелёк: %s", formatMoney(v).c_str());
        }));
    return p;
}

static PagePtr pageTeleport() {
    auto p = std::make_shared<Page>();
    p->title = L("Teleport", "Телепорт");
    p->rows.push_back(makeAction(
        L("Teleport to Waypoint", "Телепорт к точке маршрута"),
        L("Set a waypoint on the map, then teleport there safely.",
          "Поставьте точку маршрута на карте и безопасно телепортируйтесь туда."),
        []() { startWaypointTeleport(); }));
    p->rows.push_back(makeAction(
        L("Return to Previous Spot", "Вернуться на прошлое место"),
        L("Teleport back to the spot you were at before the last waypoint jump.",
          "Вернуться туда, где вы были до последнего телепорта."),
        []() { returnToPreviousSpot(); }, "NEW"));
    p->rows.push_back(makeAction(
        L("Cancel Teleport", "Отменить телепорт"),
        L("Stops a teleport that is still in progress.", "Останавливает незавершённый телепорт."),
        []() { cancelTeleport(); }));
    p->rows.push_back(makeChoice(
        L("Saved Location Slot", "Слот сохранённого места"),
        L("Choose one of three slots for saving and teleporting. Stored in ViceCheats.ini.",
          "Выберите один из трёх слотов для сохранения и телепорта. Хранятся в ViceCheats.ini."),
        []() -> std::string { return locSlotName(g_slotSel); },
        [](int d) {
            g_slotSel = ((g_slotSel + d) % 3 + 3) % 3;
            notifyf2("Location slot: %d", "Слот места: %d", g_slotSel + 1);
        }, "NEW"));
    p->rows.push_back(makeInfo(
        L("Slot Coordinates", "Координаты слота"),
        L("Position currently stored in the selected slot.",
          "Позиция, сохранённая в выбранном слоте."),
        []() -> std::string { return locSlotCoords(g_slotSel); }));
    p->rows.push_back(makeAction(
        L("Save Current Location", "Сохранить текущее место"),
        L("Stores your current position in the selected slot.",
          "Сохраняет вашу текущую позицию в выбранный слот."),
        []() { saveLocationSlot(g_slotSel); }, "NEW"));
    p->rows.push_back(makeAction(
        L("Teleport to Saved Location", "Телепорт к сохранённому месту"),
        L("Teleports to the position stored in the selected slot.",
          "Телепортирует к позиции, сохранённой в выбранном слоте."),
        []() { teleportToSavedSlot(g_slotSel); }, "NEW"));
    return p;
}

static void settingsTouched() {
    if (C.autoSave) saveConfig();
}

static void changeLanguage(int idx) {
    idx = clampi(idx, 0, 1);
    if (C.language == idx && g_language == idx) return;
    C.language = idx;
    g_language = idx;
    g_pageNeedsRebuild = true;
    settingsTouched();
    notifyMsg("Language: English", "Язык: Русский");
}

static PagePtr pageKeybinds() {
    ensureBindsInitialized();
    auto p = std::make_shared<Page>();
    p->title = L("Keybinds", "Клавиши");
    p->rows.push_back(makeInfo(
        L("Bound keys", "Назначено клавиш"),
        L("Keys are stored in ViceCheats.ini and work while the menu is closed. Nothing is bound by default.",
          "Клавиши хранятся в ViceCheats.ini и работают при закрытом меню. По умолчанию ничего не назначено."),
        []() -> std::string {
            int n = 0;
            for (const BindEntry& b : g_binds)
                if (b.vk > 0) ++n;
            return std::to_string(n) + " / " + std::to_string(g_binds.size());
        }));
    p->rows.push_back(makeAction(
        L("Reset All Keybinds", "Сбросить все клавиши"),
        L("Removes every assigned key. The player can bind them again at any time.",
          "Убирает все назначенные клавиши. Их можно назначить заново в любой момент."),
        []() {
            resetAllBinds();
            notifyMsg("All keybinds cleared", "Все клавиши сброшены");
        }));
    for (int i = 0; i < static_cast<int>(g_binds.size()); ++i) {
        const BindEntry& b = g_binds[static_cast<size_t>(i)];
        Row r;
        r.kind = RowKind::Action;
        r.label = L(b.en, b.ru);
        r.desc = b.toggle
                     ? L("ENTER: assign a key — it will toggle this feature while the menu is closed. ESC cancels, DELETE clears.",
                         "ENTER: назначить клавишу — она будет переключать функцию при закрытом меню. ESC — отмена, DELETE — очистить.")
                     : L("ENTER: assign a key — it will run this action while the menu is closed. ESC cancels, DELETE clears.",
                         "ENTER: назначить клавишу — она будет выполнять действие при закрытом меню. ESC — отмена, DELETE — очистить.");
        r.valueFn = [i]() { return vkName(g_binds[static_cast<size_t>(i)].vk); };
        r.action = [i]() {
            g_captureBind = i;
            clearPendingHits();
        };
        p->rows.push_back(std::move(r));
    }
    return p;
}

static PagePtr pageAbout() {
    auto p = std::make_shared<Page>();
    p->title = L("About", "О меню");
    p->rows.push_back(makeInfo(
        L("ViceCheats", "ViceCheats"),
        L("Dark-edition trainer for GTA VI (Xbox build 1.0.2.1) with animated UI and keybinds.",
          "Трейнер в тёмной теме для GTA VI (сборка Xbox 1.0.2.1) с анимациями и назначаемыми клавишами."),
        []() -> std::string { return std::string("v") + kMenuVersion; }));
    p->rows.push_back(makeInfo(
        L("Author", "Автор"),
        L("Redesign, new features, localisation and settings by vunya100.",
          "Редизайн, новые функции, локализация и настройки — vunya100."),
        []() -> std::string { return "vunya100"; }));
    p->rows.push_back(makeInfo(
        L("ViceHook version", "Версия ViceHook"),
        L("Runtime version reported by ViceHook.dll.", "Версия, которую сообщает ViceHook.dll."),
        []() -> std::string {
            if (!pGetHookVersion) return L("unknown", "неизвестно");
            const uint32_t v = pGetHookVersion();
            char b[32];
            std::snprintf(b, sizeof(b), "%u.%u.%u", (v >> 16) & 0xFF, (v >> 8) & 0xFF, v & 0xFF);
            return b;
        }));
    p->rows.push_back(makeInfo(
        L("Game build", "Сборка игры"),
        L("Game version signature reported by ViceHook (expected 1.0.2.1).",
          "Сигнатура версии игры от ViceHook (ожидается 1.0.2.1)."),
        []() -> std::string {
            if (!pGetGameVersion) return L("unknown", "неизвестно");
            char b[32];
            std::snprintf(b, sizeof(b), "0x%08X", pGetGameVersion());
            return b;
        }));
    p->rows.push_back(makeInfo(
        L("Themes", "Темы"),
        L("Number of built-in dark colour themes.", "Количество встроенных тёмных тем."),
        []() -> std::string { return std::to_string(kThemeCount); }));
    p->rows.push_back(makeInfo(
        L("Settings file", "Файл настроек"),
        L("Settings, keybinds and saved locations are stored next to ViceCheats.asi as ViceCheats.ini.",
          "Настройки, клавиши и сохранённые места хранятся рядом с ViceCheats.asi в файле ViceCheats.ini."),
        []() -> std::string { return "ViceCheats.ini"; }));
    p->rows.push_back(makeInfo(
        L("Keybinds", "Клавиши"),
        L("F1 opens and closes the menu. UP/DOWN move, LEFT/RIGHT change, ENTER selects, ESC goes back. Custom keys are assigned in Settings -> Keybinds.",
          "F1 открывает и закрывает меню. ВВЕРХ/ВНИЗ — выбор, ВЛЕВО/ВПРАВО — изменить, ENTER — выбрать, ESC — назад. Свои клавиши назначаются в «Настройки -> Клавиши»."),
        []() -> std::string { return L("F1 (fixed)", "F1 (фиксировано)"); }));
    return p;
}

static PagePtr pageSettings() {
    auto p = std::make_shared<Page>();
    p->title = L("Settings", "Настройки");
    p->rows.push_back(makeChoice(
        L("Language", "Язык"),
        L("Interface and notification language: English or Russian.",
          "Язык интерфейса и уведомлений: English или Русский."),
        []() -> std::string { return C.language == 1 ? "Русский" : "English"; },
        [](int d) { changeLanguage(C.language + d); }, "NEW"));
    p->rows.push_back(makeChoice(
        L("Theme", "Тема"),
        std::string(L("Dark colour theme of the menu. Built-in themes: ",
                      "Тёмная цветовая тема меню. Встроенных тем: ")) +
            std::to_string(kThemeCount) + ".",
        []() -> std::string { return themeName(C.theme); },
        [](int d) {
            C.theme = ((C.theme + d) % kThemeCount + kThemeCount) % kThemeCount;
            settingsTouched();
            notifyf2("Theme: %s", "Тема: %s", themeName(C.theme));
        },
        "NEW"));
    p->rows.push_back(makeChoice(
        L("UI Scale", "Масштаб интерфейса"),
        L("Size of the menu on screen: small, normal or large.",
          "Размер меню на экране: мелкий, обычный или крупный."),
        []() -> std::string { return uiScaleName(C.uiScale); },
        [](int d) {
            C.uiScale = clampi(C.uiScale + d, 0, 2);
            settingsTouched();
            notifyf2("UI scale: %s", "Масштаб интерфейса: %s", uiScaleName(C.uiScale));
        },
        "NEW"));
    p->rows.push_back(makeChoice(
        L("Menu Opacity", "Прозрачность меню"),
        L("Background opacity of the menu card: 85%, 92% or 100%.",
          "Прозрачность фона карточки меню: 85%, 92% или 100%."),
        []() -> std::string { return opacityName(C.opacity); },
        [](int d) {
            C.opacity = clampi(C.opacity + d, 0, 2);
            settingsTouched();
            notifyf2("Menu opacity: %s", "Прозрачность меню: %s", opacityName(C.opacity));
        },
        "NEW"));
    p->rows.push_back(makeToggle(
        L("Dim Background", "Затемнять фон"),
        L("Darkens the game behind the open menu so it is easier to read.",
          "Затемняет игру за открытым меню, чтобы текст читался легче."),
        &C.dimBackground,
        [](bool on) -> bool {
            settingsTouched();
            notifyf2("Dim background: %s", "Затемнение фона: %s", on ? stateOn() : stateOff());
            return false;
        },
        "NEW"));
    p->rows.push_back(makeToggle(
        L("Animations", "Анимации"),
        L("Smooth highlight glide, page transitions and fade-in. Turn off for the lightest possible drawing.",
          "Плавное скольжение выделения, переходы страниц и появление. Выключите для максимально лёгкой отрисовки."),
        &C.animations, [](bool) -> bool { settingsTouched(); return true; }, "NEW"));
    p->rows.push_back(makeToggle(
        L("Header Clock", "Часы в шапке"),
        L("Shows the in-game clock and page counter in the header.",
          "Показывает игровые часы и номер пункта в шапке меню."),
        &C.showClock, [](bool) -> bool { settingsTouched(); return true; }));
    p->rows.push_back(makeToggle(
        L("Show NEW Badges", "Показывать метки NEW"),
        L("Shows the NEW badge next to freshly added features.",
          "Показывает метку NEW рядом с новыми функциями."),
        &C.showBadges, [](bool) -> bool { settingsTouched(); return true; }));
    p->rows.push_back(makeToggle(
        L("Coords & Speed HUD", "HUD координат и скорости"),
        L("Shows clock, coordinates, heading and speed in the corner while the menu is closed.",
          "Показывает часы, координаты, курс и скорость в углу, когда меню закрыто."),
        &C.showHud,
        [](bool on) -> bool {
            g_hudValid = false;
            settingsTouched();
            notifyf2("Coords & Speed HUD: %s", "HUD координат и скорости: %s", on ? stateOn() : stateOff());
            return false;
        },
        "NEW"));
    p->rows.push_back(makeSub(
        L("Keybinds", "Клавиши"),
        L("Assign any key to a toggle or action. Nothing is bound by default.",
          "Назначьте любую клавишу на переключатель или действие. По умолчанию ничего не назначено."),
        pageKeybinds, "NEW"));
    p->rows.push_back(makeToggle(
        L("Auto-save", "Автосохранение"),
        L("Automatically writes ViceCheats.ini when settings change or the menu closes.",
          "Автоматически сохраняет ViceCheats.ini при изменении настроек и закрытии меню."),
        &C.autoSave, [](bool on) -> bool {
            if (on) saveConfig();
            return true;
        }));
    p->rows.push_back(makeAction(
        L("Save Settings Now", "Сохранить настройки"),
        L("Writes the current settings to ViceCheats.ini right now.",
          "Сразу записывает текущие настройки в ViceCheats.ini."),
        []() {
            if (saveConfig()) notifyMsg("Settings saved to ViceCheats.ini", "Настройки сохранены в ViceCheats.ini");
            else notifyMsg("Could not save settings (see ViceHook.log)", "Не удалось сохранить настройки (см. ViceHook.log)");
        }));
    p->rows.push_back(makeAction(
        L("Reset Settings", "Сбросить настройки"),
        L("Restores default theme, language, scale, animations and UI toggles (keybinds are kept).",
          "Сбрасывает тему, язык, масштаб, анимации и переключатели интерфейса (клавиши сохраняются)."),
        []() {
            resetUiConfig();
            g_pageNeedsRebuild = true;
            g_hudValid = false;
            saveConfig();
            notifyMsg("Settings reset to defaults", "Настройки сброшены к стандартным");
        }));
    p->rows.push_back(makeSub(
        L("About ViceCheats", "О ViceCheats"),
        L("Version, authors, ViceHook and game build information.",
          "Версия, авторы, сведения о ViceHook и сборке игры."),
        pageAbout));
    return p;
}
// ---------------------------------------------------------------------------
// Input, key bindings and navigation
// ---------------------------------------------------------------------------
struct FrameState {
    std::function<PagePtr()> build;
    int sel = 0;
    int scroll = 0;
};

static bool g_menuOpen = false;
static PagePtr g_page;
static std::vector<FrameState> g_stack;

static const int kVisibleRows = 11;

// Animation state (drawn in ui6; all time-based, zero work when C.animations is off).
static ULONGLONG g_openAnimStart = 0;
static ULONGLONG g_pageAnimStart = 0;
static ULONGLONG g_descAnimStart = 0;
static std::string g_pageAnimTitle;
static int g_descAnimRow = -1;
static float g_animSel = -1.0f;
static int g_animSelScroll = -1;
static ULONGLONG g_lastDrawMs = 0;

static void clearPendingHits() {
    for (int i = 0; i < 256; ++i) g_kbHits[i].store(0, std::memory_order_relaxed);
}

// Consumes one key-down event for vk. Uses ViceHook's raw keyboard handler when available,
// with a GetAsyncKeyState fallback that does not rely on blocked keys.
static bool takeHit(int vk) {
    if (vk <= 0 || vk >= 256) return false;
    if (g_kbHandlerActive) {
        return g_kbHits[vk].exchange(0, std::memory_order_relaxed) != 0;
    }
    static bool prev[256] = {};
    const SHORT s = GetAsyncKeyState(vk);
    const bool down = (s & 0x8000) != 0;
    const bool hit = ((s & 1) != 0) || (down && !prev[vk]);
    prev[vk] = down;
    return hit;
}

struct RepeatKey {
    ULONGLONG next = 0;
};
static RepeatKey g_repUp, g_repDown, g_repPadUp, g_repPadDown;

static bool repeatPressed(int vk, RepeatKey& rk, ULONGLONG now) {
    if (takeHit(vk)) {
        rk.next = now + 330;
        return true;
    }
    if (!keyHeld(vk)) {
        rk.next = 0;
        return false;
    }
    if (rk.next == 0) rk.next = now + 330;
    if (now >= rk.next) {
        rk.next = now + 85;
        return true;
    }
    return false;
}

static void blockMenuKeys() {
    if (!pBlockGameKey || !g_kbHandlerActive) return;
    static const int keys[] = {
        VK_F1, VK_UP, VK_DOWN, VK_LEFT, VK_RIGHT, VK_RETURN, VK_ESCAPE, VK_BACK,
        VK_GAMEPAD_A, VK_GAMEPAD_B, VK_GAMEPAD_DPAD_UP, VK_GAMEPAD_DPAD_DOWN, VK_GAMEPAD_DPAD_LEFT,
        VK_GAMEPAD_DPAD_RIGHT
    };
    for (int k : keys) pBlockGameKey(k);
    if (pBlockGameInput) pBlockGameInput(2);  // VH_BLOCK_PAD_NAV
}

static void rebuildPage() {
    g_pageNeedsRebuild = false;
    if (g_stack.empty()) {
        g_page.reset();
        return;
    }
    g_page = g_stack.back().build();
    if (!g_page) g_page = std::make_shared<Page>();
    if (g_page->rows.empty()) {
        g_page->rows.push_back(makeAction(
            L("(empty)", "(пусто)"), L("Nothing to select on this page.", "На этой странице нечего выбрать."),
            []() {}));
    }
    FrameState& fs = g_stack.back();
    const int n = static_cast<int>(g_page->rows.size());
    fs.sel = clampi(fs.sel, 0, n - 1);
}

static void pushPage(std::function<PagePtr()> build) {
    g_stack.push_back(FrameState{std::move(build), 0, 0});
    g_animSel = -1.0f;
    g_animSelScroll = -1;
    rebuildPage();
}

static void closeMenu() {
    g_menuOpen = false;
    g_captureBind = -1;
    g_stack.clear();
    g_page.reset();
    if (C.autoSave && g_configLoaded) saveConfig();
    clearPendingHits();
    logf("menu closed");
}

static void openMenu() {
    const ULONGLONG now = nowMs();
    g_menuOpen = true;
    g_captureBind = -1;
    g_openAnimStart = C.animations ? now : 0;
    g_pageAnimStart = g_openAnimStart;
    g_pageAnimTitle.clear();
    g_descAnimStart = now;
    g_descAnimRow = -1;
    g_animSel = -1.0f;
    g_animSelScroll = -1;
    g_stack.clear();
    g_stack.push_back(FrameState{pageRoot, 0, 0});
    rebuildPage();
    clearPendingHits();
    logf("menu opened");
}

static void moveSelection(int d) {
    if (!g_page || g_stack.empty()) return;
    FrameState& fs = g_stack.back();
    const int n = static_cast<int>(g_page->rows.size());
    if (n <= 0) return;
    fs.sel = ((fs.sel + d) % n + n) % n;
}

static void changeRow(Row& r, int d) {
    if (r.kind == RowKind::Choice) {
        if (r.change) r.change(d);
    } else if (r.kind == RowKind::Toggle) {
        if (r.toggleSet && r.toggleGet) {
            const bool cur = r.toggleGet();
            if (d < 0 && cur) r.toggleSet(false);
            else if (d > 0 && !cur) r.toggleSet(true);
        }
    }
}

// Returns true when the page stack changed (submenu opened).
static bool activateRow(Row& r) {
    switch (r.kind) {
        case RowKind::Action:
            if (r.action) r.action();
            return false;
        case RowKind::Toggle:
            if (r.toggleSet && r.toggleGet) r.toggleSet(!r.toggleGet());
            return false;
        case RowKind::Choice:
            if (r.change) r.change(1);
            return false;
        case RowKind::Submenu:
            if (r.open) {
                auto open = r.open;
                pushPage(std::move(open));
                return true;
            }
            return false;
        case RowKind::Info:
            if (r.action) r.action();
            return false;
    }
    return false;
}

// --- Key bindings -----------------------------------------------------------
// While the menu is closed, bound keys toggle features / run actions.
static void tickBinds() {
    ensureBindsInitialized();
    for (BindEntry& b : g_binds) {
        if (b.vk <= 0) continue;
        if (!takeHit(b.vk)) continue;
        if (b.toggle) {
            const bool cur = b.get ? b.get() : false;
            const bool ok = b.set ? b.set(!cur) : false;
            if (ok) notifyf2("%s: %s", "%s: %s", L(b.en, b.ru), !cur ? stateOn() : stateOff());
        } else if (b.run) {
            b.run();
        }
        return;  // one bind per frame
    }
}

// While capturing, the next key press is assigned to g_captureBind.
static void handleBindCapture() {
    if (g_captureBind < 0 || g_captureBind >= static_cast<int>(g_binds.size())) {
        g_captureBind = -1;
        return;
    }
    int pressed = 0;
    for (int vk = 0x08; vk <= 0xFE; ++vk) {
        if (!takeHit(vk)) continue;
        if (!pressed) pressed = vk;
    }
    if (!pressed) return;
    clearPendingHits();
    const int idx = g_captureBind;
    const BindEntry& b = g_binds[static_cast<size_t>(idx)];
    const char* label = L(b.en, b.ru);
    if (pressed == VK_F1) {
        closeMenu();
        return;
    }
    if (pressed == VK_ESCAPE) {
        g_captureBind = -1;
        notifyMsg("Key assignment cancelled", "Назначение клавиши отменено");
        return;
    }
    if (pressed == VK_DELETE || pressed == VK_BACK) {
        setBindVk(idx, 0);
        g_captureBind = -1;
        notifyf2("%s: key cleared", "%s: клавиша очищена", label);
        return;
    }
    if (!isBindableKey(pressed)) {
        notifyMsg("This key cannot be bound, try another", "Эту клавишу нельзя назначить, попробуйте другую");
        return;
    }
    // One key - one bind: remove the same key from any other entry.
    for (int j = 0; j < static_cast<int>(g_binds.size()); ++j) {
        if (j != idx && g_binds[static_cast<size_t>(j)].vk == pressed) {
            g_binds[static_cast<size_t>(j)].vk = 0;
        }
    }
    setBindVk(idx, pressed);
    g_captureBind = -1;
    notifyf2("%s: %s", "%s: %s", label, vkName(pressed).c_str());
}

static void updateMenu(ULONGLONG now) {
    if (!g_kbRegistered) kbAttach();  // register on the script thread, outside the loader lock
    if (g_menuOpen && g_captureBind >= 0) {
        blockMenuKeys();
        if (g_menuOpen && g_captureBind >= 0) handleBindCapture();
        return;
    }
    if (takeHit(VK_F1)) {
        if (g_menuOpen) closeMenu();
        else openMenu();
        return;
    }
    if (!g_menuOpen) {
        tickBinds();
        return;
    }

    blockMenuKeys();
    if (g_stack.empty()) {
        closeMenu();
        return;
    }
    if (g_pageNeedsRebuild) rebuildPage();
    if (!g_page || g_stack.empty()) return;

    if (takeHit(VK_ESCAPE) || takeHit(VK_BACK) || takeHit(VK_GAMEPAD_B)) {
        if (g_stack.size() > 1) {
            g_stack.pop_back();
            g_animSel = -1.0f;
            g_animSelScroll = -1;
            rebuildPage();
        } else {
            closeMenu();
        }
        return;
    }

    bool upHit = repeatPressed(VK_UP, g_repUp, now);
    if (repeatPressed(VK_GAMEPAD_DPAD_UP, g_repPadUp, now)) upHit = true;
    bool downHit = repeatPressed(VK_DOWN, g_repDown, now);
    if (repeatPressed(VK_GAMEPAD_DPAD_DOWN, g_repPadDown, now)) downHit = true;
    if (upHit != downHit) moveSelection(downHit ? 1 : -1);

    if (!g_page || g_stack.empty()) return;
    const int n = static_cast<int>(g_page->rows.size());
    if (n <= 0) return;

    FrameState& fs = g_stack.back();
    Row& r = g_page->rows[static_cast<size_t>(clampi(fs.sel, 0, n - 1))];

    bool dirty = false;
    bool rightHit = takeHit(VK_RIGHT);
    if (takeHit(VK_GAMEPAD_DPAD_RIGHT)) rightHit = true;
    bool leftHit = takeHit(VK_LEFT);
    if (takeHit(VK_GAMEPAD_DPAD_LEFT)) leftHit = true;
    if (rightHit != leftHit) {
        changeRow(r, rightHit ? 1 : -1);
        dirty = true;
    }

    bool enterHit = takeHit(VK_RETURN);
    if (takeHit(VK_GAMEPAD_A)) enterHit = true;
    if (enterHit) {
        // Copy what we need before pushPage may release this page.
        const RowKind kind = r.kind;
        std::function<PagePtr()> open = (kind == RowKind::Submenu) ? r.open : std::function<PagePtr()>();
        if (kind == RowKind::Submenu && open) {
            pushPage(std::move(open));
            return;
        }
        activateRow(r);
        dirty = true;
        if (g_captureBind >= 0) return;
    }
    if ((dirty || g_pageNeedsRebuild) && !g_stack.empty()) rebuildPage();
}
// ---------------------------------------------------------------------------
// Drawing (time-based animations: fade-in, highlight glide, page slide)
// ---------------------------------------------------------------------------
static float g_uiAlpha = 1.0f;

static inline uint32_t scaledAlpha(uint32_t rgba, float mul) {
    if (mul >= 0.999f) return rgba;
    const int a = static_cast<int>((rgba & 0xFF) * clampf(mul, 0.0f, 1.0f) + 0.5f);
    return (rgba & 0xFFFFFF00u) | static_cast<uint32_t>(a & 0xFF);
}

static void dRect(float x, float y, float w, float h, uint32_t rgba) {
    if (pDrawRect && w > 0.0f && h > 0.0f) pDrawRect(x, y, w, h, scaledAlpha(rgba, g_uiAlpha));
}

static void dText(const std::string& text, float x, float y, float size, uint32_t rgba, int align) {
    if (pDrawText && !text.empty()) pDrawText(text.c_str(), x, y, size, scaledAlpha(rgba, g_uiAlpha), align);
}

static inline float opacityFactor() {
    return kOpacityPct[clampi(C.opacity, 0, 2)] / 100.0f;
}

static inline uint32_t surf(uint32_t rgb, int baseAlpha = 255) {
    return withA(rgb, static_cast<int>(baseAlpha * opacityFactor() + 0.5f));
}

// Eased progress 0..1 for an animation that started at `start` and lasts durMs.
static float animP(ULONGLONG start, int durMs) {
    if (!C.animations || start == 0 || durMs <= 0) return 1.0f;
    const ULONGLONG now = nowMs();
    const float t = now <= start ? 0.0f : clampf(static_cast<float>(now - start) / static_cast<float>(durMs), 0.0f, 1.0f);
    const float u = 1.0f - t;
    return 1.0f - u * u * u;  // ease-out cubic
}

// Rectangle with rounded corners built from a handful of strips (the overlay only has drawRect).
static void fillRounded(float x, float y, float w, float h, float r, uint32_t color) {
    if (w <= 0.0f || h <= 0.0f) return;
    if (r <= 0.0f || r * 2.0f >= h || r * 2.0f >= w) {
        dRect(x, y, w, h, color);
        return;
    }
    const int steps = 3;
    const float sh = r / steps;
    for (int k = 0; k < steps; ++k) {
        const float dy = (k + 0.5f) * sh;
        const float rem = r - dy;
        const float inset = r - std::sqrt(std::max(0.0f, r * r - rem * rem));
        dRect(x + inset, y + k * sh, w - 2.0f * inset, sh + 0.0004f, color);
        dRect(x + inset, y + h - (k + 1) * sh, w - 2.0f * inset, sh + 0.0004f, color);
    }
    dRect(x, y + r, w, h - 2.0f * r, color);
}

static void fillRoundedTop(float x, float y, float w, float h, float r, uint32_t color) {
    fillRounded(x, y, w, h, r, color);
    dRect(x, y + r, w, std::max(0.0f, h - r), color);
}

static void drawMenu(const PagePtr& page) {
    g_uiAlpha = 1.0f;
    if (!page || g_stack.empty()) return;
    FrameState& fs = g_stack.back();
    const int n = static_cast<int>(page->rows.size());
    if (n <= 0) return;
    fs.sel = clampi(fs.sel, 0, n - 1);

    const ULONGLONG now = nowMs();
    if (g_pageAnimTitle != page->title) {
        g_pageAnimTitle = page->title;
        g_pageAnimStart = C.animations ? now : 0;
        g_descAnimRow = -1;
        g_animSel = -1.0f;
        g_animSelScroll = -1;
    }
    if (g_descAnimRow != fs.sel) {
        g_descAnimRow = fs.sel;
        g_descAnimStart = C.animations ? now : 0;
    }
    const float openT = animP(g_openAnimStart, 190);
    const float pageT = animP(g_pageAnimStart, 140);
    const float descT = animP(g_descAnimStart, 130);

    const Theme& T = currentTheme();
    const float s = uiScale();
    const float Y = 0.105f * s;
    const float W = 0.310f * s;
    const float HEAD = 0.070f * s;
    const float ROW = 0.0355f * s;
    const float DESC = 0.057f * s;
    const float FOOT = 0.030f * s;
    const float PADX = 0.016f * s;
    const float R = 0.011f * s;
    const float X = 0.032f * s + (1.0f - openT) * 0.020f * s + (1.0f - pageT) * 0.012f * s;

    const int vis = kVisibleRows;
    const int shown = std::min(n, vis);
    const int maxScroll = std::max(0, n - vis);
    if (fs.sel < fs.scroll) fs.scroll = fs.sel;
    if (fs.sel >= fs.scroll + vis) fs.scroll = fs.sel - vis + 1;
    fs.scroll = clampi(fs.scroll, 0, maxScroll);
    const int first = fs.scroll;

    // Smoothly glide the highlight to the selected row (snaps on scroll jumps / wraps).
    const float targetSel = static_cast<float>(fs.sel);
    if (!C.animations || g_animSel < 0.0f || g_animSelScroll != fs.scroll ||
        std::fabs(g_animSel - targetSel) > static_cast<float>(std::max(1, shown - 1)) + 0.5f) {
        g_animSel = targetSel;
    } else {
        const float dt = g_lastDrawMs ? clampf(static_cast<float>(now - g_lastDrawMs) / 1000.0f, 0.0f, 0.05f) : 0.016f;
        const float k = 1.0f - std::exp(-dt * 28.0f);
        g_animSel += (targetSel - g_animSel) * k;
        if (std::fabs(g_animSel - targetSel) < 0.003f) g_animSel = targetSel;
    }
    g_animSelScroll = fs.scroll;
    g_lastDrawMs = now;
    g_uiAlpha = openT * (0.45f + 0.55f * pageT);

    const float top = Y + HEAD + 0.005f * s;
    const float bodyH = shown * ROW + 0.006f * s;
    const float descY = top + bodyH;
    const float footY = descY + DESC;
    const float H = (footY + FOOT + R * 0.35f) - Y;

    const float pulse = C.animations ? (0.5f + 0.5f * std::sin(static_cast<float>(now) * 0.0028f)) : 0.0f;
    const uint32_t ACCENT = T.accent;
    const uint32_t ACCENT_SOFT = withA(T.accent, 0xC0);
    const uint32_t WHITE = 0xFFFFFFFF;
    const uint32_t TEXT = T.text;
    const uint32_t DIM = T.dim;
    const uint32_t SOFT = T.soft;
    const uint32_t GOLD = 0xF2C94CFF;
    const uint32_t ON_DARK = withA(T.bg, 0xFF);

    if (C.dimBackground) dRect(0.0f, 0.0f, 1.0f, 1.0f, 0x0000009C);

    // Soft drop shadow + dark card
    fillRounded(X + 0.0050f * s, Y + 0.0070f * s, W, H, R, 0x0000003A);
    fillRounded(X + 0.0025f * s, Y + 0.0035f * s, W, H, R, 0x00000050);
    fillRounded(X, Y, W, H, R, surf(T.bg));

    // Header
    fillRoundedTop(X, Y, W, HEAD, R, surf(T.header));
    const uint32_t accentPulse = blendRgb(T.accent, 0xFFFFFFFF, 0.30f * pulse);
    dRect(X + R, Y, W - 2.0f * R, 0.0032f * s, withA(accentPulse, 0xD8 + static_cast<int>(0x27 * pulse)));
    dRect(X, Y + HEAD - 0.0011f * s, W, 0.0011f * s, 0xFFFFFF14);

    const std::string ver = std::string("v") + kMenuVersion;
    dText("VICECHEATS", X + PADX, Y + 0.0105f * s, 0.0260f * s, WHITE, 0);
    dText(std::string("от vunya100   \xC2\xB7   ") + ver, X + PADX, Y + 0.0400f * s, 0.0120f * s, ACCENT_SOFT, 0);

    const float titleSize = 0.0165f * s;
    const std::string title = fitText(page->title, titleSize, W * 0.50f);
    dText(title, X + W - PADX, Y + 0.0125f * s, titleSize, ACCENT, 2);
    char meta[64];
    if (C.showClock) {
        int ch = 0, cm = 0;
        const int h = CLOCK::GET_CLOCK_HOURS();
        const int m = CLOCK::GET_CLOCK_MINUTES();
        if (h >= 0 && h < 24) ch = h;
        if (m >= 0 && m < 60) cm = m;
        std::snprintf(meta, sizeof(meta), "%02d:%02d   \x7C   %d / %d", ch, cm, fs.sel + 1, n);
    } else {
        std::snprintf(meta, sizeof(meta), "%d / %d", fs.sel + 1, n);
    }
    dText(meta, X + W - PADX, Y + 0.0405f * s, 0.0120f * s, DIM, 2);

    // Rows: pass 1 - backgrounds and the gliding highlight
    const float labelSize = 0.0180f * s;
    const float smallSize = 0.0105f * s;
    const float rowX = X + 0.007f * s;
    const float rowW = W - 0.014f * s;
    const float rowH = ROW - 0.004f * s;
    const float rightX = X + W - PADX - 0.002f * s;
    const float labelX = X + 0.0195f * s;

    for (int k = 0; k < shown; ++k) {
        const int i = first + k;
        const float rowY = top + k * ROW + 0.002f * s;
        if (i & 1) fillRounded(rowX, rowY, rowW, rowH, 0.0075f * s, 0xFFFFFF07);
    }
    const float selK = clampf(g_animSel - static_cast<float>(first), 0.0f, static_cast<float>(shown - 1));
    const float selY = top + selK * ROW + 0.002f * s;
    fillRounded(rowX, selY, rowW, rowH, 0.0075f * s, surf(T.sel, 0xF4));
    fillRounded(rowX + 0.0018f * s, selY + 0.0045f * s, 0.0034f * s, rowH - 0.009f * s, 0.0017f * s,
                withA(T.accent, 0xD0 + static_cast<int>(0x2F * pulse)));

    // Rows: pass 2 - labels, values, pills and badges
    for (int k = 0; k < shown; ++k) {
        const int i = first + k;
        const Row& r = page->rows[static_cast<size_t>(i)];
        const float y = top + k * ROW;
        const float rowY = y + 0.002f * s;
        const bool selected = (i == fs.sel);

        const float textY = rowY + rowH * 0.20f;
        std::string right;
        uint32_t rc = SOFT;
        float rightSize = 0.0150f * s;
        float reserve = 0.0f;
        int rightMode = 0;  // 0 none, 1 text, 2 pill, 3 arrow
        bool pillOn = false;

        switch (r.kind) {
            case RowKind::Toggle: {
                const bool on = r.toggleGet ? r.toggleGet() : false;
                right = on ? stateOn() : stateOff();
                pillOn = on;
                rightMode = 2;
                reserve = textW(right.c_str(), smallSize) + 0.018f * s;
                break;
            }
            case RowKind::Choice:
                right = "< " + (r.valueFn ? r.valueFn() : std::string()) + " >";
                rc = selected ? WHITE : SOFT;
                rightMode = 1;
                reserve = textW(right.c_str(), rightSize);
                break;
            case RowKind::Submenu:
                right = ">";
                rc = selected ? ACCENT : DIM;
                rightSize = labelSize;
                rightMode = 3;
                reserve = textW(right.c_str(), rightSize);
                break;
            case RowKind::Info:
                right = r.valueFn ? r.valueFn() : std::string();
                rc = GOLD;
                rightSize = 0.0160f * s;
                rightMode = 1;
                reserve = textW(right.c_str(), rightSize);
                break;
            case RowKind::Action:
                if (r.valueFn) {
                    right = r.valueFn();
                    const bool bound = right != L("Not set", "Не задана");
                    rc = bound ? (selected ? WHITE : SOFT) : DIM;
                    rightSize = 0.0145f * s;
                    rightMode = 1;
                    reserve = textW(right.c_str(), rightSize);
                }
                break;
        }

        const float labelMax = rightX - labelX - reserve - 0.012f * s;
        const std::string label = fitText(r.label, labelSize, labelMax);
        dText(label, labelX, textY, labelSize, selected ? WHITE : TEXT, 0);

        if (rightMode == 1) {
            dText(right, rightX, textY + (labelSize - rightSize) * 0.42f, rightSize, rc, 2);
        } else if (rightMode == 2) {
            const float pw = textW(right.c_str(), smallSize) + 0.016f * s;
            const float ph = 0.0190f * s;
            const float px = rightX - pw;
            const float py = rowY + (rowH - ph) * 0.5f;
            fillRounded(px, py, pw, ph, ph * 0.5f, pillOn ? ACCENT : 0xFFFFFF1C);
            dText(right, px + pw * 0.5f, py + ph * 0.11f, smallSize, pillOn ? ON_DARK : DIM, 1);
        } else if (rightMode == 3) {
            dText(right, rightX - 0.003f * s, textY, rightSize, rc, 2);
        }

        if (C.showBadges && !r.badge.empty()) {
            const float bs = 0.0098f * s;
            const float bw = textW(r.badge.c_str(), bs) + 0.012f * s;
            const float bh = 0.0160f * s;
            const float bx = labelX + textW(label.c_str(), labelSize) + 0.008f * s;
            const float by = rowY + (rowH - bh) * 0.5f;
            const float limit = rightX - reserve - 0.008f * s;
            if (bx + bw <= limit + 0.003f) {
                fillRounded(bx, by, bw, bh, bh * 0.5f, withA(GOLD, 0x30));
                dText(r.badge, bx + bw * 0.5f, by + bh * 0.10f, bs, GOLD, 1);
            }
        }
    }

    // Scrollbar
    if (n > vis) {
        const float sx = X + W - 0.0058f * s;
        const float trackH = shown * ROW - 0.004f * s;
        fillRounded(sx, top + 0.002f * s, 0.0020f * s, trackH, 0.001f * s, 0xFFFFFF18);
        const float thumbH = std::max(0.018f * s, trackH * static_cast<float>(shown) / static_cast<float>(n));
        const float frac = maxScroll > 0 ? static_cast<float>(fs.scroll) / static_cast<float>(maxScroll) : 0.0f;
        fillRounded(sx, top + 0.002f * s + (trackH - thumbH) * frac, 0.0020f * s, thumbH, 0.0010f * s, ACCENT_SOFT);
    }

    // Description block with accent bar (fades and slides in when the selection changes)
    const float dOff = (1.0f - descT) * 0.004f * s;
    const int descAlpha = static_cast<int>(0xBD * (0.35f + 0.65f * descT));
    dRect(X + PADX, descY + 0.001f * s, W - 2.0f * PADX, 0.001f * s, 0xFFFFFF14);
    const Row& selRow = page->rows[static_cast<size_t>(fs.sel)];
    std::string desc = selRow.desc;
    if (desc.empty()) {
        switch (selRow.kind) {
            case RowKind::Submenu:
                desc = L("Press ENTER to open.", "Нажмите ENTER, чтобы открыть.");
                break;
            case RowKind::Toggle:
                desc = L("Press ENTER, LEFT or RIGHT to toggle.", "Нажмите ENTER, ВЛЕВО или ВПРАВО, чтобы переключить.");
                break;
            case RowKind::Choice:
                desc = L("Press LEFT/RIGHT to change, ENTER to cycle.", "ВЛЕВО/ВПРАВО — изменить, ENTER — следующий вариант.");
                break;
            case RowKind::Action:
                desc = L("Press ENTER to run.", "Нажмите ENTER, чтобы выполнить.");
                break;
            case RowKind::Info:
                desc = L("Press ENTER to refresh.", "Нажмите ENTER, чтобы обновить.");
                break;
        }
    }
    const float descSize = 0.0130f * s;
    const std::vector<std::string> lines = wrapText(desc, descSize, W - 2.0f * PADX - 0.010f * s, 2);
    if (!lines.empty()) {
        const float lineH = 0.0180f * s;
        const float barH = lines.size() * lineH - 0.004f * s;
        fillRounded(X + PADX, descY + 0.009f * s + dOff, 0.0028f * s, barH, 0.0014f * s, ACCENT_SOFT);
        for (size_t i = 0; i < lines.size(); ++i) {
            dText(lines[i], X + PADX + 0.010f * s, descY + 0.008f * s + dOff + i * lineH, descSize,
                  withA(0xBDCAD7, descAlpha), 0);
        }
    }

    // Footer
    fillRounded(X, footY, W, FOOT + R * 0.35f, R, surf(0x070B10, 0xFC));
    dRect(X + R, footY, W - 2.0f * R, FOOT + R * 0.35f, surf(0x070B10, 0xFC));
    dRect(X, footY, W, 0.0010f * s, 0xFFFFFF10);
    const float footSize = 0.0115f * s;
    const std::string hint = L(
        "UP/DOWN  Move    ENTER  Select    ESC  Back",
        "ВВЕРХ/ВНИЗ  Выбор    ENTER  Выбрать    ESC  Назад");
    const std::string closeHint = L("F1  Close", "F1  Закрыть");
    const float closeW = textW(closeHint.c_str(), footSize);
    const std::string hintFit = fitText(hint, footSize, W - 2.0f * PADX - closeW - 0.010f * s);
    dText(hintFit, X + PADX, footY + 0.0085f * s, footSize, DIM, 0);
    dText(closeHint, X + W - PADX, footY + 0.0085f * s, footSize, ACCENT_SOFT, 2);

    g_uiAlpha = 1.0f;

    // Key assignment modal
    if (g_captureBind >= 0 && g_captureBind < static_cast<int>(g_binds.size())) {
        const BindEntry& b = g_binds[static_cast<size_t>(g_captureBind)];
        const float mw = std::max(0.34f * s, 0.16f * s + textW(L(b.en, b.ru), 0.021f * s));
        const float mh = 0.130f * s;
        const float mx = 0.5f - mw * 0.5f;
        const float my = 0.42f - mh * 0.5f;
        const float mr = 0.012f * s;
        dRect(0.0f, 0.0f, 1.0f, 1.0f, 0x000000B8);
        fillRounded(mx + 0.004f * s, my + 0.006f * s, mw, mh, mr, 0x00000060);
        fillRounded(mx, my, mw, mh, mr, surf(T.bg, 0xFC));
        fillRoundedTop(mx, my, mw, 0.034f * s, mr, surf(T.header, 0xFC));
        dRect(mx + mr, my, mw - 2.0f * mr, 0.0028f * s, T.accent);
        dText(L("ASSIGN KEY", "НАЗНАЧЕНИЕ КЛАВИШИ"), mx + mw * 0.5f, my + 0.010f * s, 0.0140f * s, T.accent, 1);
        dText(fitText(L(b.en, b.ru), 0.021f * s, mw - 0.030f * s), mx + mw * 0.5f, my + 0.046f * s, 0.021f * s, 0xFFFFFFFF, 1);
        dText(L("Press a key...   ESC - cancel   DELETE - clear", "Нажмите клавишу...   ESC - отмена   DELETE - очистить"),
              mx + mw * 0.5f, my + 0.094f * s, 0.0115f * s, T.dim, 1);
    }
}

// Small always-on overlay shown while the menu is closed (Settings -> Coords & Speed HUD).
static void drawHud() {
    g_uiAlpha = 1.0f;
    if (!C.showHud || !g_hudValid) return;
    const Theme& T = currentTheme();
    const float s = uiScale();
    const float timeSize = 0.0160f * s;
    const float lineSize = 0.0120f * s;
    float contentW = textW(g_hudTime.c_str(), timeSize) + textW("ViceCheats", 0.0095f * s) + 0.016f * s;
    contentW = std::max(contentW, textW(g_hudPos.c_str(), lineSize));
    contentW = std::max(contentW, textW(g_hudSpeed.c_str(), lineSize));
    contentW = std::max(contentW, textW(g_hudHeading.c_str(), 0.0115f * s));

    const float X = 0.022f * s;
    const float Y = 0.028f * s;
    const float PAD = 0.010f * s;
    const float W = contentW + 0.018f * s + PAD * 2.0f;
    const float H = 0.062f * s;
    const float R = 0.009f * s;

    fillRounded(X + 0.002f * s, Y + 0.003f * s, W, H, R, 0x00000045);
    fillRounded(X, Y, W, H, R, surf(T.bg, 0xE0));
    fillRounded(X + PAD, Y + 0.010f * s, 0.0028f * s, H - 0.020f * s, 0.0014f * s, T.accent);

    const float tx = X + PAD + 0.010f * s;
    const float rx = X + W - PAD;
    dText(g_hudTime, tx, Y + 0.0065f * s, timeSize, T.accent, 0);
    dText("ViceCheats", rx, Y + 0.0090f * s, 0.0095f * s, withA(T.accent, 0xA0), 2);
    dText(g_hudPos, tx, Y + 0.0270f * s, lineSize, T.text, 0);
    dText(g_hudHeading, rx, Y + 0.0275f * s, 0.0115f * s, withA(T.accent, 0xC8), 2);
    dText(g_hudSpeed, rx, Y + 0.0440f * s, lineSize, T.soft, 2);
}
