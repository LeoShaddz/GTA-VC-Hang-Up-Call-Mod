// HangUpCall - GTA Vice City 1.0: aperte F (teclado) ou Y (controle) para desligar.
#include <windows.h>
#include "core.h"

typedef void (__cdecl *ProcessFn)();
static uint8_t* const SPACE = (uint8_t*)0x821280;   // CTheScripts::ScriptSpace
static ProcessFn nextFn[3];

template<int N> static void __cdecl hook()
{
    hangup::apply(SPACE);      // reaplica sozinho apos novo jogo ou carregar save
    nextFn[N]();
}

static bool hookCall(uint32_t at, ProcessFn repl, ProcessFn& next)
{
    uint8_t* p = (uint8_t*)at;
    DWORD old;
    if (*p != 0xE8 || !VirtualProtect(p, 5, PAGE_EXECUTE_READWRITE, &old)) return false;
    int32_t rel; memcpy(&rel, p + 1, 4);
    next = (ProcessFn)(at + 5 + rel);                   // mantem hooks de outros mods
    rel = (int32_t)((uint32_t)repl - (at + 5));
    memcpy(p + 1, &rel, 4);
    VirtualProtect(p, 5, old, &old);
    FlushInstructionCache(GetCurrentProcess(), p, 5);
    return true;
}

BOOL WINAPI DllMain(HINSTANCE inst, DWORD reason, LPVOID)
{
    if (reason != DLL_PROCESS_ATTACH) return TRUE;
    DisableThreadLibraryCalls(inst);
    DWORD v = 0; SIZE_T got = 0;
    if (!ReadProcessMemory(GetCurrentProcess(), (LPCVOID)0x667BF0, &v, 4, &got) || v != 0x53E58955) {
        MessageBoxA(NULL, "HangUpCall: este mod so funciona no GTA Vice City 1.0.", "HangUpCall", MB_ICONWARNING);
        return TRUE;
    }
    hookCall(0x4A4501, hook<0>, nextFn[0]);
    hookCall(0x4A499D, hook<1>, nextFn[1]);
    hookCall(0x4A4F5C, hook<2>, nextFn[2]);
    return TRUE;
}
