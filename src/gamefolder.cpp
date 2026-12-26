// amd_fidelityfx_loader_xbox.dll: lets the game's own folder have a "mods" folder, whatever launcher runs the game.
//
// The game imports this DLL from its folder, so a launcher that runs the game's own DLLs loads it too. It
//   - starts mods\ViceHook.dll beside it, unless the launcher has loaded a ViceHook already;
//   - does what the game's own file does: passes the five FidelityFX calls on to the upscaler DLL beside it. So it can
//     simply replace that file. If the file was kept as amd_fidelityfx_loader_xbox_original.dll, the calls go there.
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

// Where the FidelityFX calls go. Two threads asking at once get the same answer.
HMODULE original() {
    static HMODULE volatile found;
    static bool volatile asked;
    if (!asked) found = loadBeside(L"amd_fidelityfx_loader_xbox_original.dll"), asked = true;
    return found;
}
HMODULE upscaler() {
    static HMODULE volatile found;
    if (!found) found = loadBeside(L"amd_fidelityfx_upscaler_xbox.dll");
    return found;
}

using Call = UINT(__cdecl*)(void*, void*, void*);
constexpr UINT kNoProvider = 4;  // FFX_API_RETURN_NO_PROVIDER
constexpr UINT64 kConfigureVersion = 7, kQueryVersions = 4;  // descriptions that name the effect they ask about at +0x10

UINT call(HMODULE m, const char* name, void* a, void* b, void* c) {
    const Call f = m ? reinterpret_cast<Call>(GetProcAddress(m, name)) : nullptr;
    return f ? f(a, b, c) : kNoProvider;
}

// Whether DESC is about upscaling, the only effect the game ships a DLL for. ASKS: the type that names another effect.
bool upscaling(const void* desc, UINT64 asks) {
    const UINT64* d = static_cast<const UINT64*>(desc);
    return d && ((d[0] == asks ? d[2] : d[0]) & 0xFF0000) == 0x10000;
}

}  // namespace

extern "C" {
__declspec(dllexport) UINT ffxCreateContext(void* context, void* desc, void* memory) {
    if (HMODULE m = original()) return call(m, "ffxCreateContext", context, desc, memory);
    return upscaling(desc, 0) ? call(upscaler(), "ffxCreateContext", context, desc, memory) : kNoProvider;
}
__declspec(dllexport) UINT ffxDestroyContext(void* context, void* memory) {
    HMODULE m = original();
    return call(m ? m : upscaler(), "ffxDestroyContext", context, memory, nullptr);
}
__declspec(dllexport) UINT ffxConfigure(void* context, void* desc) {
    if (HMODULE m = original()) return call(m, "ffxConfigure", context, desc, nullptr);
    return context || upscaling(desc, kConfigureVersion) ? call(upscaler(), "ffxConfigure", context, desc, nullptr) : kNoProvider;
}
__declspec(dllexport) UINT ffxQuery(void* context, void* desc) {
    if (HMODULE m = original()) return call(m, "ffxQuery", context, desc, nullptr);
    const UINT r = context || upscaling(desc, kQueryVersions) ? call(upscaler(), "ffxQuery", context, desc, nullptr) : kNoProvider;
    UINT64* d = static_cast<UINT64*>(desc);
    if (r && !context && d && d[0] == kQueryVersions) d[4] = 0;  // no versions, as the game's file answers
    return r;
}
__declspec(dllexport) UINT ffxDispatch(void* context, void* desc) {
    HMODULE m = original();
    return call(m ? m : upscaler(), "ffxDispatch", context, desc, nullptr);
}

BOOL WINAPI DllMain(HINSTANCE self, DWORD reason, void*) {
    if (reason != DLL_PROCESS_ATTACH) return TRUE;
    g_self = self;
    // Not from here: a DLL must not load others while it is being loaded itself
    if (HANDLE t = CreateThread(nullptr, 0, startMods, nullptr, 0, nullptr)) CloseHandle(t);
    return TRUE;
}
}
