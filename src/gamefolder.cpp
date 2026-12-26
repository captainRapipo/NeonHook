// amd_fidelityfx_loader_xbox.dll: lets the game's own folder have a "mods" folder, whatever launcher runs the game.
//
// The game imports this DLL from its folder, so a launcher that runs the game's own DLLs loads it too. It
//   - starts mods\ViceHook.dll beside it, unless the launcher has loaded a ViceHook already;
//   - passes the five FidelityFX calls on, unchanged, to the game's own file, kept beside it as
//     amd_fidelityfx_loader_xbox_original.dll. Without that file they go to the upscaler it would have called.
//
// Built without the C runtime, and against the same API sets as the game's file, because some launchers bind a game
// DLL's imports themselves and only know the ones the game uses.
#include <windows.h>

namespace {

HMODULE g_self;

// OUT = this DLL's folder, then NAME. False when it does not fit.
bool beside(const wchar_t* name, wchar_t (&out)[MAX_PATH]) {
    const DWORD n = GetModuleFileNameW(g_self, out, MAX_PATH);
    if (!n || n >= MAX_PATH) return false;
    DWORD at = n;
    while (at && out[at - 1] != L'\\' && out[at - 1] != L'/') at--;
    for (;; at++, name++) {
        if (at >= MAX_PATH) return false;
        out[at] = *name;
        if (!*name) return true;
    }
}

HMODULE loadBeside(const wchar_t* name) {
    wchar_t path[MAX_PATH];
    return beside(name, path) ? LoadLibraryExW(path, nullptr, LOAD_WITH_ALTERED_SEARCH_PATH) : nullptr;
}

DWORD WINAPI startMods(void*) {
    // The launchers' own switch for "no mods". Looked up here because the game does not import this function.
    using GetVariable = DWORD(WINAPI*)(const wchar_t*, wchar_t*, DWORD);
    const HMODULE kernel = GetModuleHandleW(L"kernel32.dll");
    const auto get = kernel ? reinterpret_cast<GetVariable>(GetProcAddress(kernel, "GetEnvironmentVariableW")) : nullptr;
    wchar_t off[4];
    if (get && get(L"LARP_NO_MODS", off, 4) == 1 && off[0] == L'1') return 0;
    if (!GetModuleHandleW(L"ViceHook.dll")) loadBeside(L"mods\\ViceHook.dll");
    return 0;
}

// The next DLL in line for the FidelityFX calls. Two threads asking at once get the same answer.
HMODULE next() {
    static HMODULE volatile found;
    if (!found) {
        HMODULE m = loadBeside(L"amd_fidelityfx_loader_xbox_original.dll");
        found = m ? m : loadBeside(L"amd_fidelityfx_upscaler_xbox.dll");
    }
    return found;
}

using Call = UINT(__cdecl*)(void*, void*, void*);
constexpr UINT kNoProvider = 4;  // FFX_API_RETURN_NO_PROVIDER

UINT pass(const char* name, void* a, void* b, void* c) {
    HMODULE m = next();
    const Call f = m ? reinterpret_cast<Call>(GetProcAddress(m, name)) : nullptr;
    return f ? f(a, b, c) : kNoProvider;
}

}  // namespace

extern "C" {
__declspec(dllexport) UINT ffxCreateContext(void* context, void* desc, void* memory) { return pass("ffxCreateContext", context, desc, memory); }
__declspec(dllexport) UINT ffxDestroyContext(void* context, void* memory) { return pass("ffxDestroyContext", context, memory, nullptr); }
__declspec(dllexport) UINT ffxConfigure(void* context, void* desc) { return pass("ffxConfigure", context, desc, nullptr); }
__declspec(dllexport) UINT ffxQuery(void* context, void* desc) { return pass("ffxQuery", context, desc, nullptr); }
__declspec(dllexport) UINT ffxDispatch(void* context, void* desc) { return pass("ffxDispatch", context, desc, nullptr); }

BOOL WINAPI DllMain(HINSTANCE self, DWORD reason, void*) {
    if (reason != DLL_PROCESS_ATTACH) return TRUE;
    g_self = self;
    // Not from here: a DLL must not load others while it is being loaded itself
    if (HANDLE t = CreateThread(nullptr, 0, startMods, nullptr, 0, nullptr)) CloseHandle(t);
    return TRUE;
}
}
