#include <windows.h>
#include "overlay.h"
#include "hooks.h"
#include "menu.h"
#include "log.h"

static HMODULE g_self = nullptr;
static HANDLE  g_thread = nullptr;

void RequestUnload() {
    Overlay::Shutdown();
    Hooks::Shutdown();
    if (g_thread) CloseHandle(g_thread);
    FreeLibraryAndExitThread(g_self, 0);
}

static DWORD WINAPI Main(LPVOID) {
    AryaLog("[arya] attached");
    GMenu.Init();
    while (!Overlay::Init()) Sleep(500);   // Overlay::Init بيعمل كل حاجة
    while (true) {
        // اللوب بيشتغل من الـ Present hook؛ هنا بس بنحدّث قائمة اللاعبين
        if (Lua::Ready()) {
            std::string s;
            if (Lua::Query("AryaPlayerList()", s)) {
                std::vector<std::pair<int, std::string>> v; size_t p = 0;
                while (p < s.size()) {
                    size_t e = s.find('\n', p); if (e == std::string::npos) e = s.size();
                    std::string ln = s.substr(p, e - p); p = e + 1;
                    size_t bar = ln.find('|');
                    if (bar != std::string::npos) v.push_back({ atoi(ln.substr(0,bar).c_str()), ln.substr(bar + 1) });
                }
                GMenu.SetPlayers(v);
            }
        }
        Sleep(700);
    }
    return 0;
}

BOOL APIENTRY DllMain(HMODULE h, DWORD r, LPVOID) {
    if (r == DLL_PROCESS_ATTACH) {
        g_self = h; DisableThreadLibraryCalls(h);
        g_thread = CreateThread(nullptr, 0, Main, nullptr, 0, nullptr);
    }
    return TRUE;
}