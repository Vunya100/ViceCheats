// ViceCheats - trainer for GTA VI (Xbox Series build 1.0.2.1) on ViceHook 0.10.1/0.12+.
// Created by vunya100 (v0.2).
// Features: animated UI, keybinds (unbound by default), saved locations and many more.

#define NOMINMAX
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstdarg>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <cctype>
#include <atomic>
#include <string>
#include <vector>
#include <functional>
#include <algorithm>
#include <limits>
#include <memory>
#include <unordered_map>

#include "spawnlist.h"
#include "weaponlist.h"
#include "weatherlist.h"
#include "natives.h"

static const char* const kMenuVersion = "0.2";

// ---------------------------------------------------------------------------
// ViceHook export pointers (filled in loadViceHook)
// ---------------------------------------------------------------------------
namespace vh {
void (*pNativeInit)(uint64_t) = nullptr;
void (*pNativePush64)(uint64_t) = nullptr;
uint64_t* (*pNativeCall)() = nullptr;
}

static HMODULE g_self = nullptr;
static HMODULE g_vh = nullptr;
static bool g_vhReady = false;
static std::string g_missingExports;

static void (*pScriptRegister)(HMODULE, void (*)()) = nullptr;
static void (*pScriptUnregister)(HMODULE) = nullptr;
static void (*pScriptWait)(DWORD) = nullptr;
static int (*pNativeExists)(uint64_t) = nullptr;
static void (*pDrawRect)(float, float, float, float, uint32_t) = nullptr;
static void (*pDrawText)(const char*, float, float, float, uint32_t, int) = nullptr;
static float (*pGetTextWidth)(const char*, float) = nullptr;
static void (*pShowNotification)(const char*) = nullptr;
static BOOL (*pSpawnVehicle)(uint64_t, Vector3, float, Vehicle*) = nullptr;
static BOOL (*pGiveWeapon)(Ped, uint32_t) = nullptr;
static BOOL (*pAddStoryCash)() = nullptr;
static void (*pLogLine)(const char*) = nullptr;
static void (*pUnloadHandlerRegister)(HMODULE, void (*)()) = nullptr;
static void (*pBlockGameKey)(int) = nullptr;
static void (*pBlockGameInput)(uint32_t) = nullptr;
static void* (*pGetGameBase)() = nullptr;
static uint32_t (*pGetGameVersion)() = nullptr;
static uint32_t (*pGetHookVersion)() = nullptr;

using KbHandlerFn = void (*)(DWORD key, WORD repeats, BYTE scanCode, BOOL isExtended, BOOL isWithAlt,
                             BOOL wasDownBefore, BOOL isUpNow);
using KbRegisterFn = void (*)(KbHandlerFn);
static KbRegisterFn pKeyboardHandlerRegister = nullptr;
static KbRegisterFn pKeyboardHandlerUnregister = nullptr;

template <typename T>
static bool loadExport(const char* name, T& out) {
    out = reinterpret_cast<T>(GetProcAddress(g_vh, name));
    if (!out) {
        if (!g_missingExports.empty()) g_missingExports += ", ";
        g_missingExports += name;
        return false;
    }
    return true;
}

static void loadViceHook() {
    g_vh = GetModuleHandleW(L"ViceHook.dll");
    if (!g_vh) return;

    loadExport("scriptRegister", pScriptRegister);
    loadExport("scriptUnregister", pScriptUnregister);
    loadExport("scriptWait", pScriptWait);
    loadExport("nativeInit", vh::pNativeInit);
    loadExport("nativePush64", vh::pNativePush64);
    loadExport("nativeCall", vh::pNativeCall);
    loadExport("nativeExists", pNativeExists);
    loadExport("drawRect", pDrawRect);
    loadExport("drawText", pDrawText);
    loadExport("getTextWidth", pGetTextWidth);
    loadExport("showNotification", pShowNotification);
    loadExport("spawnVehicle", pSpawnVehicle);
    loadExport("giveWeapon", pGiveWeapon);
    loadExport("addStoryCash", pAddStoryCash);
    loadExport("logLine", pLogLine);
    loadExport("unloadHandlerRegister", pUnloadHandlerRegister);
    loadExport("blockGameKey", pBlockGameKey);
    loadExport("blockGameInput", pBlockGameInput);
    loadExport("keyboardHandlerRegister", pKeyboardHandlerRegister);
    loadExport("keyboardHandlerUnregister", pKeyboardHandlerUnregister);
    loadExport("getGameBase", pGetGameBase);
    loadExport("getGameVersion", pGetGameVersion);
    loadExport("getHookVersion", pGetHookVersion);

    g_vhReady = pScriptRegister && pScriptUnregister && pScriptWait && vh::pNativeInit && vh::pNativePush64 &&
                vh::pNativeCall && pDrawRect && pDrawText && pShowNotification && pLogLine;
}

static void WAIT(DWORD ms) {
    if (pScriptWait) pScriptWait(ms);
}

// ---------------------------------------------------------------------------
// Small helpers
// ---------------------------------------------------------------------------
static void logf(const char* fmt, ...) {
    if (!pLogLine) return;
    char buf[1200];
    int n = snprintf(buf, sizeof(buf), "ViceCheats: ");
    if (n < 0) return;
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf + n, sizeof(buf) - (size_t)n, fmt, ap);
    va_end(ap);
    pLogLine(buf);
}

static int g_language = 0;  // 0 = English, 1 = Russian

static inline const char* L(const char* en, const char* ru) { return g_language == 1 ? ru : en; }
static inline const char* stateOn() { return L("ON", "ВКЛ"); }
static inline const char* stateOff() { return L("OFF", "ВЫКЛ"); }

static void notifyRaw(const char* text) {
    if (pShowNotification && text) pShowNotification(text);
}

static void notifyMsg(const char* en, const char* ru) {
    notifyRaw(g_language == 1 ? ru : en);
}

// Like notifyf, with a translated format string; keep the same % specifiers in both.
static void notifyf2(const char* enFmt, const char* ruFmt, ...) {
    if (!pShowNotification) return;
    char buf[512];
    va_list ap;
    va_start(ap, ruFmt);
    vsnprintf(buf, sizeof(buf), g_language == 1 ? ruFmt : enFmt, ap);
    va_end(ap);
    pShowNotification(buf);
}

static uint32_t joaat(const char* s) {
    uint32_t h = 0;
    if (!s) return 0;
    for (; *s; ++s) {
        h += (uint8_t)tolower((unsigned char)*s);
        h += h << 10;
        h ^= h >> 6;
    }
    h += h << 3;
    h ^= h >> 11;
    h += h << 15;
    return h;
}

static inline Vector3 vec3(float x, float y, float z) {
    Vector3 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v._w = 0.0f;
    return v;
}

static inline float clampf(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }
static inline int clampi(int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); }
static inline ULONGLONG nowMs() { return GetTickCount64(); }

static inline uint32_t withA(uint32_t rgb, int alpha) {
    return (rgb & 0xFFFFFF00u) | static_cast<uint32_t>(alpha & 0xFF);
}
// Linear blend of two 0xRRGGBBAA colours; the alpha is taken from `b`.
static inline uint32_t blendRgb(uint32_t a, uint32_t b, float t) {
    t = clampf(t, 0.0f, 1.0f);
    const uint32_t ar = (a >> 24) & 0xFF, ag = (a >> 16) & 0xFF, ab = (a >> 8) & 0xFF;
    const uint32_t br = (b >> 24) & 0xFF, bg = (b >> 16) & 0xFF, bb = (b >> 8) & 0xFF;
    const uint32_t r = (uint32_t)(ar + (br - ar) * t + 0.5f);
    const uint32_t g = (uint32_t)(ag + (bg - ag) * t + 0.5f);
    const uint32_t l = (uint32_t)(ab + (bb - ab) * t + 0.5f);
    return (r << 24) | (g << 16) | (l << 8) | (b & 0xFFu);
}

static bool sameEntity(const Entity& a, const Entity& b) { return a.a == b.a && a.b == b.b; }

static bool existsEntity(const Entity& e) {
    return e.valid() && ENTITY::DOES_ENTITY_EXIST(e) != FALSE;
}

static Ped me() { return PLAYER::PLAYER_PED_ID(); }
static Vehicle myVehicle() {
    Ped p = me();
    if (!p.valid()) return Vehicle{};
    return PED::GET_VEHICLE_PED_IS_USING(p, FALSE);
}
static Entity mover() {
    Vehicle v = myVehicle();
    return v.valid() ? v : me();
}

static void teleportRaw(Entity e, Vector3 p) {
    ENTITY::SET_ENTITY_COORDS(e, p, FALSE, FALSE, FALSE, FALSE, -1.0f);
}

static void teleportEntity(Entity e, Vector3 p) {
    teleportRaw(e, p);
    const Vector3 at = ENTITY::GET_ENTITY_COORDS(e, FALSE);
    const float dx = at.x - p.x, dy = at.y - p.y;
    if (dx * dx + dy * dy < 25.0f) return;
    ENTITY::FREEZE_ENTITY_POSITION(e, FALSE);
    teleportRaw(e, p);
    const Vector3 again = ENTITY::GET_ENTITY_COORDS(e, FALSE);
    logf("teleport retry: wanted %.1f %.1f %.1f, now %.1f %.1f %.1f", p.x, p.y, p.z, again.x, again.y, again.z);
}

// ---------------------------------------------------------------------------
// Keyboard: ViceHook's keyboard handler gives us raw transitions, unaffected by
// blockGameKey (which zeroes GetAsyncKeyState for the game and for plugins).
// ---------------------------------------------------------------------------
static std::atomic<uint8_t> g_kbHeld[256];
static std::atomic<uint32_t> g_kbHits[256];
static bool g_kbHandlerActive = false;
static bool g_kbRegistered = false;

static void kbHandler(DWORD key, WORD, BYTE, BOOL, BOOL, BOOL, BOOL isUpNow) {
    if (key == 0 || key >= 256) return;
    if (isUpNow) {
        g_kbHeld[key].store(0, std::memory_order_relaxed);
    } else {
        g_kbHeld[key].store(1, std::memory_order_relaxed);
        g_kbHits[key].fetch_add(1, std::memory_order_relaxed);
    }
}

static void kbAttach() {
    if (!pKeyboardHandlerRegister || g_kbRegistered) return;
    pKeyboardHandlerRegister(kbHandler);
    g_kbRegistered = true;
    g_kbHandlerActive = true;
    logf("keyboard handler registered");
}

static void kbDetach() {
    if (g_kbRegistered && pKeyboardHandlerUnregister) pKeyboardHandlerUnregister(kbHandler);
    g_kbRegistered = false;
    g_kbHandlerActive = false;
    for (int i = 0; i < 256; ++i) {
        g_kbHeld[i].store(0, std::memory_order_relaxed);
        g_kbHits[i].store(0, std::memory_order_relaxed);
    }
}

static bool keyHeld(int vk) {
    if (vk <= 0 || vk >= 256) return false;
    if (g_kbHandlerActive) return g_kbHeld[vk].load(std::memory_order_relaxed) != 0;
    return (GetAsyncKeyState(vk) & 0x8000) != 0;
}

// ---------------------------------------------------------------------------
// Trainer UI configuration (saved next to the plugin as ViceCheats.ini)
// ---------------------------------------------------------------------------
static const int kThemeCount = 9;

struct UiConfig {
    int language = 0;          // 0 English, 1 Russian
    int theme = 0;             // index into the themes
    int uiScale = 1;           // 0 small, 1 normal, 2 large
    int opacity = 1;           // 0 85%, 1 92%, 2 100%
    bool dimBackground = false;
    bool showClock = true;
    bool showBadges = true;
    bool showHud = false;
    bool autoSave = true;
    bool animations = true;    // smooth highlight/page/open animations
};
static UiConfig C;
static bool g_configLoaded = false;
static std::wstring g_configPath;

// Saved teleport slots (3) and key bindings, persisted in ViceCheats.ini.
struct SavedLoc {
    Vector3 p{};
    bool valid = false;
};
static SavedLoc g_locSlots[3];
static std::vector<std::pair<std::string, int>> g_bindStore;

// Defined in core5 (keybind engine); used by the config reader/writer below.
static void ensureBindsInitialized();
static void prepareBindsForSave();

static const std::wstring& configPath() {
    if (g_configPath.empty()) {
        wchar_t buf[MAX_PATH] = {};
        DWORD n = g_self ? GetModuleFileNameW(g_self, buf, MAX_PATH) : 0;
        std::wstring p(buf, n);
        const size_t slash = p.find_last_of(L"\\/");
        if (slash != std::wstring::npos) p.resize(slash + 1);
        else p.clear();
        p += L"ViceCheats.ini";
        g_configPath = p;
    }
    return g_configPath;
}

static void resetUiConfig() {
    C = UiConfig{};
    g_language = C.language;
}

static bool saveConfig() {
    prepareBindsForSave();
    std::string out;
    out.reserve(2048);
    char line[256];
    std::snprintf(line, sizeof(line),
                  "# ViceCheats %s settings (vunya100)\r\n"
                  "language=%d\r\ntheme=%d\r\nui_scale=%d\r\nopacity=%d\r\n"
                  "dim_background=%d\r\nshow_clock=%d\r\nshow_badges=%d\r\nshow_hud=%d\r\nautosave=%d\r\n"
                  "animations=%d\r\n",
                  kMenuVersion, C.language, C.theme, C.uiScale, C.opacity, C.dimBackground ? 1 : 0,
                  C.showClock ? 1 : 0, C.showBadges ? 1 : 0, C.showHud ? 1 : 0, C.autoSave ? 1 : 0,
                  C.animations ? 1 : 0);
    out += line;
    for (const auto& b : g_bindStore) {
        if (b.second <= 0) continue;
        std::snprintf(line, sizeof(line), "bind_%s=%d\r\n", b.first.c_str(), b.second);
        out += line;
    }
    for (int i = 0; i < 3; ++i) {
        if (!g_locSlots[i].valid) continue;
        std::snprintf(line, sizeof(line), "loc%d=%.3f,%.3f,%.3f\r\n", i + 1, g_locSlots[i].p.x,
                      g_locSlots[i].p.y, g_locSlots[i].p.z);
        out += line;
    }
    if (out.empty() || out.size() > 16384) return false;
    HANDLE f = CreateFileW(configPath().c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) {
        logf("could not write ViceCheats.ini (error %lu)", GetLastError());
        return false;
    }
    DWORD wrote = 0;
    const BOOL ok = WriteFile(f, out.data(), static_cast<DWORD>(out.size()), &wrote, nullptr);
    CloseHandle(f);
    if (!ok || wrote != static_cast<DWORD>(out.size())) {
        logf("could not write ViceCheats.ini completely");
        return false;
    }
    return true;
}

static void ensureConfigLoaded() {
    if (g_configLoaded) return;
    g_configLoaded = true;
    resetUiConfig();
    HANDLE f = CreateFileW(configPath().c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f != INVALID_HANDLE_VALUE) {
        char* buf = static_cast<char*>(std::malloc(32768));
        DWORD got = 0;
        const BOOL ok = buf && ReadFile(f, buf, 32767, &got, nullptr);
        CloseHandle(f);
        if (ok && got > 0) {
            buf[got] = 0;
            char* p = buf;
            if (static_cast<unsigned char>(p[0]) == 0xEF && static_cast<unsigned char>(p[1]) == 0xBB &&
                static_cast<unsigned char>(p[2]) == 0xBF)
                p += 3;
            while (*p) {
                char* ln = p;
                while (*p && *p != '\n' && *p != '\r') ++p;
                if (*p) {
                    *p++ = 0;
                    while (*p == '\n' || *p == '\r') ++p;
                }
                while (*ln == ' ' || *ln == '\t') ++ln;
                char* end = ln + std::strlen(ln);
                while (end > ln && (end[-1] == ' ' || end[-1] == '\t')) *--end = 0;
                if (!*ln || *ln == '#' || *ln == ';') continue;
                char* eq = std::strchr(ln, '=');
                if (!eq) continue;
                *eq = 0;
                char* key = ln;
                char* val = eq + 1;
                while (*val == ' ' || *val == '\t') ++val;
                char* ke = key + std::strlen(key);
                while (ke > key && (ke[-1] == ' ' || ke[-1] == '\t')) *--ke = 0;
                const int v = std::atoi(val);
                if (_stricmp(key, "language") == 0) C.language = clampi(v, 0, 1);
                else if (_stricmp(key, "theme") == 0) C.theme = clampi(v, 0, kThemeCount - 1);
                else if (_stricmp(key, "ui_scale") == 0) C.uiScale = clampi(v, 0, 2);
                else if (_stricmp(key, "opacity") == 0) C.opacity = clampi(v, 0, 2);
                else if (_stricmp(key, "dim_background") == 0) C.dimBackground = v != 0;
                else if (_stricmp(key, "show_clock") == 0) C.showClock = v != 0;
                else if (_stricmp(key, "show_badges") == 0) C.showBadges = v != 0;
                else if (_stricmp(key, "show_hud") == 0) C.showHud = v != 0;
                else if (_stricmp(key, "autosave") == 0) C.autoSave = v != 0;
                else if (_stricmp(key, "animations") == 0) C.animations = v != 0;
                else if (_strnicmp(key, "bind_", 5) == 0 && key[5]) {
                    g_bindStore.emplace_back(std::string(key + 5), clampi(v, 0, 255));
                } else if (_strnicmp(key, "loc", 3) == 0 && key[3] >= '1' && key[3] <= '3' && key[4] == 0) {
                    float x = 0, y = 0, z = 0;
                    if (std::sscanf(val, "%f,%f,%f", &x, &y, &z) == 3 && std::isfinite(x) && std::isfinite(y) &&
                        std::isfinite(z)) {
                        const int i = key[3] - '1';
                        g_locSlots[i].p = vec3(x, y, z);
                        g_locSlots[i].valid = true;
                    }
                }
            }
        }
        if (buf) std::free(buf);
    }
    ensureBindsInitialized();
    g_language = C.language;
    logf("settings loaded (language=%d theme=%d scale=%d hud=%d binds=%d)", C.language, C.theme, C.uiScale,
         C.showHud ? 1 : 0, static_cast<int>(g_bindStore.size()));
}

// ---------------------------------------------------------------------------
// Feature state
// ---------------------------------------------------------------------------
struct Settings {
    // Player
    bool god = false;
    bool semiGod = false;
    bool fullFocus = false;
    bool infiniteStamina = false;
    bool noCops = false;
    bool dumberCops = false;
    bool goodDeeds = false;
    bool invisible = false;
    bool noRagdoll = false;
    bool nightVision = false;
    bool thermalVision = false;
    bool superJump = false;
    bool drunkMode = false;
    bool freezePosition = false;
    float runSpeed = 1.0f;       // 1.00 .. 3.00
    int wanted = 0;              // 0 .. 5
    int regenIdx = 0;            // 0 normal, 1 off, 2 x2, 3 x5, 4 x10
    int maxHealthIdx = 0;        // 0 default, 1 250, 2 500, 3 1000

    // Movement / flight
    bool noclip = false;
    float flySpeed = 30.0f;      // 5 .. 150

    // Vehicle
    bool vehicleGod = false;
    bool autoRepair = false;
    bool flyVehicle = false;
    bool seatbelt = false;
    bool vehicleInvisible = false;
    bool autoDrive = false;
    int vehiclePower = 0;        // index into kVehPower
    int sirenStage = 0;          // 0 off, 1 lights, 2 lights + sound

    // Weapons / aim
    bool infiniteAmmo = false;
    bool infiniteReserve = false;
    bool noRecoil = false;
    bool noSpread = false;
    bool oneShot = false;
    bool explosiveAmmo = false;
    bool perfectAccuracy = false;

    // World / NPC
    bool dumbPeople = false;
    bool npcReactionsOff = false;
    bool pedsFlee = false;
    bool noPeds = false;
    bool noTraffic = false;
    bool keepWeather = false;
    bool freezeTime = false;
    int gravity = 0;             // 0 normal, 1 low, 2 very low, 3 none
    int timeScaleIdx = 2;        // index into kTimeScales
    int weatherIdx = 0;          // quick weather list
    int rainIdx = 0;
    int windIdx = 0;
    int windDirIdx = 0;
    int wavesIdx = 0;
    int hour = 12;
    int minute = 0;

    // Money
    bool cashMultiplier = false;
};

static Settings S;
static std::string g_currentWeather = "sunny";
static int g_savedMaxWanted = 5;
static bool g_savedMaxWantedValid = false;

static const float kVehPower[] = {1.0f, 2.0f, 5.0f, 10.0f};
static const char* const kVehPowerNames[] = {"Normal", "x2", "x5", "x10"};
static const char* const kVehPowerNamesRu[] = {"Обычная", "x2", "x5", "x10"};
static const int kVehPowerCount = 4;
static const float kTimeScales[] = {0.5f, 0.75f, 1.0f, 1.5f, 2.0f};
static const char* const kTimeScaleNames[] = {"0.5x", "0.75x", "1x", "1.5x", "2x"};
static const int kTimeScaleCount = 5;

// Teleport
struct TeleportState {
    int phase = 0;               // 0 idle, 1 holding high, 2 settling
    Vector3 dest{};
    Vector3 hold{};
    ULONGLONG until = 0;
    ULONGLONG loadedAt = 0;
    std::vector<Vector3> undo;
};
static TeleportState g_tp;

// Running feature state
static Entity g_noclipEntity{};
static Entity g_flyingVehicle{};
static Entity g_hiddenVehicle{};
static Entity g_frozenEntity{};
static bool g_jumpBoosted = false;
static int g_semiLastHealth = -1;
static bool g_deedBaselineValid = false;
static float g_deedBaseline = 0.0f;
static int g_savedAccuracy = -1;
static int g_savedMaxHealth = -1;
static Entity g_lastSpawned{};
static ULONGLONG g_lastSlow = 0;
static ULONGLONG g_timeInitDone = 0;
static ULONGLONG g_lastTimeRead = 0;
static float g_regenCarry = 0.0f;
static ULONGLONG g_lastRegenTick = 0;
static int g_slotSel = 0;        // selected saved-location slot (0..2)
static std::vector<SpawnModel> g_recentSpawns;

// Money monitor
static int g_cash = -1;
static int g_lastCash = -1;
static bool g_haveCashBaseline = false;
static ULONGLONG g_cashIgnoreUntil = 0;
static ULONGLONG g_lastCashPoll = 0;

// HUD (updated on demand when the Coords & Speed HUD setting is on)
static std::string g_hudTime, g_hudPos, g_hudSpeed, g_hudHeading;
static ULONGLONG g_lastHudUpdate = 0;
static bool g_hudValid = false;

// Loaded once
static bool g_firstPlayerSeen = false;
static bool g_buildWarned = false;
// ---------------------------------------------------------------------------
// Weapon stats engine (same tags as ViceHook's weaponStatSet, build 1.0.2.1)
// ---------------------------------------------------------------------------
struct Pattern {
    std::vector<uint8_t> bytes;
    std::vector<uint8_t> wild;
    size_t size = 0;
};

static bool parsePattern(const char* text, Pattern& out) {
    out.bytes.clear();
    out.wild.clear();
    const char* p = text;
    while (*p) {
        while (*p == ' ') ++p;
        if (!*p) break;
        if (p[0] == '?') {
            out.bytes.push_back(0);
            out.wild.push_back(1);
            ++p;
            while (*p && *p != ' ') ++p;
            continue;
        }
        auto hex = [](char c) -> int {
            if (c >= '0' && c <= '9') return c - '0';
            if (c >= 'a' && c <= 'f') return c - 'a' + 10;
            if (c >= 'A' && c <= 'F') return c - 'A' + 10;
            return -1;
        };
        int hi = hex(p[0]);
        int lo = p[1] ? hex(p[1]) : -1;
        if (hi < 0 || lo < 0) return false;
        out.bytes.push_back((uint8_t)((hi << 4) | lo));
        out.wild.push_back(0);
        p += 2;
    }
    out.size = out.bytes.size();
    return out.size >= 8;
}

static const uint8_t* scanPattern(const Pattern& pat) {
    if (!pGetGameBase || pat.size < 8) return nullptr;
    uint8_t* base = reinterpret_cast<uint8_t*>(pGetGameBase());
    if (!base) return nullptr;
    auto* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(base);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE || dos->e_lfanew <= 0 || dos->e_lfanew > 0x100000) return nullptr;
    auto* nt = reinterpret_cast<IMAGE_NT_HEADERS64*>(base + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE) return nullptr;
    IMAGE_SECTION_HEADER* sec = IMAGE_FIRST_SECTION(nt);
    const size_t n = pat.size;
    for (int i = 0; i < nt->FileHeader.NumberOfSections; ++i) {
        if (!(sec[i].Characteristics & IMAGE_SCN_MEM_EXECUTE)) continue;
        uint8_t* start = base + sec[i].VirtualAddress;
        size_t len = sec[i].Misc.VirtualSize ? sec[i].Misc.VirtualSize : sec[i].SizeOfRawData;
        size_t off = 0;
        while (off < len) {
            MEMORY_BASIC_INFORMATION mbi{};
            if (!VirtualQuery(start + off, &mbi, sizeof(mbi))) break;
            const uintptr_t regionStart = reinterpret_cast<uintptr_t>(mbi.BaseAddress);
            const uintptr_t regionEnd = regionStart + mbi.RegionSize;
            const uintptr_t imageStart = reinterpret_cast<uintptr_t>(start);
            const uintptr_t imageEnd = imageStart + len;
            size_t next = off + mbi.RegionSize;
            if (regionEnd <= imageStart + off) break;
            if (mbi.State == MEM_COMMIT && !(mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD)) &&
                (mbi.Protect & (PAGE_READONLY | PAGE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY))) {
                uintptr_t cs = std::max(regionStart, imageStart + off);
                uintptr_t ce = std::min(regionEnd, imageEnd);
                if (ce > cs && ce - cs >= n) {
                    const uint8_t* ptr = reinterpret_cast<const uint8_t*>(cs);
                    size_t m = static_cast<size_t>(ce - cs);
                    size_t j = 0;
                    while (j + n <= m) {
                        const uint8_t* hit = static_cast<const uint8_t*>(memchr(ptr + j, pat.bytes[0], m - j - n + 1));
                        if (!hit) break;
                        size_t k = 1;
                        for (; k < n; ++k)
                            if (!pat.wild[k] && hit[k] != pat.bytes[k]) break;
                        if (k == n) return hit;
                        j = static_cast<size_t>(hit - ptr) + 1;
                    }
                }
                if (ce >= imageEnd) break;
                if (ce > off) next = static_cast<size_t>(ce - imageStart);
            }
            if (next <= off) break;
            off = next;
        }
    }
    return nullptr;
}

struct WStatDef {
    const char* name;
    const char* pattern;
    int offsetAt;
    int hopAt[3];
};
// Matches the 1.0.2.1 getters: weapon +0x28 -> item def, +0x28 -> stats holder, +0x68 -> stats block.
static const WStatDef kWStatDefs[4] = {
    {"accuracy_spread", "48 8B 46 28 48 8D 7C 24 48 BA 9F A4 80 C5 48 89 F9 48 8B 40 28 48 8B 40 68 C5 FA 10 70 24", 29, {3, 20, 24}},
    {"recoil_accuracy_max", "48 8B 41 28 48 8D 7C 24 48 48 89 CE BA A7 41 85 64 48 89 F9 48 8B 40 28 48 8B 40 68 C5 FA 10 70 50", 32, {3, 23, 27}},
    {"recoil_error_time", "48 8B 41 28 48 8D 7C 24 48 48 89 CE BA 24 91 78 FE 48 89 F9 48 8B 40 28 48 8B 40 68 C5 FA 10 70 54", 32, {3, 23, 27}},
    {"recoil_recovery_rate", "48 8B 41 28 48 8D 7C 24 48 48 89 CE BA 87 56 E0 F2 48 89 F9 48 8B 40 28 48 8B 40 68 C5 FA 10 70 58", 32, {3, 23, 27}},
};
static const int kWStatCount = 4;
static bool g_wstatDecoded = false;
static bool g_wstatOk = false;
static uint8_t* (*g_itemDefByHash)(uint32_t) = nullptr;
static uint32_t g_wstatOffset[kWStatCount] = {};

struct WStatOrig {
    uint32_t weapon;
    int stat;
    float value;
};
static std::vector<WStatOrig> g_wstatOrig;

static bool safeRead(uintptr_t addr, void* out, size_t n) {
    if (addr < 0x10000 || !out || !n) return false;
    SIZE_T got = 0;
    return ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<LPCVOID>(addr), out, n, &got) && got == n;
}
static bool safeWrite(uintptr_t addr, const void* in, size_t n) {
    if (addr < 0x10000 || !in || !n) return false;
    SIZE_T wrote = 0;
    return WriteProcessMemory(GetCurrentProcess(), reinterpret_cast<LPVOID>(addr), in, n, &wrote) && wrote == n;
}
static bool readableRange(uintptr_t addr, size_t n) {
    if (addr < 0x10000) return false;
    MEMORY_BASIC_INFORMATION mbi{};
    if (!VirtualQuery(reinterpret_cast<LPCVOID>(addr), &mbi, sizeof(mbi))) return false;
    if (mbi.State != MEM_COMMIT || (mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD))) return false;
    uintptr_t start = reinterpret_cast<uintptr_t>(mbi.BaseAddress);
    uintptr_t end = start + mbi.RegionSize;
    return addr >= start && addr + n <= end;
}

static bool initWeaponStats() {
    if (g_wstatDecoded) return g_wstatOk;
    g_wstatDecoded = true;
    g_wstatOk = false;
    if (!pGetGameBase) {
        logf("weapon stats: getGameBase export missing");
        return false;
    }
    Pattern defPat;
    if (!parsePattern("41 57 41 56 41 54 56 57 53 48 83 EC 28 85 C9 0F 84 ? ? ? ? 48 8B 15 ? ? ? ? 48 85 D2", defPat)) {
        logf("weapon stats: bad item pattern");
        return false;
    }
    const uint8_t* defMatch = scanPattern(defPat);
    if (!defMatch) {
        logf("weapon stats: item_def_by_hash pattern not found (unsupported build?)");
        return false;
    }
    g_itemDefByHash = reinterpret_cast<uint8_t* (*)(uint32_t)>(const_cast<uint8_t*>(defMatch));
    for (int i = 0; i < kWStatCount; ++i) {
        Pattern p;
        if (!parsePattern(kWStatDefs[i].pattern, p)) {
            logf("weapon stats: bad pattern for %s", kWStatDefs[i].name);
            return false;
        }
        const uint8_t* m = scanPattern(p);
        if (!m) {
            logf("weapon stats: %s pattern not found", kWStatDefs[i].name);
            return false;
        }
        const int* hops = kWStatDefs[i].hopAt;
        if (m[hops[0]] != 0x28 || m[hops[1]] != 0x28 || m[hops[2]] != 0x68) {
            logf("weapon stats: %s getter has an unexpected layout", kWStatDefs[i].name);
            return false;
        }
        const uint32_t off = m[kWStatDefs[i].offsetAt];
        if (off < 0x10 || off > 0x100) {
            logf("weapon stats: %s getter offset 0x%X looks wrong", kWStatDefs[i].name, off);
            return false;
        }
        g_wstatOffset[i] = off;
    }
    g_wstatOk = true;
    logf("weapon stats engine ready (item def at %p)", reinterpret_cast<void*>(g_itemDefByHash));
    return true;
}

static uint8_t* statsOfWeapon(uint32_t weapon) {
    if (!g_wstatOk || !g_itemDefByHash || !weapon) return nullptr;
    uint8_t* def = g_itemDefByHash(weapon);
    if (reinterpret_cast<uintptr_t>(def) < 0x10000) return nullptr;
    if (!readableRange(reinterpret_cast<uintptr_t>(def) + 0x28, 8)) return nullptr;
    uint64_t hop = 0;
    if (!safeRead(reinterpret_cast<uintptr_t>(def) + 0x28, &hop, 8)) return nullptr;
    if (hop < 0x10000 || !readableRange(static_cast<uintptr_t>(hop) + 0x68, 8)) return nullptr;
    uint64_t stats = 0;
    if (!safeRead(static_cast<uintptr_t>(hop) + 0x68, &stats, 8)) return nullptr;
    if (stats < 0x10000 || !readableRange(static_cast<uintptr_t>(stats), 0x60)) return nullptr;
    return reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(stats));
}

static void restoreWeaponStats(uint32_t statMask) {
    if (g_wstatOrig.empty()) return;
    std::vector<WStatOrig> keep;
    keep.reserve(g_wstatOrig.size());
    for (const WStatOrig& o : g_wstatOrig) {
        if (!(statMask & (1u << o.stat))) {
            keep.push_back(o);
            continue;
        }
        uint8_t* stats = statsOfWeapon(o.weapon);
        if (!stats || !safeWrite(reinterpret_cast<uintptr_t>(stats) + g_wstatOffset[o.stat], &o.value, sizeof(float)))
            keep.push_back(o);
    }
    g_wstatOrig.swap(keep);
}

static bool setWeaponStat(uint32_t weapon, int stat, float value, bool* changed) {
    uint8_t* stats = statsOfWeapon(weapon);
    if (!stats) return false;
    const uintptr_t addr = reinterpret_cast<uintptr_t>(stats) + g_wstatOffset[stat];
    bool known = false;
    for (const WStatOrig& o : g_wstatOrig)
        if (o.weapon == weapon && o.stat == stat) { known = true; break; }
    if (!known) {
        float cur = 0.0f;
        if (!safeRead(addr, &cur, sizeof(float)) || !std::isfinite(cur)) return false;
        g_wstatOrig.push_back({weapon, stat, cur});
    }
    if (!safeWrite(addr, &value, sizeof(float))) return false;
    float back = 0.0f;
    if (!safeRead(addr, &back, sizeof(float)) || back != value) return false;
    if (changed) *changed = true;
    return true;
}

// Restores everything and applies the current No Recoil / No Spread toggles to all known weapons.
static bool applyWeaponStats(bool announce) {
    restoreWeaponStats(0xFu);
    if (!S.noRecoil && !S.noSpread) return true;
    if (!initWeaponStats()) {
        if (announce) notifyMsg("Weapon stats unavailable on this build (see ViceHook.log)",
                                "Параметры оружия недоступны в этой сборке (см. ViceHook.log)");
        return false;
    }
    std::vector<uint32_t> done;
    bool any = false;
    int weaponsHit = 0;
    for (int gi = 0; gi < static_cast<int>(sizeof(kWeapons) / sizeof(kWeapons[0])); ++gi) {
        const WeaponGroup& g = kWeapons[gi];
        for (int wi = 0; wi < g.count; ++wi) {
            const uint32_t key = g.weapons[wi].key;
            if (std::find(done.begin(), done.end(), key) != done.end()) continue;
            done.push_back(key);
            bool hit = false;
            if (S.noSpread) setWeaponStat(key, 0, 0.0f, &hit);
            if (S.noRecoil) {
                setWeaponStat(key, 1, 0.0f, &hit);
                setWeaponStat(key, 2, 0.0f, &hit);
                setWeaponStat(key, 3, 100.0f, &hit);
            }
            if (hit) { any = true; ++weaponsHit; }
        }
    }
    if (!any) {
        restoreWeaponStats(0xFu);
        logf("weapon stats: no weapon stats block could be written");
        if (announce) notifyMsg("Weapon stats could not be applied (see ViceHook.log)",
                                "Не удалось применить параметры оружия (см. ViceHook.log)");
        return false;
    }
    logf("weapon stats applied: recoil=%d spread=%d, %d weapon types, %u originals saved", S.noRecoil ? 1 : 0,
         S.noSpread ? 1 : 0, weaponsHit, static_cast<unsigned>(g_wstatOrig.size()));
    if (announce)
        notifyf2("Weapon stats updated (No Recoil %s, No Spread %s)",
                 "Параметры оружия обновлены (отдача %s, разброс %s)",
                 S.noRecoil ? stateOn() : stateOff(), S.noSpread ? stateOn() : stateOff());
    return true;
}

// ---------------------------------------------------------------------------
// Feature actions used by the menu
// ---------------------------------------------------------------------------
static void applyGod(bool on) {
    Ped p = me();
    if (!p.valid()) return;
    ENTITY::SET_ENTITY_INVINCIBLE(p, on ? TRUE : FALSE);
    ENTITY::SET_ENTITY_CAN_BE_DAMAGED(p, on ? FALSE : TRUE);
}

static void applyNoRagdoll(bool on) {
    Ped p = me();
    if (p.valid()) PED::SET_PED_CAN_RAGDOLL(p, on ? FALSE : TRUE);
}

static void applyInvisible(bool on) {
    Ped p = me();
    if (p.valid()) ENTITY::SET_ENTITY_VISIBLE(p, on ? FALSE : TRUE);
}

static void applyFocus(bool on) {
    if (!on) return;
    Ped p = me();
    if (p.valid()) PLAYER::VI_CHARGE_SPECIAL_ABILITY(p, 0, 100.0f, TRUE, FALSE);
}

static void applyInfiniteStamina(bool on) {
    if (!on) return;
    Ped p = me();
    if (existsEntity(p)) PED::_RESTORE_PED_STAMINA(p, 100.0f);
}

static void applyNoCops(bool on) {
    Ped p = me();
    if (!p.valid()) return;
    if (on) {
        if (!g_savedMaxWantedValid) {
            g_savedMaxWanted = PLAYER::GET_MAX_WANTED_LEVEL();
            if (g_savedMaxWanted < 1 || g_savedMaxWanted > 5) g_savedMaxWanted = 5;
            g_savedMaxWantedValid = true;
        }
        PLAYER::SET_MAX_WANTED_LEVEL(0);
        PLAYER::_SET_DISABLE_PLAYER_WANTED_LEVEL(p, TRUE);
        PLAYER::CLEAR_PLAYER_WANTED_LEVEL(p);
        PED::SET_CREATE_RANDOM_COPS(FALSE);
    } else {
        PLAYER::_SET_DISABLE_PLAYER_WANTED_LEVEL(p, FALSE);
        PLAYER::SET_MAX_WANTED_LEVEL(g_savedMaxWantedValid ? g_savedMaxWanted : 5);
        PED::SET_CREATE_RANDOM_COPS(TRUE);
        g_savedMaxWantedValid = false;
    }
}

static void applyDumberCops(bool on) {
    Ped p = me();
    if (p.valid()) PLAYER::SET_POLICE_IGNORE_PLAYER(p, on ? TRUE : FALSE);
}

static void applyNpcReactions(bool on) {
    Ped p = me();
    if (p.valid()) PLAYER::SET_EVERYONE_IGNORE_PLAYER(p, on ? TRUE : FALSE);
}

static void applyVehicleGod(bool on) {
    Vehicle v = myVehicle();
    if (!v.valid()) return;
    ENTITY::SET_ENTITY_INVINCIBLE(v, on ? TRUE : FALSE);
    VEHICLE::SET_VEHICLE_CAN_BE_VISIBLY_DAMAGED(v, on ? FALSE : TRUE);
    VEHICLE::SET_VEHICLE_TYRES_CAN_BURST(v, on ? FALSE : TRUE);
    VEHICLE::SET_DISABLE_VEHICLE_PETROL_TANK_DAMAGE(v, on ? TRUE : FALSE);
}

static void applySeatbelt(bool on) {
    Ped p = me();
    if (p.valid()) PED::SET_PED_CAN_BE_KNOCKED_OFF_VEHICLE(p, on ? 1 : 0);
}

static void applyInfiniteAmmo(bool on) {
    Ped p = me();
    if (p.valid()) WEAPON::SET_PED_INFINITE_AMMO_CLIP(p, on ? TRUE : FALSE);
}

static void applyPerfectAccuracy(bool on) {
    Ped p = me();
    if (!existsEntity(p)) return;
    if (on) {
        if (g_savedAccuracy < 0) {
            g_savedAccuracy = PED::GET_PED_ACCURACY(p);
            if (g_savedAccuracy < 0 || g_savedAccuracy > 100) g_savedAccuracy = 0;
        }
        PED::SET_PED_ACCURACY(p, 100);
    } else {
        PED::SET_PED_ACCURACY(p, g_savedAccuracy >= 0 ? g_savedAccuracy : 50);
        g_savedAccuracy = -1;
    }
}

static void applyGravity(int idx) {
    S.gravity = clampi(idx, 0, 3);
    MISC::SET_GRAVITY_LEVEL(S.gravity);
}

static void applyTimeScale(int idx) {
    S.timeScaleIdx = ((idx % kTimeScaleCount) + kTimeScaleCount) % kTimeScaleCount;
    MISC::SET_TIME_SCALE(kTimeScales[S.timeScaleIdx]);
}

static void applyVehiclePower(int idx) {
    S.vehiclePower = ((idx % kVehPowerCount) + kVehPowerCount) % kVehPowerCount;
    Vehicle v = myVehicle();
    if (existsEntity(v)) VEHICLE::SET_VEHICLE_CHEAT_POWER_INCREASE(v, kVehPower[S.vehiclePower]);
}

static const char* vehPowerName(int idx) {
    static const char* const ru[] = {"Обычная", "x2", "x5", "x10"};
    idx = clampi(idx, 0, kVehPowerCount - 1);
    return g_language == 1 ? ru[idx] : kVehPowerNames[idx];
}

static void applyNightVision(bool on, bool announce) {
    if (on) {
        GRAPHICS::SET_TRANSITION_TIMECYCLE_MODIFIER(static_cast<int>(joaat("EquipmentNightVision")), 0.0f);
    } else {
        GRAPHICS::CLEAR_TIMECYCLE_MODIFIER();
    }
    if (announce) notifyf2("Night Vision: %s", "Ночное зрение: %s", on ? stateOn() : stateOff());
}

static void applyThermal(bool on, bool announce) {
    GRAPHICS::_0xC9A1158E603136A2(on ? TRUE : FALSE);
    if (announce) notifyf2("Thermal Vision: %s", "Тепловизор: %s", on ? stateOn() : stateOff());
}

static void healPlayer() {
    Ped p = me();
    if (!existsEntity(p)) return;
    const int maxHp = ENTITY::GET_ENTITY_MAX_HEALTH(p, FALSE);
    if (maxHp > 0) ENTITY::SET_ENTITY_HEALTH(p, maxHp, Ped{}, FALSE, FALSE);
    notifyMsg("Player healed", "Игрок вылечен");
}

static void repairCurrentVehicle(bool quiet) {
    Vehicle v = myVehicle();
    if (!existsEntity(v)) {
        if (!quiet) notifyMsg("Get into a vehicle first", "Сначала сядьте в транспорт");
        return;
    }
    VEHICLE::SET_VEHICLE_FIXED(v);
    VEHICLE::SET_VEHICLE_ENGINE_HEALTH(v, 1000.0f);
    VEHICLE::SET_VEHICLE_BODY_HEALTH(v, 1000.0f);
    VEHICLE::SET_VEHICLE_PETROL_TANK_HEALTH(v, 1000.0f);
    VEHICLE::SET_VEHICLE_DIRT_LEVEL(v, 0.0f);
    if (!quiet) notifyMsg("Vehicle repaired", "Транспорт отремонтирован");
}

static void boostCurrentVehicle() {
    Vehicle v = myVehicle();
    if (!existsEntity(v)) {
        notifyMsg("Get into a vehicle first", "Сначала сядьте в транспорт");
        return;
    }
    const float speed = ENTITY::GET_ENTITY_SPEED(v);
    VEHICLE::SET_VEHICLE_FORWARD_SPEED(v, speed + 30.0f, FALSE);
    notifyMsg("Vehicle boosted (+30)", "Транспорт ускорен (+30)");
}

static void flipCurrentVehicle() {
    Vehicle v = myVehicle();
    if (!existsEntity(v)) {
        notifyMsg("Get into a vehicle first", "Сначала сядьте в транспорт");
        return;
    }
    const Vector3 r = ENTITY::GET_ENTITY_ROTATION(v, 2);
    ENTITY::SET_ENTITY_ROTATION(v, vec3(0.0f, 0.0f, r.z), 2, TRUE);
    notifyMsg("Vehicle flipped upright", "Транспорт перевёрнут на колёса");
}

static void deleteLastSpawnedVehicle() {
    if (!existsEntity(g_lastSpawned)) {
        notifyMsg("No spawned vehicle to delete", "Нет заспавненного транспорта для удаления");
        g_lastSpawned = Entity{};
        return;
    }
    if (sameEntity(g_lastSpawned, myVehicle())) {
        notifyMsg("Exit the spawned vehicle first", "Сначала выйдите из заспавненного транспорта");
        return;
    }
    Entity e = g_lastSpawned;
    ENTITY::SET_ENTITY_AS_MISSION_ENTITY(e, TRUE, TRUE);
    ENTITY::DELETE_ENTITY(reinterpret_cast<Any>(&e));
    g_lastSpawned = Entity{};
    notifyMsg("Last spawned vehicle deleted", "Последний заспавненный транспорт удалён");
}

static void setRunSpeedIndexDelta(int delta) {
    S.runSpeed = clampf(S.runSpeed + 0.25f * delta, 1.0f, 3.0f);
    S.runSpeed = std::round(S.runSpeed * 4.0f) / 4.0f;
    Ped p = me();
    if (p.valid()) PED::SET_PED_MOVE_RATE_OVERRIDE(p, S.runSpeed);
}

static void setFlySpeedDelta(int delta) {
    S.flySpeed = clampf(S.flySpeed + 5.0f * delta, 5.0f, 150.0f);
}

static void setWantedStars(int stars) {
    stars = clampi(stars, 0, 5);
    S.wanted = stars;
    Ped p = me();
    if (!p.valid()) return;
    PLAYER::CLEAR_PLAYER_WANTED_LEVEL(p);
    if (stars > 0) PLAYER::VI_RAISE_PLAYER_WANTED_LEVEL(p, stars);
    if (S.noCops && stars > 0)
        notifyf2("Wanted level set to %d, but No Cops keeps clearing it",
                 "Розыск установлен на %d, но «Без полиции» сразу его сбрасывает", stars);
    else if (stars == 0) notifyMsg("Wanted level cleared", "Розыск сброшен");
    else notifyf2("Wanted level set to %d", "Уровень розыска: %d", stars);
}

// --- Good deeds -------------------------------------------------------------
static bool readGoodDeeds(float* out) {
    const int raw = PLAYER::_0x8E7E5529D775CC9F(static_cast<int>(0x2FE5AF54));
    float f = 0.0f;
    std::memcpy(&f, &raw, sizeof(float));
    if (!std::isfinite(f) || f < -1000000.0f || f > 1000000.0f) return false;
    *out = f;
    return true;
}

static void applyGoodDeeds(bool on) {
    g_deedBaselineValid = false;
    g_deedBaseline = 0.0f;
    if (on) {
        float f = 0.0f;
        if (readGoodDeeds(&f)) {
            g_deedBaselineValid = true;
            g_deedBaseline = f;
            logf("good deeds baseline = %.4f", f);
        } else {
            logf("good deeds baseline could not be read yet");
        }
    }
}

// --- Weather / time ---------------------------------------------------------
static const char* const kQuickWeathers[] = {
    "sunny", "am_clear", "highpressure", "am_mixed", "fog", "am_fog",
    "am_heavyrain", "am_thunder_storm", "am_thunder_lightning_au", "am_tropical_storm", "hurricane"
};
static const char* const kQuickWeatherNames[] = {
    "Sunny", "Clear", "High pressure", "Mixed", "Fog", "Heavy fog",
    "Heavy rain", "Thunderstorm", "Lightning", "Tropical storm", "Hurricane"
};
static const char* const kQuickWeatherNamesRu[] = {
    "Солнечно", "Ясно", "Высокое давление", "Переменная облачность", "Туман", "Густой туман",
    "Сильный дождь", "Гроза", "Молнии", "Тропический шторм", "Ураган"
};
static const int kQuickWeatherCount = 11;

static const float kRain[] = {0.0f, 0.25f, 0.5f, 1.0f};
static const char* const kRainNames[] = {"Off", "Light (0.25)", "Medium (0.50)", "Heavy (1.00)"};
static const char* const kRainNamesRu[] = {"Выкл", "Слабый (0.25)", "Средний (0.50)", "Сильный (1.00)"};
static const int kRainCount = 4;

static const float kWind[] = {0.0f, 3.0f, 8.0f, 12.0f};
static const char* const kWindNames[] = {"Calm (0)", "Breeze (3 m/s)", "Strong (8 m/s)", "Storm (12 m/s)"};
static const char* const kWindNamesRu[] = {"Штиль (0)", "Лёгкий (3 м/с)", "Сильный (8 м/с)", "Шторм (12 м/с)"};
static const int kWindCount = 4;

static const float kWaves[] = {0.0f, 0.5f, 1.0f, 2.0f, 3.0f};
static const char* const kWaveNames[] = {"Calm (x0.0)", "Small (x0.5)", "Normal (x1.0)", "Large (x2.0)", "Huge (x3.0)"};
static const char* const kWaveNamesRu[] = {"Штиль (x0.0)", "Небольшие (x0.5)", "Обычные (x1.0)", "Большие (x2.0)", "Огромные (x3.0)"};
static const int kWaveCount = 5;

static const char* quickWeatherName(int idx) {
    idx = ((idx % kQuickWeatherCount) + kQuickWeatherCount) % kQuickWeatherCount;
    return g_language == 1 ? kQuickWeatherNamesRu[idx] : kQuickWeatherNames[idx];
}
static const char* rainName(int idx) {
    idx = ((idx % kRainCount) + kRainCount) % kRainCount;
    return g_language == 1 ? kRainNamesRu[idx] : kRainNames[idx];
}
static const char* windName(int idx) {
    idx = ((idx % kWindCount) + kWindCount) % kWindCount;
    return g_language == 1 ? kWindNamesRu[idx] : kWindNames[idx];
}
static const char* wavesName(int idx) {
    idx = ((idx % kWaveCount) + kWaveCount) % kWaveCount;
    return g_language == 1 ? kWaveNamesRu[idx] : kWaveNames[idx];
}

static void setWeatherName(const char* name, bool announce) {
    if (!name || !*name) return;
    MISC::SET_WEATHER_TYPE(joaat(name), TRUE, TRUE, TRUE, 0.0f, TRUE, FALSE);
    g_currentWeather = name;
    if (announce) notifyf2("Weather: %s", "Погода: %s", name);
}

static void setQuickWeather(int idx) {
    idx = ((idx % kQuickWeatherCount) + kQuickWeatherCount) % kQuickWeatherCount;
    S.weatherIdx = idx;
    S.keepWeather = true;
    setWeatherName(kQuickWeathers[idx], true);
}

static void normalWeather() {
    S.keepWeather = false;
    S.rainIdx = 0;
    MISC::SET_RAIN(0.0f);
    MISC::CLEAR_WEATHER_TYPE_PERSIST();
    notifyMsg("Weather returned to normal", "Погода сброшена к обычной");
}

static void setRain(int idx) {
    idx = ((idx % kRainCount) + kRainCount) % kRainCount;
    S.rainIdx = idx;
    MISC::SET_RAIN(kRain[idx]);
    notifyf2("Rain: %s", "Дождь: %s", rainName(idx));
}
static void setWind(int idx) {
    idx = ((idx % kWindCount) + kWindCount) % kWindCount;
    S.windIdx = idx;
    MISC::SET_WIND_SPEED(kWind[idx]);
    notifyf2("Wind: %s", "Ветер: %s", windName(idx));
}
static void setWaves(int idx) {
    idx = ((idx % kWaveCount) + kWaveCount) % kWaveCount;
    S.wavesIdx = idx;
    MISC::WATER_OVERRIDE_SET_STRENGTH(kWaves[idx]);
    notifyf2("Waves: %s", "Волны: %s", wavesName(idx));
}

static const char* const kWindDirNames[] = {"North", "North-East", "East", "South-East", "South", "South-West", "West", "North-West"};
static const char* const kWindDirNamesRu[] = {"Север", "Северо-восток", "Восток", "Юго-восток", "Юг", "Юго-запад", "Запад", "Северо-запад"};
static const int kWindDirCount = 8;

static const char* windDirName(int idx) {
    idx = ((idx % kWindDirCount) + kWindDirCount) % kWindDirCount;
    return g_language == 1 ? kWindDirNamesRu[idx] : kWindDirNames[idx];
}

static void setWindDir(int idx) {
    idx = ((idx % kWindDirCount) + kWindDirCount) % kWindDirCount;
    S.windDirIdx = idx;
    // 0 = from the north, clockwise in 45-degree steps; the native takes radians.
    const float rad = static_cast<float>(idx) * 45.0f * 0.01745329252f;
    MISC::SET_WIND_DIRECTION(rad);
    notifyf2("Wind direction: %s", "Направление ветра: %s", windDirName(idx));
}

static void applyGameTime(int hour, int minute, bool announce) {
    hour = ((hour % 24) + 24) % 24;
    minute = ((minute % 60) + 60) % 60;
    S.hour = hour;
    S.minute = minute;
    g_lastTimeRead = nowMs();
    CLOCK::SET_CLOCK_TIME(hour, minute, 0, TRUE);
    if (announce) notifyf2("Time set to %02d:%02d", "Время установлено: %02d:%02d", hour, minute);
}

// --- Teleport ---------------------------------------------------------------
static float holdHeight(const Vector3& d) { return std::max(150.0f, d.z + 50.0f); }

static bool groundZ(const Vector3& at, float* out) {
    alignas(16) float normal[4] = {};
    alignas(16) float found = std::numeric_limits<float>::quiet_NaN();
    Vector3 probe = at;
    probe.z = 1000.0f;
    const BOOL ok = MISC::GET_GROUND_Z_AND_NORMAL_FOR_3D_COORD(probe, reinterpret_cast<Any>(&found), reinterpret_cast<Any>(normal));
    if (!ok || !std::isfinite(found) || found < -1000.0f || found > 5000.0f) return false;
    *out = found;
    return true;
}

static void startTeleportTo(const Vector3& dest, const char* labelEn, const char* labelRu, bool remember) {
    if (g_tp.phase != 0) {
        notifyMsg("A teleport is already in progress", "Телепортация уже выполняется");
        return;
    }
    if (!std::isfinite(dest.x) || !std::isfinite(dest.y) || !std::isfinite(dest.z)) {
        notifyMsg("No valid teleport destination", "Нет корректной точки назначения");
        return;
    }
    Entity e = mover();
    if (!existsEntity(e)) return;
    if (remember) {
        g_tp.undo.push_back(ENTITY::GET_ENTITY_COORDS(e, FALSE));
        if (g_tp.undo.size() > 20) g_tp.undo.erase(g_tp.undo.begin());
    }
    const char* label = g_language == 1 ? labelRu : labelEn;
    g_tp.dest = dest;
    g_tp.hold = vec3(dest.x, dest.y, holdHeight(dest));
    g_tp.phase = 1;
    g_tp.loadedAt = 0;
    g_tp.until = nowMs() + 10000;
    teleportRaw(e, g_tp.hold);
    STREAMING::REQUEST_COLLISION_AT_COORD(g_tp.hold);
    notifyf2("Teleporting to %s...", "Телепортация: %s...", label ? label : "destination");
}

static void startWaypointTeleport() {
    if (g_tp.phase != 0) {
        notifyMsg("A teleport is already in progress", "Телепортация уже выполняется");
        return;
    }
    if (!HUD::IS_WAYPOINT_ACTIVE()) {
        notifyMsg("Set a waypoint on the map first", "Сначала поставьте точку маршрута на карте");
        return;
    }
    const Vector3 wp = MAP::_GET_WAYPOINT_COORDS();
    if (!std::isfinite(wp.x) || !std::isfinite(wp.y) || (std::fabs(wp.x) < 0.001f && std::fabs(wp.y) < 0.001f)) {
        notifyMsg("No valid waypoint", "Некорректная точка маршрута");
        return;
    }
    startTeleportTo(wp, "waypoint", "к точке маршрута", true);
}

static void returnToPreviousSpot() {
    if (g_tp.phase != 0) {
        notifyMsg("A teleport is already in progress", "Телепортация уже выполняется");
        return;
    }
    if (g_tp.undo.empty()) {
        notifyMsg("No previous spot to return to", "Нет предыдущего места для возврата");
        return;
    }
    const Vector3 spot = g_tp.undo.back();
    g_tp.undo.pop_back();
    startTeleportTo(spot, "previous spot", "к прошлому месту", false);
}

static void cancelTeleport() {
    if (g_tp.phase == 0) {
        notifyMsg("No teleport in progress", "Телепортация не выполняется");
        return;
    }
    Entity e = mover();
    if (existsEntity(e)) ENTITY::FREEZE_ENTITY_POSITION(e, FALSE);
    g_tp.phase = 0;
    notifyMsg("Teleport cancelled", "Телепортация отменена");
}

static void tickTeleport() {
    if (g_tp.phase == 0) return;
    Entity e = mover();
    if (!existsEntity(e)) {
        g_tp.phase = 0;
        return;
    }
    const ULONGLONG now = nowMs();
    if (g_tp.phase == 2) {
        STREAMING::REQUEST_COLLISION_AT_COORD(ENTITY::GET_ENTITY_COORDS(e, FALSE));
        g_tp.loadedAt = ENTITY::HAS_COLLISION_LOADED_AROUND_ENTITY(e) ? (g_tp.loadedAt ? g_tp.loadedAt : now) : 0;
        if ((g_tp.loadedAt && now - g_tp.loadedAt >= 500) || now > g_tp.until) {
            ENTITY::FREEZE_ENTITY_POSITION(e, FALSE);
            g_tp.phase = 0;
        }
        return;
    }
    // phase 1: hold high above the destination while collision loads
    STREAMING::REQUEST_COLLISION_AT_COORD(g_tp.hold);
    const bool loaded = ENTITY::HAS_COLLISION_LOADED_AROUND_ENTITY(e) != FALSE;
    g_tp.loadedAt = loaded ? (g_tp.loadedAt ? g_tp.loadedAt : now) : 0;
    float z = 0.0f;
    const bool got = loaded && now - g_tp.loadedAt >= 500 && groundZ(g_tp.dest, &z);
    if (got) {
        g_tp.dest.z = z;
        teleportEntity(e, vec3(g_tp.dest.x, g_tp.dest.y, z + 1.0f));
        ENTITY::FREEZE_ENTITY_POSITION(e, TRUE);
        g_tp.phase = 2;
        g_tp.until = now + 5000;
        g_tp.loadedAt = 0;
        notifyMsg("Teleported to waypoint / destination", "Телепортация выполнена");
        return;
    }
    if (now > g_tp.until) {
        g_tp.phase = 0;
        if (g_tp.dest.z > 1.0f && g_tp.dest.z < 4500.0f) {
            teleportEntity(e, vec3(g_tp.dest.x, g_tp.dest.y, g_tp.dest.z + 1.0f));
            notifyMsg("Ground did not load: placed at waypoint height",
                      "Земля не загрузилась: игрок поставлен на высоту точки");
        } else {
            notifyMsg("No safe landing found at the destination", "Не найдено безопасное место для посадки");
        }
        return;
    }
    teleportRaw(e, g_tp.hold);
}

// --- Spawn / give -----------------------------------------------------------
static void spawnVehicleFromModel(const SpawnModel& m) {
    Ped p = me();
    if (!existsEntity(p)) {
        notifyMsg("Wait for the player to load", "Дождитесь загрузки игрока");
        return;
    }
    Entity src = mover();
    Vector3 at = ENTITY::GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(src, vec3(0.0f, 5.5f, 0.5f));
    const float heading = ENTITY::GET_ENTITY_HEADING(src);
    Vehicle v{};
    if (!pSpawnVehicle || !pSpawnVehicle(m.key, at, heading, &v) || !v.valid()) {
        notifyf2("Could not spawn: %s", "Не удалось заспавнить: %s", m.name);
        logf("spawnVehicle failed for %s", m.name);
        return;
    }
    ENTITY::SET_ENTITY_AS_MISSION_ENTITY(v, TRUE, TRUE);
    VEHICLE::SET_VEHICLE_ON_GROUND_PROPERLY(v, TRUE, 0, TRUE);
    PED::SET_PED_INTO_VEHICLE(me(), v, -1);
    g_lastSpawned = v;
    // Remember the most recent models (newest first, up to 10) for the "Recently Spawned" page.
    for (size_t i = 0; i < g_recentSpawns.size(); ++i) {
        if (g_recentSpawns[i].key == m.key) {
            g_recentSpawns.erase(g_recentSpawns.begin() + static_cast<std::ptrdiff_t>(i));
            break;
        }
    }
    g_recentSpawns.insert(g_recentSpawns.begin(), m);
    if (g_recentSpawns.size() > 10) g_recentSpawns.resize(10);
    notifyf2("Spawned: %s", "Заспавнено: %s", m.name);
}

static void giveWeaponByEntry(const GiveWeapon& w) {
    Ped p = me();
    if (!existsEntity(p)) {
        notifyMsg("Wait for the player to load", "Дождитесь загрузки игрока");
        return;
    }
    bool given = false;
    if (pGiveWeapon && !WEAPON::HAS_PED_GOT_WEAPON(p, w.key, 0, FALSE)) {
        given = pGiveWeapon(p, w.key) != FALSE;
        // giveWeapon waits a few frames; refresh the ped reference
        p = me();
    }
    if (WEAPON::HAS_PED_GOT_WEAPON(p, w.key, 0, FALSE)) {
        WEAPON::SET_CURRENT_PED_WEAPON(p, w.key, TRUE, 0, FALSE, FALSE, 0);
        if (given) notifyf2("Received & equipped: %s", "Получено и экипировано: %s", w.name);
        else notifyf2("Equipped: %s", "Экипировано: %s", w.name);
    } else {
        notifyf2("Could not give weapon: %s", "Не удалось выдать оружие: %s", w.name);
        logf("giveWeapon failed for %s (0x%08X)", w.name, w.key);
    }
}

// --- Money ------------------------------------------------------------------
static int cashBalance() {
    Ped p = me();
    if (!existsEntity(p)) return -1;
    const int inv = INVENTORY::_INVENTORY_GET_INVENTORY_ID_FROM_PED(p);
    if (!inv) return -1;
    const int n = INVENTORY::_INVENTORY_GET_INVENTORY_ITEM_COUNT_WITH_ITEMID(inv, 0x7C407083, TRUE);
    return n < 0 ? 0 : n;
}

static void giveCash(int times) {
    if (!pAddStoryCash) {
        notifyMsg("Story cash export is unavailable", "Экспорт наличных недоступен");
        return;
    }
    int ok = 0;
    for (int i = 0; i < times; ++i) {
        if (!pAddStoryCash()) break;
        ++ok;
    }
    if (ok == 0) {
        notifyMsg("Cash could not be added (wallet may be full)", "Не удалось добавить наличные (кошелёк заполнен)");
    } else if (ok < times) {
        notifyf2("Added $%d story cash (wallet cap reached)", "Добавлено $%d наличных (достигнут лимит кошелька)", ok * 250000);
    } else {
        notifyf2("Added $%d story cash", "Добавлено $%d наличных", ok * 250000);
    }
    g_cashIgnoreUntil = nowMs() + 1200;
    g_cash = cashBalance();
    g_lastCash = g_cash;
}

// ---------------------------------------------------------------------------
// Continuous feature ticks
// ---------------------------------------------------------------------------
static void tickNoclip() {
    if (!S.noclip) return;
    Entity cur = mover();
    if (existsEntity(cur) && !sameEntity(cur, g_noclipEntity)) {
        Entity old = g_noclipEntity;
        if (existsEntity(old)) {
            ENTITY::FREEZE_ENTITY_POSITION(old, FALSE);
            ENTITY::SET_ENTITY_COLLISION(old, TRUE, TRUE, FALSE);
        }
        g_noclipEntity = cur;
    }
    Entity e = existsEntity(g_noclipEntity) ? g_noclipEntity : cur;
    if (!existsEntity(e)) return;
    g_noclipEntity = e;
    ENTITY::FREEZE_ENTITY_POSITION(e, TRUE);
    ENTITY::SET_ENTITY_COLLISION(e, FALSE, FALSE, FALSE);
    const Vector3 p = ENTITY::GET_ENTITY_COORDS(e, FALSE);
    const Vector3 c = CAM::GET_GAMEPLAY_CAM_COORD();
    float dx = p.x - c.x, dy = p.y - c.y, dz = p.z - c.z;
    float len = std::sqrt(dx * dx + dy * dy + dz * dz);
    if (len < 0.01f) return;
    dx /= len; dy /= len; dz /= len;
    float dt = MISC::GET_FRAME_TIME();
    if (!std::isfinite(dt) || dt <= 0.0f) dt = 0.016f;
    dt = clampf(dt, 0.0f, 0.1f);
    const float speed = S.flySpeed * (keyHeld(VK_SHIFT) ? 2.5f : 1.0f) * dt;
    const float f = (keyHeld('W') ? 1.0f : 0.0f) - (keyHeld('S') ? 1.0f : 0.0f);
    const float u = (keyHeld(VK_SPACE) ? 1.0f : 0.0f) - (keyHeld(VK_CONTROL) ? 1.0f : 0.0f);
    if (f == 0.0f && u == 0.0f) return;
    teleportRaw(e, vec3(p.x + dx * f * speed, p.y + dy * f * speed, p.z + dz * f * speed + u * speed));
}

static void startNoclip() {
    g_noclipEntity = mover();
    if (existsEntity(g_noclipEntity)) {
        ENTITY::FREEZE_ENTITY_POSITION(g_noclipEntity, TRUE);
        ENTITY::SET_ENTITY_COLLISION(g_noclipEntity, FALSE, FALSE, FALSE);
    }
}

static void stopNoclip() {
    Entity e = g_noclipEntity;
    if (existsEntity(e)) {
        ENTITY::FREEZE_ENTITY_POSITION(e, FALSE);
        ENTITY::SET_ENTITY_COLLISION(e, TRUE, TRUE, FALSE);
    }
    Entity cur = mover();
    if (existsEntity(cur) && !sameEntity(cur, e)) {
        ENTITY::FREEZE_ENTITY_POSITION(cur, FALSE);
        ENTITY::SET_ENTITY_COLLISION(cur, TRUE, TRUE, FALSE);
    }
    g_noclipEntity = Entity{};
}

static void stopFlyVehicle() {
    if (existsEntity(g_flyingVehicle)) VEHICLE::SET_VEHICLE_GRAVITY(g_flyingVehicle, TRUE);
    g_flyingVehicle = Entity{};
}

static void tickFlyVehicle() {
    Vehicle v = myVehicle();
    if (g_flyingVehicle.valid() && (!S.flyVehicle || !sameEntity(v, g_flyingVehicle))) {
        if (existsEntity(g_flyingVehicle)) VEHICLE::SET_VEHICLE_GRAVITY(g_flyingVehicle, TRUE);
        g_flyingVehicle = Entity{};
    }
    if (!S.flyVehicle || !existsEntity(v)) return;
    g_flyingVehicle = v;
    VEHICLE::SET_VEHICLE_GRAVITY(v, FALSE);
    const Vector3 r = CAM::GET_GAMEPLAY_CAM_ROT(2);
    const float pitch = r.x * 0.0174533f, yaw = r.z * 0.0174533f;
    const Vector3 dir = vec3(-std::sin(yaw) * std::cos(pitch), std::cos(yaw) * std::cos(pitch), std::sin(pitch));
    float speed = 0.0f;
    if (keyHeld('W')) speed = S.flySpeed * (keyHeld(VK_SHIFT) ? 2.0f : 1.0f);
    else if (keyHeld('S')) speed = -S.flySpeed * 0.4f;
    ENTITY::SET_ENTITY_VELOCITY(v, vec3(dir.x * speed, dir.y * speed, dir.z * speed));
}

static void tickVehicleInvisible() {
    Vehicle v = myVehicle();
    const bool want = S.vehicleInvisible && existsEntity(v);
    const Entity target = want ? v : Entity{};
    if (g_hiddenVehicle.valid() && (!want || !sameEntity(g_hiddenVehicle, target))) {
        if (existsEntity(g_hiddenVehicle)) ENTITY::SET_ENTITY_VISIBLE(g_hiddenVehicle, TRUE);
        g_hiddenVehicle = Entity{};
    }
    if (want && !sameEntity(g_hiddenVehicle, target)) {
        ENTITY::SET_ENTITY_VISIBLE(target, FALSE);
        g_hiddenVehicle = target;
    }
}

static void applyVehicleInvisible(bool on) {
    (void)on;
    tickVehicleInvisible();
}

static void tickSuperJump() {
    if (!S.superJump) {
        g_jumpBoosted = false;
        return;
    }
    Ped p = me();
    if (!existsEntity(p) || ENTITY::IS_ENTITY_DEAD(p)) return;
    const bool jumping = PED::IS_PED_JUMPING(p) != FALSE;
    if (jumping && !g_jumpBoosted) {
        const Vector3 f = ENTITY::GET_ENTITY_FORWARD_VECTOR(p);
        ENTITY::SET_ENTITY_VELOCITY(p, vec3(f.x * 8.0f, f.y * 8.0f, 16.0f));
    }
    g_jumpBoosted = jumping;
}

static ULONGLONG g_lastExplosion = 0;

static void tickAimedShots(Ped p) {
    if (!S.oneShot && !S.explosiveAmmo) return;
    if (!existsEntity(p) || ENTITY::IS_ENTITY_DEAD(p)) return;
    if (!PED::IS_PED_SHOOTING(p)) return;
    alignas(16) Entity target{};
    if (!PLAYER::GET_ENTITY_PLAYER_IS_FREE_AIMING_AT(PLAYER::GET_PLAYER_INDEX(), reinterpret_cast<Any>(&target))) return;
    if (!target.valid() || sameEntity(target, p) || sameEntity(target, myVehicle())) return;
    if (!existsEntity(target) || ENTITY::IS_ENTITY_DEAD(target)) return;
    if (S.oneShot && ENTITY::IS_ENTITY_A_PED(target)) ENTITY::SET_ENTITY_HEALTH(target, 0, p, FALSE, FALSE);
    const ULONGLONG now = nowMs();
    if (S.explosiveAmmo && now - g_lastExplosion >= 200) {
        g_lastExplosion = now;
        FIRE::ADD_EXPLOSION(ENTITY::GET_ENTITY_COORDS(target, FALSE), 2, 1.0f, TRUE, FALSE, 0.5f);
    }
}

static void tickSemiGod(Ped p) {
    if (!S.semiGod || S.god) {
        g_semiLastHealth = -1;
        return;
    }
    if (!existsEntity(p) || ENTITY::IS_ENTITY_DEAD(p)) {
        g_semiLastHealth = -1;
        return;
    }
    const int h = ENTITY::GET_ENTITY_HEALTH(p);
    const int maxHp = ENTITY::GET_ENTITY_MAX_HEALTH(p, FALSE);
    if (g_semiLastHealth < 0) {
        g_semiLastHealth = h;
        return;
    }
    if (h > g_semiLastHealth + 5 || g_semiLastHealth > maxHp + 50) {
        g_semiLastHealth = h;
        return;
    }
    if (h < g_semiLastHealth) {
        int restored = g_semiLastHealth - (g_semiLastHealth - h) / 2;
        if (restored < 1 && g_semiLastHealth > 0) restored = 1;
        ENTITY::SET_ENTITY_HEALTH(p, restored, Ped{}, FALSE, FALSE);
        g_semiLastHealth = restored;
    } else {
        g_semiLastHealth = h;
    }
}

static void tickGoodDeeds() {
    if (!S.goodDeeds) return;
    float cur = 0.0f;
    if (!readGoodDeeds(&cur)) return;
    if (!g_deedBaselineValid) {
        g_deedBaseline = cur;
        g_deedBaselineValid = true;
        logf("good deeds baseline captured = %.4f", cur);
        return;
    }
    if (cur < g_deedBaseline - 0.0005f) {
        PLAYER::_0x4FA3A918D3A62600(static_cast<Hash>(0x2FE5AF54), g_deedBaseline);
    }
}

static void tickCash(ULONGLONG now) {
    if (now - g_lastCashPoll < 400) return;
    g_lastCashPoll = now;
    const int cur = cashBalance();
    if (cur < 0) return;
    g_cash = cur;
    if (now < g_cashIgnoreUntil) {
        g_lastCash = cur;
        g_haveCashBaseline = true;
        return;
    }
    if (!g_haveCashBaseline || g_lastCash < 0) {
        g_lastCash = cur;
        g_haveCashBaseline = true;
        return;
    }
    if (cur > g_lastCash) {
        const int delta = cur - g_lastCash;
        g_lastCash = cur;
        if (S.cashMultiplier && delta > 0 && pAddStoryCash) {
            if (pAddStoryCash()) {
                g_cash = cashBalance();
                g_lastCash = g_cash;
                g_cashIgnoreUntil = now + 1000;
                notifyMsg("Cash Multiplier: bonus +$250,000", "Множитель наличных: бонус +$250,000");
            } else {
                notifyMsg("Cash Multiplier: bonus could not be added (wallet full?)",
                          "Множитель наличных: не удалось добавить бонус (кошелёк заполнен?)");
            }
        }
    } else if (cur < g_lastCash) {
        g_lastCash = cur;
    }
}

static void tickTime(ULONGLONG now) {
    if (!g_timeInitDone) {
        g_timeInitDone = 1;
        const int h = CLOCK::GET_CLOCK_HOURS();
        const int m = CLOCK::GET_CLOCK_MINUTES();
        if (h >= 0 && h < 24) S.hour = h;
        if (m >= 0 && m < 60) S.minute = (m / 5) * 5;
    }
    if (S.freezeTime) return;
    // Follow the live game clock while it is not frozen, so the Time page shows the real time.
    if (now - g_lastTimeRead >= 500) {
        g_lastTimeRead = now;
        const int h = CLOCK::GET_CLOCK_HOURS();
        const int m = CLOCK::GET_CLOCK_MINUTES();
        if (h >= 0 && h < 24) S.hour = h;
        if (m >= 0 && m < 60) S.minute = (m / 5) * 5;
    }
}

// --- Regeneration / max health ---------------------------------------------
// The game gives no natural health regeneration on this build (checked by ViceMenu), so
// x2/x5/x10 are the menu's own: that many health points per second while alive.
// The game's own multiplier is still set for builds where it works (Normal = 1, Off = 0).
static const float kRegenRate[] = {1.0f, 0.0f, 2.0f, 5.0f, 10.0f};
static const char* const kRegenNamesEn[] = {"Normal", "Off", "x2", "x5", "x10"};
static const char* const kRegenNamesRu[] = {"Обычное", "Выкл.", "x2", "x5", "x10"};
static const int kRegenCount = 5;

static const char* regenName(int i) {
    i = clampi(i, 0, kRegenCount - 1);
    return g_language == 1 ? kRegenNamesRu[i] : kRegenNamesEn[i];
}

static const int kMaxHealthValues[] = {0, 250, 500, 1000};
static const char* const kMaxHealthNamesEn[] = {"Default", "250 HP", "500 HP", "1000 HP"};
static const char* const kMaxHealthNamesRu[] = {"Стандартное", "250 HP", "500 HP", "1000 HP"};
static const int kMaxHealthCount = 4;

static const char* maxHealthName(int i) {
    i = clampi(i, 0, kMaxHealthCount - 1);
    return g_language == 1 ? kMaxHealthNamesRu[i] : kMaxHealthNamesEn[i];
}

static void setRegen(int idx) {
    S.regenIdx = clampi(idx, 0, kRegenCount - 1);
    PLAYER::SET_PLAYER_HEALTH_RECHARGE_MULTIPLIER(PLAYER::GET_PLAYER_INDEX(), kRegenRate[S.regenIdx]);
    g_regenCarry = 0.0f;
    g_lastRegenTick = nowMs();
}

static void tickRegen(Ped p) {
    const ULONGLONG now = nowMs();
    const float dt = g_lastRegenTick ? clampf((now - g_lastRegenTick) / 1000.0f, 0.0f, 0.5f) : 0.0f;
    g_lastRegenTick = now;
    const int idx = clampi(S.regenIdx, 0, kRegenCount - 1);
    if (idx < 2 || !existsEntity(p) || ENTITY::IS_ENTITY_DEAD(p)) {
        g_regenCarry = 0.0f;
        return;
    }
    g_regenCarry += kRegenRate[idx] * dt;
    const int whole = static_cast<int>(g_regenCarry);
    if (whole <= 0) return;
    g_regenCarry -= static_cast<float>(whole);
    const int h = ENTITY::GET_ENTITY_HEALTH(p);
    const int maxHp = ENTITY::GET_ENTITY_MAX_HEALTH(p, FALSE);
    if (h <= 0 || maxHp <= 0 || h >= maxHp) return;
    ENTITY::SET_ENTITY_HEALTH(p, std::min(maxHp, h + whole), Ped{}, FALSE, FALSE);
}

static void applyMaxHealth(bool announce, bool fill = false) {
    Ped p = me();
    if (!existsEntity(p)) return;
    const int idx = clampi(S.maxHealthIdx, 0, kMaxHealthCount - 1);
    if (idx == 0) {
        if (g_savedMaxHealth > 0) {
            ENTITY::SET_ENTITY_MAX_HEALTH(p, g_savedMaxHealth);
            PED::SET_PED_MAX_HEALTH(p, g_savedMaxHealth);
            g_savedMaxHealth = -1;
        }
    } else {
        if (g_savedMaxHealth < 0) {
            const int cur = ENTITY::GET_ENTITY_MAX_HEALTH(p, FALSE);
            g_savedMaxHealth = cur > 0 ? cur : 0;
        }
        const int mh = kMaxHealthValues[idx];
        if (ENTITY::GET_ENTITY_MAX_HEALTH(p, FALSE) != mh) {
            ENTITY::SET_ENTITY_MAX_HEALTH(p, mh);
            PED::SET_PED_MAX_HEALTH(p, mh);
        }
        if (fill) {
            const int h = ENTITY::GET_ENTITY_HEALTH(p);
            if (h > 0 && h < mh) ENTITY::SET_ENTITY_HEALTH(p, mh, Ped{}, FALSE, FALSE);
        }
    }
    if (announce) notifyf2("Max health: %s", "Макс. здоровье: %s", maxHealthName(idx));
}

static void tickHud(ULONGLONG now, Ped p) {
    if (!C.showHud) return;
    if (g_hudValid && now - g_lastHudUpdate < 250) return;
    g_lastHudUpdate = now;
    g_hudValid = true;
    char b[128];
    const int h = CLOCK::GET_CLOCK_HOURS();
    const int m = CLOCK::GET_CLOCK_MINUTES();
    std::snprintf(b, sizeof(b), "%02d:%02d", (h >= 0 && h < 24) ? h : 0, (m >= 0 && m < 60) ? m : 0);
    g_hudTime = b;
    const Vector3 c = ENTITY::GET_ENTITY_COORDS(p, FALSE);
    std::snprintf(b, sizeof(b), "X %.0f   Y %.0f   Z %.0f", c.x, c.y, c.z);
    g_hudPos = b;
    const Entity mv = mover();
    const float sp = ENTITY::GET_ENTITY_SPEED(mv) * 3.6f;
    std::snprintf(b, sizeof(b), "%.0f km/h", sp);
    g_hudSpeed = b;
    const float hd = ENTITY::GET_ENTITY_HEADING(mv);
    const int deg = ((static_cast<int>(std::lround(hd)) % 360) + 360) % 360;
    static const char* const compassEn[8] = {"N", "NE", "E", "SE", "S", "SW", "W", "NW"};
    static const char* const compassRu[8] = {"С", "СВ", "В", "ЮВ", "Ю", "ЮЗ", "З", "СЗ"};
    const int oct = ((deg + 22) / 45) % 8;
    std::snprintf(b, sizeof(b), "%s %d\xC2\xB0", (g_language == 1 ? compassRu : compassEn)[oct], deg);
    g_hudHeading = b;
}

static void tickAll() {
    ensureConfigLoaded();
    Ped p = me();
    if (!existsEntity(p)) return;
    const ULONGLONG now = nowMs();

    if (!g_firstPlayerSeen) {
        g_firstPlayerSeen = true;
        notifyf2("ViceCheats %s loaded. Press F1.", "ViceCheats %s загружено. Нажмите F1.", kMenuVersion);
        if (!g_buildWarned && pGetGameVersion) {
            const uint32_t v = pGetGameVersion();
            if (v != 1794606036u) {
                g_buildWarned = true;
                notifyMsg("ViceCheats targets build 1.0.2.1; some features may not work on this build",
                          "ViceCheats рассчитано на сборку 1.0.2.1; часть функций может не работать");
            }
        }
        logf("player loaded; menu ready (F1)");
    }

    // Per-frame calls only for features that are actually on. An idle menu makes no extra native calls.
    tickRegen(p);
    if (S.runSpeed != 1.0f) PED::SET_PED_MOVE_RATE_OVERRIDE(p, S.runSpeed);
    if (S.noclip) tickNoclip();
    if (S.superJump) tickSuperJump();
    if (S.oneShot || S.explosiveAmmo) tickAimedShots(p);
    if (S.dumbPeople) PED::SET_BLOCKING_OF_NON_TEMPORARY_EVENTS_FOR_AMBIENT_PEDS_THIS_FRAME(TRUE);
    if (S.pedsFlee) PLAYER::SET_ALL_RANDOM_PEDS_FLEE_THIS_FRAME(p);
    if (S.noPeds) {
        PED::SET_PED_DENSITY_MULTIPLIER_THIS_FRAME(0.0f);
        PED::SET_SCENARIO_PED_DENSITY_MULTIPLIER_THIS_FRAME(0.0f);
    }
    if (S.noTraffic) {
        VEHICLE::SET_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME(0.0f);
        VEHICLE::SET_RANDOM_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME(0.0f);
        VEHICLE::SET_PARKED_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME(0.0f);
        VEHICLE::SET_RANDOM_TRAINS(FALSE);
        VEHICLE::SET_RANDOM_BOATS(FALSE);
    }
    if (S.flyVehicle || g_flyingVehicle.valid()) tickFlyVehicle();
    if (S.vehicleInvisible || g_hiddenVehicle.valid()) tickVehicleInvisible();
    if (S.semiGod && !S.god) tickSemiGod(p);
    if (g_tp.phase != 0) tickTeleport();

    // Every 500 ms: re-apply state the game's scripts may reset.
    if (now - g_lastSlow >= 500) {
        g_lastSlow = now;
        if (S.god) {
            ENTITY::SET_ENTITY_INVINCIBLE(p, TRUE);
            ENTITY::SET_ENTITY_CAN_BE_DAMAGED(p, FALSE);
        }
        if (S.fullFocus && PLAYER::VI_GET_PLAYER_SPECIAL_ABILITY_AMOUNT(p, 0) < 100.0f)
            PLAYER::VI_CHARGE_SPECIAL_ABILITY(p, 0, 100.0f, TRUE, FALSE);
        if (S.infiniteStamina) PED::_RESTORE_PED_STAMINA(p, 100.0f);
        if (S.noCops) {
            PLAYER::SET_MAX_WANTED_LEVEL(0);
            PLAYER::_SET_DISABLE_PLAYER_WANTED_LEVEL(p, TRUE);
            PLAYER::CLEAR_PLAYER_WANTED_LEVEL(p);
            PED::SET_CREATE_RANDOM_COPS(FALSE);
        }
        if (S.dumberCops) PLAYER::SET_POLICE_IGNORE_PLAYER(p, TRUE);
        if (S.npcReactionsOff) PLAYER::SET_EVERYONE_IGNORE_PLAYER(p, TRUE);
        if (S.noRagdoll) PED::SET_PED_CAN_RAGDOLL(p, FALSE);
        if (S.invisible) ENTITY::SET_ENTITY_VISIBLE(p, FALSE);
        if (S.infiniteAmmo) WEAPON::SET_PED_INFINITE_AMMO_CLIP(p, TRUE);
        if (S.infiniteReserve) WEAPON::SET_PED_INFINITE_AMMO(p, TRUE, 0);
        if (S.seatbelt) PED::SET_PED_CAN_BE_KNOCKED_OFF_VEHICLE(p, 1);
        if (S.perfectAccuracy) PED::SET_PED_ACCURACY(p, 100);
        if (S.drunkMode) PED::_SET_PED_DRUNKNESS(p, TRUE, 0.6f);
        if (S.freezePosition) {
            Entity mv = existsEntity(g_frozenEntity) ? g_frozenEntity : mover();
            if (existsEntity(mv)) {
                g_frozenEntity = mv;
                ENTITY::FREEZE_ENTITY_POSITION(mv, TRUE);
            }
        }
        if (S.maxHealthIdx > 0) applyMaxHealth(false);

        if (S.vehicleGod || S.autoRepair || S.vehiclePower > 0) {
            Vehicle v = myVehicle();
            if (existsEntity(v)) {
                if (S.vehicleGod) {
                    ENTITY::SET_ENTITY_INVINCIBLE(v, TRUE);
                    VEHICLE::SET_VEHICLE_CAN_BE_VISIBLY_DAMAGED(v, FALSE);
                    VEHICLE::SET_VEHICLE_TYRES_CAN_BURST(v, FALSE);
                    VEHICLE::SET_DISABLE_VEHICLE_PETROL_TANK_DAMAGE(v, TRUE);
                }
                if (S.autoRepair) repairCurrentVehicle(true);
                if (S.vehiclePower > 0)
                    VEHICLE::SET_VEHICLE_CHEAT_POWER_INCREASE(v, kVehPower[clampi(S.vehiclePower, 0, kVehPowerCount - 1)]);
            }
        }
        if (S.keepWeather && !g_currentWeather.empty()) setWeatherName(g_currentWeather.c_str(), false);
        if (S.nightVision) GRAPHICS::SET_TRANSITION_TIMECYCLE_MODIFIER(static_cast<int>(joaat("EquipmentNightVision")), 0.0f);
        if (S.thermalVision) GRAPHICS::_0xC9A1158E603136A2(TRUE);
        if (S.freezeTime) CLOCK::PAUSE_CLOCK(TRUE, TRUE);
        if (S.goodDeeds) tickGoodDeeds();
    }
    tickTime(now);
    tickCash(now);
    if (C.showHud) tickHud(now, p);
}

// Restore the game when ViceHook reloads/unloads the plugin. No waiting calls here.
static void restoreAllForUnload() {
    if (!g_vhReady) return;
    restoreWeaponStats(0xFu);
    if (g_tp.phase != 0) {
        Entity e = mover();
        if (existsEntity(e)) ENTITY::FREEZE_ENTITY_POSITION(e, FALSE);
        g_tp.phase = 0;
    }
    if (S.noclip) { S.noclip = false; stopNoclip(); }
    if (S.flyVehicle) { S.flyVehicle = false; stopFlyVehicle(); }
    if (g_frozenEntity.valid()) {
        if (existsEntity(g_frozenEntity)) ENTITY::FREEZE_ENTITY_POSITION(g_frozenEntity, FALSE);
        g_frozenEntity = Entity{};
    }
    if (g_hiddenVehicle.valid()) {
        if (existsEntity(g_hiddenVehicle)) ENTITY::SET_ENTITY_VISIBLE(g_hiddenVehicle, TRUE);
        g_hiddenVehicle = Entity{};
    }
    Ped p = me();
    if (existsEntity(p)) {
        PED::SET_PED_MOVE_RATE_OVERRIDE(p, 1.0f);
        ENTITY::SET_ENTITY_INVINCIBLE(p, FALSE);
        ENTITY::SET_ENTITY_CAN_BE_DAMAGED(p, TRUE);
        ENTITY::SET_ENTITY_VISIBLE(p, TRUE);
        ENTITY::FREEZE_ENTITY_POSITION(p, FALSE);
        PED::SET_PED_CAN_RAGDOLL(p, TRUE);
        PED::SET_PED_CAN_BE_KNOCKED_OFF_VEHICLE(p, 0);
        PED::_SET_PED_DRUNKNESS(p, FALSE, 0.0f);
        WEAPON::SET_PED_INFINITE_AMMO_CLIP(p, FALSE);
        WEAPON::SET_PED_INFINITE_AMMO(p, FALSE, 0);
        PLAYER::SET_PLAYER_HEALTH_RECHARGE_MULTIPLIER(PLAYER::GET_PLAYER_INDEX(), 1.0f);
        if (g_savedMaxHealth > 0) {
            ENTITY::SET_ENTITY_MAX_HEALTH(p, g_savedMaxHealth);
            PED::SET_PED_MAX_HEALTH(p, g_savedMaxHealth);
        }
        g_savedMaxHealth = -1;
        PLAYER::SET_POLICE_IGNORE_PLAYER(p, FALSE);
        PLAYER::SET_EVERYONE_IGNORE_PLAYER(p, FALSE);
        PLAYER::_SET_DISABLE_PLAYER_WANTED_LEVEL(p, FALSE);
        PLAYER::SET_MAX_WANTED_LEVEL(g_savedMaxWantedValid ? g_savedMaxWanted : 5);
        PLAYER::CLEAR_PLAYER_WANTED_LEVEL(p);
        PED::SET_CREATE_RANDOM_COPS(TRUE);
        GRAPHICS::_0xC9A1158E603136A2(FALSE);
        if (g_savedAccuracy >= 0) PED::SET_PED_ACCURACY(p, g_savedAccuracy);
        g_savedAccuracy = -1;
        if (S.autoDrive) TASK::CLEAR_PED_TASKS(p, TRUE, FALSE);
    }
    S.autoDrive = false;
    GRAPHICS::CLEAR_TIMECYCLE_MODIFIER();
    CLOCK::PAUSE_CLOCK(FALSE, FALSE);
    MISC::SET_GRAVITY_LEVEL(0);
    MISC::SET_TIME_SCALE(1.0f);
    Vehicle v = myVehicle();
    if (existsEntity(v)) {
        ENTITY::SET_ENTITY_INVINCIBLE(v, FALSE);
        ENTITY::SET_ENTITY_VISIBLE(v, TRUE);
        ENTITY::FREEZE_ENTITY_POSITION(v, FALSE);
        VEHICLE::SET_VEHICLE_CAN_BE_VISIBLY_DAMAGED(v, TRUE);
        VEHICLE::SET_VEHICLE_TYRES_CAN_BURST(v, TRUE);
        VEHICLE::SET_DISABLE_VEHICLE_PETROL_TANK_DAMAGE(v, FALSE);
        VEHICLE::SET_VEHICLE_GRAVITY(v, TRUE);
        VEHICLE::SET_VEHICLE_CHEAT_POWER_INCREASE(v, 1.0f);
        VEHICLE::_0x1B9107B9A2DDFF65(v, FALSE);
        VEHICLE::SET_VEHICLE_HAS_MUTED_SIRENS(v, FALSE);
    }
    // do not leave weather locked
    MISC::SET_RAIN(0.0f);
    MISC::CLEAR_WEATHER_TYPE_PERSIST();
}
// ---------------------------------------------------------------------------
// Shared feature helpers: used by both menu rows and key bindings so a
// bound key behaves exactly like pressing ENTER on the matching row.
// ---------------------------------------------------------------------------
static bool setNoclipState(bool on) {
    S.noclip = on;
    if (on) {
        if (S.flyVehicle) {
            S.flyVehicle = false;
            stopFlyVehicle();
        }
        startNoclip();
        notifyMsg("Noclip: W/S move, SPACE/CTRL up/down, SHIFT faster",
                  "Ноклип: W/S — движение, SPACE/CTRL — вверх/вниз, SHIFT — быстрее");
    } else {
        stopNoclip();
        notifyMsg("Noclip: OFF", "Ноклип: ВЫКЛ");
    }
    return false;  // custom notice shown above
}

static bool setFlyVehicleState(bool on) {
    S.flyVehicle = on;
    if (on) {
        if (S.noclip) {
            S.noclip = false;
            stopNoclip();
        }
        if (!existsEntity(myVehicle()))
            notifyMsg("Fly Vehicle: get into a vehicle first", "Полёт транспорта: сначала сядьте в транспорт");
        else
            notifyMsg("Fly Vehicle: hold W/S along the camera, SHIFT to boost",
                      "Полёт транспорта: W/S по камере, SHIFT — ускорение");
    } else {
        stopFlyVehicle();
        notifyMsg("Fly Vehicle: OFF", "Полёт транспорта: ВЫКЛ");
    }
    return false;
}

static bool setNoRecoilState(bool on) {
    S.noRecoil = on;
    if (!applyWeaponStats(true)) {
        S.noRecoil = false;
        restoreWeaponStats(0xFu);
        return false;
    }
    return true;
}

static bool setNoSpreadState(bool on) {
    S.noSpread = on;
    if (!applyWeaponStats(true)) {
        S.noSpread = false;
        restoreWeaponStats(0xFu);
        return false;
    }
    return true;
}

static bool setNightVisionState(bool on) {
    S.nightVision = on;
    if (on) {
        if (S.thermalVision) {
            S.thermalVision = false;
            applyThermal(false, false);
        }
        applyNightVision(true, false);
    } else {
        applyNightVision(false, false);
    }
    return true;
}

static bool setThermalState(bool on) {
    S.thermalVision = on;
    if (on) {
        if (S.nightVision) {
            S.nightVision = false;
            applyNightVision(false, false);
        }
        applyThermal(true, false);
    } else {
        applyThermal(false, false);
    }
    return true;
}

static bool setDrunkState(bool on) {
    S.drunkMode = on;
    Ped p = me();
    if (existsEntity(p)) PED::_SET_PED_DRUNKNESS(p, on ? TRUE : FALSE, on ? 0.6f : 0.0f);
    return true;
}

static bool setFreezeState(bool on) {
    S.freezePosition = on;
    if (!on) {
        if (existsEntity(g_frozenEntity)) ENTITY::FREEZE_ENTITY_POSITION(g_frozenEntity, FALSE);
        Entity mv = mover();
        if (existsEntity(mv) && !sameEntity(mv, g_frozenEntity)) ENTITY::FREEZE_ENTITY_POSITION(mv, FALSE);
        g_frozenEntity = Entity{};
        return true;
    }
    Entity mv = mover();
    if (!existsEntity(mv)) return false;
    g_frozenEntity = mv;
    ENTITY::FREEZE_ENTITY_POSITION(mv, TRUE);
    return true;
}

static bool setInfiniteReserveState(bool on) {
    S.infiniteReserve = on;
    Ped p = me();
    if (existsEntity(p)) WEAPON::SET_PED_INFINITE_AMMO(p, on ? TRUE : FALSE, 0);
    return true;
}

static bool setAutoDriveState(bool on) {
    S.autoDrive = on;
    Ped p = me();
    if (!existsEntity(p)) return false;
    if (!on) {
        TASK::CLEAR_PED_TASKS(p, TRUE, FALSE);
        notifyMsg("Auto Drive: OFF", "Автопилот: ВЫКЛ");
        return false;
    }
    Vehicle v = myVehicle();
    if (!existsEntity(v)) {
        S.autoDrive = false;
        notifyMsg("Get into a vehicle first", "Сначала сядьте в транспорт");
        return false;
    }
    TASK::TASK_VEHICLE_DRIVE_WANDER(p, v, 20.0f, 786603, FALSE);
    TASK::SET_DRIVE_TASK_CRUISE_SPEED(p, 20.0f);
    notifyMsg("Auto Drive: the car cruises on its own", "Автопилот: машина едет сама");
    return false;
}

static void cycleRegen(int d) {
    const int n = ((S.regenIdx + d) % kRegenCount + kRegenCount) % kRegenCount;
    setRegen(n);
    notifyf2("Health regen: %s", "Регенерация здоровья: %s", regenName(S.regenIdx));
}

static void cycleMaxHealth(int d) {
    S.maxHealthIdx = ((S.maxHealthIdx + d) % kMaxHealthCount + kMaxHealthCount) % kMaxHealthCount;
    applyMaxHealth(true, true);
}

static const char* sirenName(int stage) {
    static const char* const en[] = {"Off", "Lights only", "Lights + sound"};
    static const char* const ru[] = {"Выкл", "Только маячки", "Маячки + звук"};
    stage = clampi(stage, 0, 2);
    return g_language == 1 ? ru[stage] : en[stage];
}

static void setSirenStage(int stage) {
    Vehicle v = myVehicle();
    if (!existsEntity(v)) {
        notifyMsg("Get into a vehicle first", "Сначала сядьте в транспорт");
        return;
    }
    stage = ((stage % 3) + 3) % 3;
    S.sirenStage = stage;
    // Same native sequence ViceMenu verified in game on 1.0.2.1: lights only / lights + sound.
    VEHICLE::_0x1B9107B9A2DDFF65(v, stage > 0 ? TRUE : FALSE);
    VEHICLE::SET_VEHICLE_HAS_MUTED_SIRENS(v, stage == 1 ? TRUE : FALSE);
    notifyf2("Siren: %s", "Сирена: %s", sirenName(stage));
}

static void cleanPlayer() {
    Ped p = me();
    if (!existsEntity(p)) return;
    PED::CLEAR_PED_BLOOD_DAMAGE(p);
    PED::CLEAR_PED_WETNESS(p);
    PED::CLEAR_PED_ENV_DIRT(p);
    notifyMsg("Player cleaned", "Игрок очищен");
}

static void cleanVehicle() {
    Vehicle v = myVehicle();
    if (!existsEntity(v)) {
        notifyMsg("Get into a vehicle first", "Сначала сядьте в транспорт");
        return;
    }
    VEHICLE::SET_VEHICLE_DIRT_LEVEL(v, 0.0f);
    GRAPHICS::WASH_DECALS_FROM_VEHICLE(v, 10.0f);
    notifyMsg("Vehicle cleaned", "Транспорт очищен");
}

static void fixVehicleTyres() {
    Vehicle v = myVehicle();
    if (!existsEntity(v)) {
        notifyMsg("Get into a vehicle first", "Сначала сядьте в транспорт");
        return;
    }
    for (int t = 0; t < 8; ++t) VEHICLE::SET_VEHICLE_TYRE_FIXED(v, t);
    notifyMsg("Tyres repaired", "Шины починены");
}

static void stopVehicle() {
    Vehicle v = myVehicle();
    if (!existsEntity(v)) {
        notifyMsg("Get into a vehicle first", "Сначала сядьте в транспорт");
        return;
    }
    VEHICLE::SET_VEHICLE_FORWARD_SPEED(v, 0.0f, FALSE);
    ENTITY::SET_ENTITY_VELOCITY(v, vec3(0.0f, 0.0f, 0.0f));
    ENTITY::SET_ENTITY_ANGULAR_VELOCITY(v, vec3(0.0f, 0.0f, 0.0f));
    notifyMsg("Vehicle stopped", "Транспорт остановлен");
}

static void setVehicleDoors(bool open) {
    Vehicle v = myVehicle();
    if (!existsEntity(v)) {
        notifyMsg("Get into a vehicle first", "Сначала сядьте в транспорт");
        return;
    }
    if (!open) {
        VEHICLE::SET_VEHICLE_DOORS_SHUT(v, FALSE);
        notifyMsg("Doors closed", "Двери закрыты");
        return;
    }
    for (int d = 0; d < 6; ++d) VEHICLE::SET_VEHICLE_DOOR_OPEN(v, d, FALSE, FALSE);
    notifyMsg("Doors opened", "Двери открыты");
}

static void enterNearestVehicle() {
    Ped p = me();
    if (!existsEntity(p)) return;
    const Vector3 at = ENTITY::GET_ENTITY_COORDS(p, FALSE);
    Entity v = VEHICLE::GET_CLOSEST_VEHICLE(at, 50.0f, 0, 70);
    if (!existsEntity(v)) {
        notifyMsg("No vehicle within 50 m", "Нет транспорта в радиусе 50 м");
        return;
    }
    PED::SET_PED_INTO_VEHICLE(p, v, -1);
    notifyMsg("Entered the nearest vehicle", "Игрок сел в ближайший транспорт");
}

static void driveToWaypoint() {
    Ped p = me();
    Vehicle v = myVehicle();
    if (!existsEntity(p) || !existsEntity(v)) {
        notifyMsg("Get into a vehicle first", "Сначала сядьте в транспорт");
        return;
    }
    if (!HUD::IS_WAYPOINT_ACTIVE()) {
        notifyMsg("Set a waypoint on the map first", "Сначала поставьте точку маршрута на карте");
        return;
    }
    const Vector3 wp = MAP::_GET_WAYPOINT_COORDS();
    if (!std::isfinite(wp.x) || !std::isfinite(wp.y) || (std::fabs(wp.x) < 0.001f && std::fabs(wp.y) < 0.001f)) {
        notifyMsg("No valid waypoint", "Некорректная точка маршрута");
        return;
    }
    TASK::TASK_VEHICLE_DRIVE_TO_COORD(p, v, wp, 25.0f, 0, 0, 0, 10.0f, -1.0f);
    notifyMsg("Driving to the waypoint", "Едем к точке маршрута");
}

static void refillCurrentWeaponAmmo() {
    Ped p = me();
    if (!existsEntity(p)) return;
    const BOOL ok = WEAPON::_REFILL_AMMO_IN_CURRENT_PED_WEAPON(p);
    if (ok) notifyMsg("Ammo refilled", "Патроны пополнены");
    else notifyMsg("Hold a weapon first (or ammo is already full)", "Возьмите оружие в руки (или патроны уже полны)");
}

static void clearAreaAround() {
    Ped p = me();
    if (!existsEntity(p)) return;
    const Vector3 c = ENTITY::GET_ENTITY_COORDS(p, FALSE);
    MISC::CLEAR_AREA(c, 40.0f, 0);
    notifyMsg("Area around the player cleared", "Область вокруг игрока очищена");
}

static void blinkForward() {
    if (g_tp.phase != 0) {
        notifyMsg("A teleport is already in progress", "Телепортация уже выполняется");
        return;
    }
    Entity e = mover();
    if (!existsEntity(e)) return;
    const Vector3 at = ENTITY::GET_ENTITY_COORDS(e, FALSE);
    const Vector3 fwd = ENTITY::GET_ENTITY_FORWARD_VECTOR(e);
    g_tp.undo.push_back(at);
    if (g_tp.undo.size() > 20) g_tp.undo.erase(g_tp.undo.begin());
    teleportEntity(e, vec3(at.x + fwd.x * 10.0f, at.y + fwd.y * 10.0f, at.z + 0.5f));
    notifyMsg("Blinked 10 m forward", "Рывок на 10 м вперёд");
}

static void addTime(int addHours, int addMinutes) {
    const int total = ((S.hour * 60 + S.minute + addHours * 60 + addMinutes) % 1440 + 1440) % 1440;
    applyGameTime(total / 60, total % 60, true);
}

static void launchVehicle() {
    Vehicle v = myVehicle();
    if (!existsEntity(v)) {
        notifyMsg("Get into a vehicle first", "Сначала сядьте в транспорт");
        return;
    }
    const Vector3 f = ENTITY::GET_ENTITY_FORWARD_VECTOR(v);
    ENTITY::SET_ENTITY_VELOCITY(v, vec3(f.x * 8.0f, f.y * 8.0f, 14.0f));
    notifyMsg("Vehicle launched", "Транспорт подброшен");
}

static void rollWindows(bool down) {
    Vehicle v = myVehicle();
    if (!existsEntity(v)) {
        notifyMsg("Get into a vehicle first", "Сначала сядьте в транспорт");
        return;
    }
    if (down) {
        VEHICLE::ROLL_DOWN_WINDOWS(v);
        notifyMsg("Windows rolled down", "Стёкла опущены");
    } else {
        for (int i = 0; i < 8; ++i) VEHICLE::ROLL_UP_WINDOW(v, i);
        notifyMsg("Windows rolled up", "Стёкла подняты");
    }
}

static void radioNext() {
    AUDIO::SKIP_RADIO_FORWARD();
    notifyMsg("Radio station skipped", "Радиостанция переключена");
}

static void explosionAhead() {
    Entity e = mover();
    if (!existsEntity(e)) return;
    const Vector3 at = ENTITY::GET_ENTITY_COORDS(e, FALSE);
    const Vector3 f = ENTITY::GET_ENTITY_FORWARD_VECTOR(e);
    FIRE::ADD_EXPLOSION(vec3(at.x + f.x * 8.0f, at.y + f.y * 8.0f, at.z + 0.5f), 2, 1.0f, TRUE, FALSE, 0.5f);
    notifyMsg("Explosion ahead", "Взрыв впереди");
}

// --- Saved locations --------------------------------------------------------
static void saveLocationSlot(int idx) {
    idx = clampi(idx, 0, 2);
    Entity e = mover();
    if (!existsEntity(e)) return;
    g_locSlots[idx].p = ENTITY::GET_ENTITY_COORDS(e, FALSE);
    g_locSlots[idx].valid = true;
    if (C.autoSave) saveConfig();
    notifyf2("Location %d saved", "Место %d сохранено", idx + 1);
}

static void teleportToSavedSlot(int idx) {
    idx = clampi(idx, 0, 2);
    if (!g_locSlots[idx].valid) {
        notifyf2("Location %d is empty", "Место %d не сохранено", idx + 1);
        return;
    }
    char en[40], ru[48];
    std::snprintf(en, sizeof(en), "saved location %d", idx + 1);
    std::snprintf(ru, sizeof(ru), "к сохранённому месту %d", idx + 1);
    startTeleportTo(g_locSlots[idx].p, en, ru, true);
}

static std::string locSlotName(int idx) {
    char b[32];
    if (g_language == 1) std::snprintf(b, sizeof(b), "Место %d", clampi(idx, 0, 2) + 1);
    else std::snprintf(b, sizeof(b), "Slot %d", clampi(idx, 0, 2) + 1);
    return b;
}

static std::string locSlotCoords(int idx) {
    idx = clampi(idx, 0, 2);
    if (!g_locSlots[idx].valid) return L("empty", "не сохранено");
    char b[64];
    std::snprintf(b, sizeof(b), "X %.0f  Y %.0f  Z %.0f", g_locSlots[idx].p.x, g_locSlots[idx].p.y, g_locSlots[idx].p.z);
    return b;
}

// --- Emergency reset ("panic button") ----------------------------------------
static void turnOffAllFeatures() {
    S.god = false;
    applyGod(false);
    S.semiGod = false;
    g_semiLastHealth = -1;
    S.fullFocus = false;
    S.infiniteStamina = false;
    if (S.noCops) { S.noCops = false; applyNoCops(false); }
    if (S.dumberCops) { S.dumberCops = false; applyDumberCops(false); }
    if (S.goodDeeds) { S.goodDeeds = false; applyGoodDeeds(false); }
    S.invisible = false;
    applyInvisible(false);
    S.noRagdoll = false;
    applyNoRagdoll(false);
    if (S.nightVision) { S.nightVision = false; applyNightVision(false, false); }
    if (S.thermalVision) { S.thermalVision = false; applyThermal(false, false); }
    S.superJump = false;
    g_jumpBoosted = false;
    if (S.drunkMode) setDrunkState(false);
    if (S.freezePosition) setFreezeState(false);
    if (S.runSpeed != 1.0f) {
        S.runSpeed = 1.0f;
        Ped p = me();
        if (existsEntity(p)) PED::SET_PED_MOVE_RATE_OVERRIDE(p, 1.0f);
    }
    if (S.regenIdx != 0) setRegen(0);
    if (S.maxHealthIdx != 0) { S.maxHealthIdx = 0; applyMaxHealth(false); }

    if (S.noclip) { S.noclip = false; stopNoclip(); }
    if (S.flyVehicle) { S.flyVehicle = false; stopFlyVehicle(); }

    if (S.vehicleGod) { S.vehicleGod = false; applyVehicleGod(false); }
    S.autoRepair = false;
    if (S.seatbelt) { S.seatbelt = false; applySeatbelt(false); }
    if (S.vehicleInvisible) { S.vehicleInvisible = false; tickVehicleInvisible(); }
    if (S.vehiclePower != 0) applyVehiclePower(0);
    if (S.autoDrive) setAutoDriveState(false);
    if (S.sirenStage != 0) {
        Vehicle v = myVehicle();
        if (existsEntity(v)) {
            VEHICLE::_0x1B9107B9A2DDFF65(v, FALSE);
            VEHICLE::SET_VEHICLE_HAS_MUTED_SIRENS(v, FALSE);
        }
        S.sirenStage = 0;
    }

    if (S.infiniteAmmo) { S.infiniteAmmo = false; applyInfiniteAmmo(false); }
    if (S.infiniteReserve) setInfiniteReserveState(false);
    if (S.noRecoil || S.noSpread) {
        S.noRecoil = false;
        S.noSpread = false;
        restoreWeaponStats(0xFu);
    }
    S.oneShot = false;
    S.explosiveAmmo = false;
    if (S.perfectAccuracy) { S.perfectAccuracy = false; applyPerfectAccuracy(false); }

    S.dumbPeople = false;
    if (S.npcReactionsOff) { S.npcReactionsOff = false; applyNpcReactions(false); }
    S.pedsFlee = false;
    S.noPeds = false;
    S.noTraffic = false;
    if (S.gravity != 0) applyGravity(0);
    if (S.timeScaleIdx != 2) applyTimeScale(2);
    if (S.freezeTime) { S.freezeTime = false; CLOCK::PAUSE_CLOCK(FALSE, FALSE); }
    if (S.keepWeather) { S.keepWeather = false; MISC::CLEAR_WEATHER_TYPE_PERSIST(); }
    if (S.rainIdx != 0) { S.rainIdx = 0; MISC::SET_RAIN(0.0f); }
    if (S.windIdx != 0) { S.windIdx = 0; MISC::SET_WIND_SPEED(0.0f); }
    if (S.windDirIdx != 0) { S.windDirIdx = 0; MISC::SET_WIND_DIRECTION(0.0f); }
    if (S.wavesIdx != 0) { S.wavesIdx = 0; MISC::WATER_OVERRIDE_SET_STRENGTH(0.0f); }
    S.cashMultiplier = false;
}

// ---------------------------------------------------------------------------
// Key bindings. Every action is unbound by default (vk = 0); the player assigns
// keys on Settings -> Keybinds. Stored in ViceCheats.ini as bind_<id>=<vk>.
// ---------------------------------------------------------------------------
struct BindEntry {
    const char* id;
    const char* en;
    const char* ru;
    bool toggle;
    int vk = 0;                       // 0 = not bound
    std::function<bool()> get;        // toggles: current state
    std::function<bool(bool)> set;    // toggles: set + apply; true -> generic "Label: ON/OFF" notice
    std::function<void()> run;        // actions
};

static std::vector<BindEntry> g_binds;
static bool g_bindsReady = false;
static int g_captureBind = -1;        // index of the bind waiting for a key, -1 = idle

static bool isBindableKey(int vk) {
    if (vk < 0x08 || vk > 0xFE) return false;       // mouse buttons, undefined codes
    if (vk >= 0xC3 && vk <= 0xDA) return false;     // virtual gamepad buttons (VK_GAMEPAD_*)
    if (vk == VK_F1) return false;                  // reserved for the menu
    return true;
}

static std::string vkName(int vk) {
    if (vk <= 0 || vk >= 256) return L("Not set", "Не задана");
    if (vk >= 'A' && vk <= 'Z') return std::string(1, static_cast<char>(vk));
    if (vk >= '0' && vk <= '9') return std::string(1, static_cast<char>(vk));
    if (vk >= VK_NUMPAD0 && vk <= VK_NUMPAD9) return "Num " + std::to_string(vk - VK_NUMPAD0);
    if (vk >= VK_F1 && vk <= VK_F24) return "F" + std::to_string(vk - VK_F1 + 1);
    struct Named { int key; const char* en; const char* ru; };
    static const Named kNames[] = {
        {VK_SPACE, "Space", "Пробел"}, {VK_RETURN, "Enter", "Enter"}, {VK_TAB, "Tab", "Tab"},
        {VK_BACK, "Backspace", "Backspace"}, {VK_INSERT, "Insert", "Insert"}, {VK_DELETE, "Delete", "Delete"},
        {VK_HOME, "Home", "Home"}, {VK_END, "End", "End"}, {VK_PRIOR, "Page Up", "Page Up"},
        {VK_NEXT, "Page Down", "Page Down"},
        {VK_UP, "Up", "Вверх"}, {VK_DOWN, "Down", "Вниз"}, {VK_LEFT, "Left", "Влево"}, {VK_RIGHT, "Right", "Вправо"},
        {VK_SHIFT, "Shift", "Shift"}, {VK_LSHIFT, "L-Shift", "Л-Shift"}, {VK_RSHIFT, "R-Shift", "П-Shift"},
        {VK_CONTROL, "Ctrl", "Ctrl"}, {VK_LCONTROL, "L-Ctrl", "Л-Ctrl"}, {VK_RCONTROL, "R-Ctrl", "П-Ctrl"},
        {VK_MENU, "Alt", "Alt"}, {VK_LMENU, "L-Alt", "Л-Alt"}, {VK_RMENU, "R-Alt", "П-Alt"},
        {VK_CAPITAL, "Caps Lock", "Caps Lock"}, {VK_NUMLOCK, "Num Lock", "Num Lock"},
        {VK_SCROLL, "Scroll Lock", "Scroll Lock"}, {VK_PAUSE, "Pause", "Pause"}, {VK_ESCAPE, "Esc", "Esc"},
        {VK_OEM_PLUS, "=", "="}, {VK_OEM_MINUS, "-", "-"}, {VK_OEM_COMMA, ",", ","}, {VK_OEM_PERIOD, ".", "."},
        {VK_OEM_1, ";", ";"}, {VK_OEM_2, "/", "/"}, {VK_OEM_3, "`", "`"}, {VK_OEM_4, "[", "["},
        {VK_OEM_5, "\\", "\\"}, {VK_OEM_6, "]", "]"}, {VK_OEM_7, "'", "'"},
        {VK_DIVIDE, "Num /", "Num /"}, {VK_MULTIPLY, "Num *", "Num *"}, {VK_SUBTRACT, "Num -", "Num -"},
        {VK_ADD, "Num +", "Num +"}, {VK_DECIMAL, "Num .", "Num ."},
        {VK_BROWSER_BACK, "Mouse Back", "Кнопка «Назад»"}, {VK_BROWSER_FORWARD, "Mouse Forward", "Кнопка «Вперёд»"},
        {VK_VOLUME_MUTE, "Mute", "Без звука"}, {VK_VOLUME_DOWN, "Vol -", "Громк. -"}, {VK_VOLUME_UP, "Vol +", "Громк. +"},
        {VK_MEDIA_NEXT_TRACK, "Next track", "След. трек"}, {VK_MEDIA_PREV_TRACK, "Prev track", "Пред. трек"},
        {VK_MEDIA_PLAY_PAUSE, "Play/Pause", "Пауза"},
    };
    for (const Named& n : kNames)
        if (n.key == vk) return g_language == 1 ? n.ru : n.en;
    // Fallback for exotic keys: the name Windows gives the key (cached per key).
    static std::string fallback[256];
    if (fallback[vk].empty()) {
        const UINT sc = MapVirtualKeyW(static_cast<UINT>(vk), MAPVK_VK_TO_VSC);
        wchar_t wb[64] = {};
        if (GetKeyNameTextW(static_cast<LONG>(sc << 16), wb, 64) > 0) {
            char mb[128] = {};
            const int n = WideCharToMultiByte(CP_UTF8, 0, wb, -1, mb, sizeof(mb), nullptr, nullptr);
            if (n > 1) fallback[vk] = mb;
        }
        if (fallback[vk].empty()) {
            char b[24];
            std::snprintf(b, sizeof(b), "VK 0x%02X", vk);
            fallback[vk] = b;
        }
    }
    return fallback[vk];
}

static void ensureBindsInitialized() {
    if (g_bindsReady) return;
    g_bindsReady = true;
    g_binds.clear();
    auto addToggle = [](const char* id, const char* en, const char* ru, std::function<bool()> get,
                        std::function<bool(bool)> set) {
        BindEntry b;
        b.id = id;
        b.en = en;
        b.ru = ru;
        b.toggle = true;
        b.get = std::move(get);
        b.set = std::move(set);
        g_binds.push_back(std::move(b));
    };
    auto addAction = [](const char* id, const char* en, const char* ru, std::function<void()> run) {
        BindEntry b;
        b.id = id;
        b.en = en;
        b.ru = ru;
        b.toggle = false;
        b.run = std::move(run);
        g_binds.push_back(std::move(b));
    };

    // --- Toggles ---
    addToggle("god", "God Mode", "Режим бога", [] { return S.god; },
              [](bool on) -> bool { S.god = on; applyGod(on); return true; });
    addToggle("semigod", "Semi God Mode", "Полу-режим бога", [] { return S.semiGod; },
              [](bool on) -> bool {
                  S.semiGod = on;
                  g_semiLastHealth = -1;
                  if (on && S.god)
                      notifyMsg("Semi God works while God Mode is off", "Полу-режим работает, когда режим бога выключен");
                  return true;
              });
    addToggle("focus", "Full Focus", "Полный фокус", [] { return S.fullFocus; },
              [](bool on) -> bool { S.fullFocus = on; applyFocus(on); return true; });
    addToggle("stamina", "Infinite Stamina", "Бесконечная выносливость", [] { return S.infiniteStamina; },
              [](bool on) -> bool { S.infiniteStamina = on; applyInfiniteStamina(on); return true; });
    addToggle("nocops", "No Cops", "Без полиции", [] { return S.noCops; },
              [](bool on) -> bool { S.noCops = on; applyNoCops(on); return true; });
    addToggle("dumbercops", "Dumber Cops", "Тупая полиция", [] { return S.dumberCops; },
              [](bool on) -> bool { S.dumberCops = on; applyDumberCops(on); return true; });
    addToggle("gooddeeds", "Always Good Deeds", "Всегда хорошие поступки", [] { return S.goodDeeds; },
              [](bool on) -> bool { S.goodDeeds = on; applyGoodDeeds(on); return true; });
    addToggle("invis", "Invisible", "Невидимость", [] { return S.invisible; },
              [](bool on) -> bool { S.invisible = on; applyInvisible(on); return true; });
    addToggle("noragdoll", "No Ragdoll", "Без рэгдолла", [] { return S.noRagdoll; },
              [](bool on) -> bool { S.noRagdoll = on; applyNoRagdoll(on); return true; });
    addToggle("superjump", "Super Jump", "Супер-прыжок", [] { return S.superJump; },
              [](bool on) -> bool { S.superJump = on; if (!on) g_jumpBoosted = false; return true; });
    addToggle("drunk", "Drunk Mode", "Пьяный режим", [] { return S.drunkMode; }, setDrunkState);
    addToggle("freeze", "Freeze Position", "Заморозить позицию", [] { return S.freezePosition; }, setFreezeState);
    addToggle("noclip", "Noclip", "Ноклип", [] { return S.noclip; }, setNoclipState);
    addToggle("vgod", "Vehicle God Mode", "Неуязвимый транспорт", [] { return S.vehicleGod; },
              [](bool on) -> bool { S.vehicleGod = on; applyVehicleGod(on); return true; });
    addToggle("autorepair", "Auto Repair", "Авторемонт", [] { return S.autoRepair; },
              [](bool on) -> bool { S.autoRepair = on; if (on) repairCurrentVehicle(true); return true; });
    addToggle("flyveh", "Fly Vehicle", "Полёт на транспорте", [] { return S.flyVehicle; }, setFlyVehicleState);
    addToggle("seatbelt", "Seatbelt", "Ремень безопасности", [] { return S.seatbelt; },
              [](bool on) -> bool { S.seatbelt = on; applySeatbelt(on); return true; });
    addToggle("vinvis", "Vehicle Invisible", "Невидимый транспорт", [] { return S.vehicleInvisible; },
              [](bool on) -> bool { S.vehicleInvisible = on; applyVehicleInvisible(on); return true; });
    addToggle("autodrive", "Auto Drive", "Автопилот", [] { return S.autoDrive; }, setAutoDriveState);
    addToggle("infammo", "Infinite Ammo", "Бесконечные патроны", [] { return S.infiniteAmmo; },
              [](bool on) -> bool { S.infiniteAmmo = on; applyInfiniteAmmo(on); return true; });
    addToggle("infreserve", "Infinite Reserve Ammo", "Бесконечный запас патронов", [] { return S.infiniteReserve; },
              setInfiniteReserveState);
    addToggle("norecoil", "No Recoil", "Без отдачи", [] { return S.noRecoil; }, setNoRecoilState);
    addToggle("nospread", "No Spread", "Без разброса", [] { return S.noSpread; }, setNoSpreadState);
    addToggle("explosive", "Explosive Ammo", "Взрывные патроны", [] { return S.explosiveAmmo; },
              [](bool on) -> bool { S.explosiveAmmo = on; return true; });
    addToggle("oneshot", "One Shot Kill", "Убийство с одного выстрела", [] { return S.oneShot; },
              [](bool on) -> bool { S.oneShot = on; return true; });
    addToggle("accuracy", "Perfect Accuracy", "Идеальная точность", [] { return S.perfectAccuracy; },
              [](bool on) -> bool { S.perfectAccuracy = on; applyPerfectAccuracy(on); return true; });
    addToggle("dumbpeople", "Dumb People", "Тупые NPC", [] { return S.dumbPeople; },
              [](bool on) -> bool { S.dumbPeople = on; return true; });
    addToggle("npcignore", "Disable NPC Reactions", "Отключить реакцию NPC", [] { return S.npcReactionsOff; },
              [](bool on) -> bool { S.npcReactionsOff = on; applyNpcReactions(on); return true; });
    addToggle("pedsflee", "Peds Flee", "NPC убегают", [] { return S.pedsFlee; },
              [](bool on) -> bool { S.pedsFlee = on; return true; });
    addToggle("nopeds", "No Pedestrians", "Без пешеходов", [] { return S.noPeds; },
              [](bool on) -> bool { S.noPeds = on; return true; });
    addToggle("notraffic", "No Traffic", "Без транспорта", [] { return S.noTraffic; },
              [](bool on) -> bool { S.noTraffic = on; return true; });
    addToggle("nightvision", "Night Vision", "Ночное зрение", [] { return S.nightVision; }, setNightVisionState);
    addToggle("thermal", "Thermal Vision", "Тепловизор", [] { return S.thermalVision; }, setThermalState);
    addToggle("lockweather", "Lock Weather", "Закрепить погоду", [] { return S.keepWeather; },
              [](bool on) -> bool {
                  S.keepWeather = on;
                  if (on) {
                      if (g_currentWeather.empty()) g_currentWeather = "sunny";
                      setWeatherName(g_currentWeather.c_str(), false);
                  }
                  return true;
              });
    addToggle("freezetime", "Freeze Time", "Заморозить время", [] { return S.freezeTime; },
              [](bool on) -> bool {
                  S.freezeTime = on;
                  if (on) {
                      applyGameTime(S.hour, S.minute, false);
                      CLOCK::PAUSE_CLOCK(TRUE, TRUE);
                  } else {
                      CLOCK::PAUSE_CLOCK(FALSE, FALSE);
                  }
                  return true;
              });
    addToggle("cashmult", "Cash Multiplier", "Множитель наличных", [] { return S.cashMultiplier; },
              [](bool on) -> bool { S.cashMultiplier = on; return true; });

    // --- Actions ---
    addAction("heal", "Heal Player", "Вылечить игрока", [] { healPlayer(); });
    addAction("repair", "Repair Vehicle", "Починить транспорт", [] { repairCurrentVehicle(false); });
    addAction("tpwaypoint", "Teleport to Waypoint", "Телепорт к точке маршрута", [] { startWaypointTeleport(); });
    addAction("tpprev", "Return to Previous Spot", "Вернуться на прошлое место", [] { returnToPreviousSpot(); });
    addAction("saveloc", "Save Location (selected slot)", "Сохранить место (выбранный слот)",
              [] { saveLocationSlot(g_slotSel); });
    addAction("goloc", "Teleport to Saved Location", "Телепорт к сохранённому месту",
              [] { teleportToSavedSlot(g_slotSel); });
    addAction("addcash", "Add $250,000", "Добавить $250,000", [] { giveCash(1); });
    addAction("cleararea", "Clear Area", "Очистить область", [] { clearAreaAround(); });
    addAction("boost", "Vehicle Boost", "Ускорение транспорта", [] { boostCurrentVehicle(); });
    addAction("flip", "Flip Vehicle", "Перевернуть транспорт", [] { flipCurrentVehicle(); });
    addAction("nearestcar", "Enter Nearest Vehicle", "Сесть в ближайший транспорт", [] { enterNearestVehicle(); });
    addAction("lightning", "Lightning Flash", "Вспышка молнии", [] {
        MISC::FORCE_LIGHTNING_FLASH();
        notifyMsg("Lightning flash", "Вспышка молнии");
    });
    addAction("blink", "Blink Forward (10 m)", "Рывок вперёд (10 м)", [] { blinkForward(); });
    addAction("clean", "Clean Player", "Очистить игрока", [] { cleanPlayer(); });
    addAction("refill", "Refill Ammo", "Пополнить патроны", [] { refillCurrentWeaponAmmo(); });
    addAction("drivewp", "Drive to Waypoint", "Ехать к точке маршрута", [] { driveToWaypoint(); });
    addAction("cleancar", "Clean Vehicle", "Очистить транспорт", [] { cleanVehicle(); });
    addAction("fixtyres", "Fix Tyres", "Починить шины", [] { fixVehicleTyres(); });
    addAction("stopcar", "Stop Vehicle", "Остановить транспорт", [] { stopVehicle(); });
    addAction("opendoors", "Open Vehicle Doors", "Открыть двери транспорта", [] { setVehicleDoors(true); });
    addAction("closedoors", "Close Vehicle Doors", "Закрыть двери транспорта", [] { setVehicleDoors(false); });
    addAction("winopen", "Roll Windows Down", "Опустить стёкла", [] { rollWindows(true); });
    addAction("winclose", "Roll Windows Up", "Поднять стёкла", [] { rollWindows(false); });
    addAction("radionext", "Next Radio Station", "Следующая радиостанция", [] { radioNext(); });
    addAction("launchcar", "Launch Vehicle", "Подбросить транспорт", [] { launchVehicle(); });
    addAction("siren", "Cycle Siren", "Переключить сирену", [] { setSirenStage((S.sirenStage + 1) % 3); });
    addAction("explode", "Explosion Ahead", "Взрыв впереди", [] { explosionAhead(); });
    addAction("panic", "Turn Everything Off", "Выключить всё", [] {
        turnOffAllFeatures();
        notifyMsg("All features turned off", "Все функции выключены");
    });

    // Apply keys read from ViceCheats.ini.
    for (BindEntry& b : g_binds) {
        for (const auto& kv : g_bindStore) {
            if (kv.first == b.id) {
                if (kv.second > 0 && kv.second < 256 && isBindableKey(kv.second)) b.vk = kv.second;
                break;
            }
        }
    }
}

static void prepareBindsForSave() {
    ensureBindsInitialized();
    g_bindStore.clear();
    for (const BindEntry& b : g_binds)
        if (b.vk > 0) g_bindStore.emplace_back(b.id, b.vk);
}

static void setBindVk(int idx, int vk) {
    ensureBindsInitialized();
    if (idx < 0 || idx >= static_cast<int>(g_binds.size())) return;
    g_binds[static_cast<size_t>(idx)].vk = (vk > 0 && isBindableKey(vk)) ? vk : 0;
    prepareBindsForSave();
    if (C.autoSave) saveConfig();
}

static void resetAllBinds() {
    ensureBindsInitialized();
    for (BindEntry& b : g_binds) b.vk = 0;
    prepareBindsForSave();
    if (C.autoSave) saveConfig();
}
