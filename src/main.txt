// ViceCheats - entry point.
// Built as ViceCheats.asi; loaded by ViceHook from the GTA VI mods folder.

#include "part1_core.hpp"
#include "part2_ui.hpp"

static void scriptMain() {
    while (true) {
        const ULONGLONG now = nowMs();
        ensureConfigLoaded();  // language and UI settings must be applied before pages are built
        updateMenu(now);
        tickAll();
        if (g_menuOpen && g_page) drawMenu(g_page);
        else drawHud();
        WAIT(0);
    }
}

// Called by ViceHook on reload / unload, on the script thread, without waiting allowed.
static void unloadHandler() {
    kbDetach();
    restoreAllForUnload();
    if (g_configLoaded && C.autoSave) saveConfig();
    logf("unloaded; game state restored");
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        g_self = hModule;
        DisableThreadLibraryCalls(hModule);
        loadViceHook();
        if (!g_vh) return TRUE;  // not loaded by ViceHook: stay inert
        if (!g_vhReady) {
            logf("required ViceHook exports missing: %s", g_missingExports.c_str());
            return TRUE;
        }
        if (!g_missingExports.empty()) logf("optional exports missing: %s", g_missingExports.c_str());
        const uint32_t hookVer = pGetHookVersion ? pGetHookVersion() : 0;
        const uint32_t gameVer = pGetGameVersion ? pGetGameVersion() : 0;
        logf("ViceCheats v%s loaded (ViceHook 0x%08X, game build 0x%08X)", kMenuVersion, hookVer, gameVer);
        if (pUnloadHandlerRegister) pUnloadHandlerRegister(hModule, unloadHandler);
        pScriptRegister(hModule, scriptMain);
    } else if (reason == DLL_PROCESS_DETACH) {
        if (g_vhReady && pScriptUnregister) pScriptUnregister(hModule);
    }
    return TRUE;
}
