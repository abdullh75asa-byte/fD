// hooks.cpp
#include "hooks.h"
#include "overlay.h"
#include "log.h"
#include <windows.h>
#include <d3d11.h>
#include <dxgi.h>
#include <MinHook.h>

typedef HRESULT(__stdcall* tPresent)(IDXGISwapChain*, UINT, UINT);
typedef HRESULT(__stdcall* tResize)(IDXGISwapChain*, UINT, UINT, UINT, UINT);

static tPresent oPresent = nullptr;
static tResize  oResize = nullptr;
static bool g_ok = false;

static HRESULT __stdcall hkPresent(IDXGISwapChain* sc, UINT a, UINT b) {
    __try {
        static bool first = true;
        if (first) { first = false; Overlay::Init(); }
        Overlay::Render();
    }
    __except (EXCEPTION_EXECUTE_HANDLER) {}
    return oPresent(sc, a, b);
}
static HRESULT __stdcall hkResize(IDXGISwapChain* sc, UINT a, UINT b, UINT c, UINT d) {
    return oResize(sc, a, b, c, d);
}

bool Hooks::Init(void* swapChain) {
    void** vt = *(void***)swapChain;
    if (MH_Initialize() != MH_OK && MH_Initialize() != MH_ERROR_ALREADY_INITIALIZED) return false;
    MH_CreateHook(vt[8], &hkPresent, (void**)&oPresent);
    MH_CreateHook(vt[13], &hkResize, (void**)&oResize);
    g_ok = MH_EnableHook(MH_ALL_HOOKS) == MH_OK;
    return g_ok;
}

void Hooks::Shutdown() { if (g_ok) MH_DisableHook(MH_ALL_HOOKS); }