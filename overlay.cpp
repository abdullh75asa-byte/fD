// overlay.cpp
#include "overlay.h"
#include "hooks.h"
#include "menu.h"
#include "features.h"
#include "theme.h"
#include "tex.h"
#include "lua.h"
#include "log.h"
#include "imgui.h"
#include "imgui_impl_dx11.h"
#include "imgui_impl_win32.h"
#include <d3d11.h>

static ID3D11Device* g_dev = nullptr;
static ID3D11DeviceContext* g_ctx = nullptr;
static IDXGISwapChain* g_sc = nullptr;
static ID3D11RenderTargetView* g_rtv = nullptr;
static HWND g_hwnd = nullptr;
static bool g_init = false;
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);

WNDPROC Overlay::OrigWndProc = nullptr;
HWND Overlay::Window() { return g_hwnd; }

static void RTV() {
    ID3D11Texture2D* back = nullptr;
    if (SUCCEEDED(g_sc->GetBuffer(0, IID_PPV_ARGS(&back))) && back) {
        g_dev->CreateRenderTargetView(back, nullptr, &g_rtv);
        back->Release();
    }
}

LRESULT CALLBACK Overlay::WndProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_KEYDOWN || m == WM_SYSKEYDOWN) {
        if (w == VK_INSERT) GMenu.Toggle();
        else if (w == VK_END) { extern void RequestUnload(); RequestUnload(); }
        else if (GMenu.Visible() || GMenu.KbActive()) GMenu.HandleKey((int)w);
    }
    if (GMenu.Visible() || GMenu.KbActive())
        ImGui_ImplWin32_WndProcHandler(h, m, w, l);
    return CallWindowProcA(OrigWndProc, h, m, w, l);
}

bool Overlay::Init() {
    // device/swapchain وهمي لاستخراج العنوان
    DXGI_SWAP_CHAIN_DESC sd{};
    sd.BufferCount = 1; sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow = GetForegroundWindow(); sd.SampleDesc.Count = 1;
    sd.Windowed = TRUE; sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    D3D_FEATURE_LEVEL fl; ID3D11Device* d = nullptr; ID3D11DeviceContext* c = nullptr;
    if (FAILED(D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0,
        nullptr, 0, D3D11_SDK_VERSION, &sd, &g_sc, &d, &fl, &c))) return false;
    g_dev = d; g_ctx = c;
    Hooks::Init((void*)g_sc);
    d->Release(); c->Release(); g_sc->Release();
    return true;
}

void Overlay::Render() {
    if (!g_init) {
        if (!g_dev || !g_sc) return;
        g_hwnd = GetForegroundWindow();
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO();
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
        Theme::Style();
        ImFontConfig fc; fc.OversampleH = 2;
        io.Fonts->AddFontFromFileTTF("C:\\Windows\\Fonts\\Montserrat-SemiBold.ttf", 13.f, &fc);
        if (io.Fonts->Fonts.empty()) io.Fonts->AddFontDefault();
        ImGui_ImplWin32_Init(g_hwnd);
        ImGui_ImplDX11_Init(g_dev, g_ctx);
        OrigWndProc = (WNDPROC)SetWindowLongPtrA(g_hwnd, GWLP_WNDPROC, (LONG_PTR)WndProc);
        Tex::Init(g_dev);
        RTV();
        g_init = true;
        Lua::Init();
        FeaturesInit();
    }

    if (!g_rtv) RTV();
    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();

    GMenu.Render();
    ImGui::GetIO().MouseDrawCursor = GMenu.Visible() || GMenu.KbActive();

    ImGui::Render();
    g_ctx->OMSetRenderTargets(1, &g_rtv, nullptr);
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
}

void Overlay::Shutdown() {
    if (!g_init) return;
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
    if (g_hwnd && OrigWndProc) SetWindowLongPtrA(g_hwnd, GWLP_WNDPROC, (LONG_PTR)OrigWndProc);
    Lua::Shutdown();
    g_init = false;
}