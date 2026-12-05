#include "lua.h"
#include "log.h"
#include <windows.h>
#include <psapi.h>
#include <MinHook.h>
#include <atomic>
#include <deque>
#include <mutex>
#include <map>
#include <vector>
#include <string>
#include <fstream>
#include <cstring>
#include <cstdio>

typedef void* lua_State;
typedef int (*t_loadbuffer)(lua_State*, const char*, size_t, const char*);
typedef int (*t_pcall)(lua_State*, int, int, int);
typedef int (*t_pcallk)(lua_State*, int, int, int, intptr_t, void*);
typedef lua_State* (*t_newthread)(lua_State*);
typedef int (*t_pushthread)(lua_State*);
typedef const char* (*t_tolstring)(lua_State*, int, size_t*);
typedef void (*t_settop)(lua_State*, int);
typedef int (*t_gettop)(lua_State*);
typedef int (*t_checkstack)(lua_State*, int);
typedef int (*t_getglobal)(lua_State*, const char*);
typedef int (*t_type)(lua_State*, int);
typedef int (*t_getfield)(lua_State*, int, const char*);
typedef void (*t_setfield)(lua_State*, int, const char*);
typedef const char* (*t_setupvalue)(lua_State*, int, int);
typedef int (*t_getstack)(lua_State*, int, void*);
typedef int (*t_getinfo)(lua_State*, const char*, void*);
typedef const char* (*t_getupvalue)(lua_State*, int, int);
typedef void (*t_pushcfunction)(lua_State*, int (*)(lua_State*));
typedef void (*t_pushstring)(lua_State*, const char*);
typedef void (*t_pushboolean)(lua_State*, int);
typedef int  (*t_lref)(lua_State*, int);
typedef int  (*t_lunref)(lua_State*, int, int);
typedef void (*t_rawgeti)(lua_State*, int, intptr_t);

struct lua_DebugX {
    int event; const char* name; const char* namewhat; const char* what;
    const char* source; size_t srclen; int currentline, linedefined, lastlinedefined;
    unsigned char nups, nparams; char isvararg, istailcall;
    unsigned short ftransfer, ntransfer; char short_src[60]; void* i_ci;
};

std::function<void(const std::string&, int)> Lua::OnNotify;
std::function<void(const std::string&, const std::string&)> Lua::OnKbOpen;
std::function<bool(bool&, std::string&)> Lua::OnKbPoll;
std::function<void()> Lua::OnKbClose;
std::function<void(const std::string&)> Lua::OnEsp;
std::function<void(const std::string&)> Lua::OnKeybinds;
std::string Lua::Key;

namespace {
    t_loadbuffer p_loadbuffer; t_pcall p_pcall; t_pcallk p_pcallk;
    t_newthread p_newthread; t_pushthread p_pushthread; t_tolstring p_tolstring;
    t_settop p_settop; t_gettop p_gettop; t_checkstack p_checkstack;
    t_getglobal p_getglobal; t_type p_type; t_getfield p_getfield;
    t_setfield p_setfield; t_setupvalue p_setupvalue; t_getstack p_getstack;
    t_getinfo p_getinfo; t_getupvalue p_getupvalue;
    t_pushcfunction p_pushcfunction; t_pushstring p_pushstring;
    t_pushboolean p_pushboolean;
    t_lref p_lref; t_lunref p_lunref; t_rawgeti p_rawgeti;

    t_pcall o_pcall; t_pcallk o_pcallk;

    std::atomic<lua_State*> g_main{ nullptr };
    std::atomic<bool> g_hooked{ false }, g_ready{ false }, g_run{ false };
    std::atomic<int> g_depth{ 0 };
    HANDLE g_worker = nullptr;
    char g_status[192] = "init...";

    struct Job { std::string code; int envRef = -1; };
    std::mutex g_qmx, g_omx, g_rmx;
    std::deque<Job> g_queue;
    std::map<std::string, int> g_resEnv;
    std::string g_out;
    ULONGLONG g_lastCap = 0;

    static const int REG = -1001000;   // LUA_REGISTRYINDEX (5.4)

    void PushErr(const char* e) { std::lock_guard<std::mutex> lk(g_omx); g_out += "\n"; g_out += e; }

    bool Plausible(void* p) {
        if (!p || (uintptr_t)p < 0x10000 || ((uintptr_t)p & 7)) return false;
        __try {
            uint8_t tt = *(uint8_t*)((uintptr_t)p + 8);
            if (tt != 8 && tt != 9) return false;
            int n = p_gettop((lua_State*)p);
            return n >= 0 && n < 5000;
        }
        __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
    }

    bool BuildEnv(lua_State* L) {
        if (!p_getstack || !p_getinfo || !p_getupvalue || !p_getglobal) return false;
        int base = p_gettop(L);
        lua_DebugX ar{};
        for (int lvl = 0; lvl < 20; ++lvl) {
            if (!p_getstack(L, lvl, &ar)) break;
            if (!p_getinfo(L, "f", &ar)) continue;
            for (int uv = 1; uv <= 4; ++uv) {
                if (!p_getupvalue(L, -1, uv)) break;
                if (p_type(L, -1) == 5) {
                    p_getfield(L, -1, "PlayerPedId");
                    if (p_type(L, -1) != 6) { p_settop(L, p_gettop(L) - 1); continue; }
                    p_settop(L, p_gettop(L) - 1);
                    p_getglobal(L, "_G");
                    p_getupvalue(L, -3, uv);
                    if (p_type(L, -1) == 5) p_setfield(L, -2, "_aryaEnv");
                    else p_settop(L, p_gettop(L) - 1);
                    p_settop(L, base);
                    return true;
                }
                p_settop(L, p_gettop(L) - 1);
            }
            p_settop(L, p_gettop(L) - 1);
        }
        p_settop(L, base);
        return false;
    }

    std::string ResFromSource(const char* src) {
        if (!src || src[0] != '@') return {};
        const char* p = src + 1;
        const char* s = strchr(p, '/');
        if (!s) return {};
        std::string r(p, s - p);
        if (r == "citizen" || r == "_arya" || r.empty()) return {};
        return r;
    }

    // يلتقط env الريسورس من debug source ويخزنه كـ registry ref
    void CaptureResEnv(lua_State* L) {
        if (!p_lref || !p_rawgeti) return;
        ULONGLONG now = GetTickCount64();
        if (now - g_lastCap < 40) return;
        g_lastCap = now;

        int base = p_gettop(L);
        lua_DebugX ar{};
        for (int lvl = 0; lvl < 8; ++lvl) {
            if (!p_getstack(L, lvl, &ar)) break;
            if (!p_getinfo(L, "Sf", &ar)) continue;
            std::string res = ResFromSource(ar.source);
            if (res.empty()) { p_settop(L, base); continue; }
            {
                std::lock_guard<std::mutex> lk(g_rmx);
                if (g_resEnv.count(res)) { p_settop(L, base); continue; }
            }
            bool found = false;
            for (int uv = 1; uv <= 5 && !found; ++uv) {
                if (!p_getupvalue(L, -1, uv)) break;
                if (p_type(L, -1) == 5) {
                    p_getfield(L, -1, "PlayerPedId");
                    bool ok = p_type(L, -1) == 6;
                    p_settop(L, p_gettop(L) - 1);
                    if (ok) {
                        int ref = p_lref(L, REG);
                        std::lock_guard<std::mutex> lk(g_rmx);
                        g_resEnv[res] = ref;
                        found = true;
                        AryaLog("env captured: %s", res.c_str());
                    }
                }
                p_settop(L, p_gettop(L) - 1);
            }
            p_settop(L, base);
            if (found) return;
        }
        p_settop(L, base);
    }

    // ---------- C callbacks ----------
    int cf_notify(lua_State* L) {
        const char* m = p_tolstring(L, 1, nullptr);
        if (!m || !Lua::OnNotify) return 0;
        const char* t = p_tolstring(L, 2, nullptr);
        int s = 1;
        if (t) { if (!strcmp(t, "error")) s = 2; else if (!strcmp(t, "info")) s = 3; }
        Lua::OnNotify(m, s);
        return 0;
    }
    int cf_kb_open(lua_State* L) {
        const char* p = p_tolstring(L, 1, nullptr);
        const char* t = p_tolstring(L, 2, nullptr);
        if (Lua::OnKbOpen) Lua::OnKbOpen(p ? p : "", t ? t : "");
        return 0;
    }
    int cf_kb_poll(lua_State* L) {
        bool done = false; std::string txt;
        if (Lua::OnKbPoll) Lua::OnKbPoll(done, txt);
        p_pushboolean(L, done ? 1 : 0);
        p_pushstring(L, txt.c_str());
        return 2;
    }
    int cf_kb_close(lua_State*) { if (Lua::OnKbClose) Lua::OnKbClose(); return 0; }
    int cf_esp(lua_State* L) {
        const char* j = p_tolstring(L, 1, nullptr);
        if (j && Lua::OnEsp) Lua::OnEsp(j);
        return 0;
    }
    int cf_keybinds(lua_State* L) {
        const char* j = p_tolstring(L, 1, nullptr);
        if (j && Lua::OnKeybinds) Lua::OnKeybinds(j);
        return 0;
    }
    int cf_web(lua_State* L);
    int cf_key(lua_State* L) { p_pushstring(L, Lua::Key.c_str()); return 1; }
    int cf_clip(lua_State* L) {
        std::string s;
        if (OpenClipboard(nullptr)) {
            if (HANDLE h = GetClipboardData(CF_TEXT)) if (char* p = (char*)GlobalLock(h)) {
                s = p; GlobalUnlock(h);
            }
            CloseClipboard();
        }
        p_pushstring(L, s.c_str());
        return 1;
    }
    int cf_cfg_save(lua_State* L) {
        const char* s = p_tolstring(L, 1, nullptr);
        if (s) {
            std::ofstream f("arya.cfg", std::ios::binary | std::ios::trunc);
            f.write(s, (std::streamsize)strlen(s));
        }
        return 0;
    }
    int cf_cfg_load(lua_State* L) {
        std::ifstream f("arya.cfg", std::ios::binary);
        std::string s((std::istreambuf_iterator<char>(f)),
            std::istreambuf_iterator<char>());
        p_pushstring(L, s.c_str());
        return 1;
    }
    int cf_run_in(lua_State* L) {
        const char* res = p_tolstring(L, 1, nullptr);
        const char* code = p_tolstring(L, 2, nullptr);
        if (code) Lua::ExecIn(res ? res : "any", code);
        return 0;
    }
    int cf_res_known(lua_State* L) {
        const char* r = p_tolstring(L, 1, nullptr);
        bool ok = false;
        if (r) { std::lock_guard<std::mutex> lk(g_rmx); ok = g_resEnv.count(r) != 0; }
        p_pushboolean(L, ok ? 1 : 0);
        return 1;
    }

    // ---------- Prelude ----------
    const char* Prelude = R"LUA(
local A = _aryaEnv
A.__notify    = __arya_notify
A.__kb_open   = __arya_kb_open
A.__kb_poll   = __arya_kb_poll
A.__kb_close  = __arya_kb_close
A.__esp       = __arya_esp
A.__kbs       = __arya_kbs
A.__web       = __arya_web
A.__key       = __arya_key
A.__clip      = __arya_clip
A.__cfg_save  = __arya_cfg_save
A.__cfg_load  = __arya_cfg_load
A.__run_in    = __arya_run_in
A.__res_known = __arya_res_known

function A.sendNotification(m, s) A.__notify(tostring(m or ""), s or 1) end
function A.MachoInjectResourceRaw(res, code) A.__run_in(res or "any", code) end
function A.MachoInjectResource2(_, res, code)  A.__run_in(res or "any", code) end
function A.MachoInjectThread(_, res, file, code) A.__run_in(res or "any", code) end
function A.MachoResourceInjectable(r) return r == "any" or A.__res_known(r) end
function A.MachoWebRequest(u) return A.__web(u) end
function A.MachoAuthenticationKey() return A.__key() end
function A.MachoGetClipboardText() return A.__clip() end
function A.MachoResourceStop(n) StopResource(n) end
function A.MachoResourceStart(n) StartResource(n) end
function A.MachoCreateDui() return {} end
function A.MachoShowDui() end
function A.MachoDestroyDui() end
function A.MachoLockLogger() end

function A.MachoAddTriggerServerEventCallback(cb)
    if _G.__tseHooked then return end
    _G.__tseHooked = true
    local orig = TriggerServerEvent
    TriggerServerEvent = function(name, ...)
        local block = cb and cb(name)
        if block then return end
        return orig(name, ...)
    end
end

-- تحويل الـ native hash لاسم، ثم لف الدالة
A.__nativeNames = {
    [0x837765A25378F0BB] = "GetGameplayCamRot",
    [0x14D6F5678D8F1B37] = "GetGameplayCamCoord",
    [0xD5037BA82E12416F] = "GetEntitySpeed",
    [0x47E4E977581C5B55] = "IsPedRagdoll",
    [0x9DE327631295B4C2] = "IsPedSwimming",
    [0xC024869A53992F34] = "IsPedSwimmingUnderWater",
    [0x7DCE8BDA0F1C1200] = "IsPedInParachuteFreeFall",
    [0x3317DEDB88C95038] = "IsPedDeadOrDying",
    [0x79CFD9827CC979B6] = "GetPedParachuteState",
    [0x2107BA504071A6BB] = "GetInteriorFromEntity",
    [0x991251AFC3981F84] = "IsCutsceneActive",
    [0x1DD55701034110E5] = "GetEntityHeightAboveGround",
    [0x53E8CB4F48BFE623] = "IsPedClimbing",
    [0xCEDABC5900A0BF97] = "IsPedJumping",
    [0x433DDFFE2044B636] = "IsPedJumpingOutOfVehicle",
    [0x530944F6F4B8A214] = "IsPedStopped",
    [0xB16FCE9DDC7BA182] = "IsScreenFadedOut",
    [0xC6D3D26810C8E0F9] = "IsFollowPedCamActive",
    [0x8D4D46230B2C353A] = "GetFollowPedCamViewMode",
    [0xB15162CB5826E9E8] = "IsCinematicCamRendering",
    [0x4757F00BC6323CFE] = "SetPlayerMeleeWeaponDamageModifier",
    [0xA50E117CDDF82F0C] = "SetPlayerVehicleDamageModifier",
    [0x4A3DC7ECCC321032] = "SetWeaponDamageModifier",
    [0x6DB47AA77FD94E09] = "SetRunSprintMultiplierForPlayer",
    [0x57FFF03E423A4C0B] = "SetSuperJumpThisFrame",
    [0x8DECB02F88F428BC] = "HasPedGotWeapon",
    [0x1F0B79228E461EC9] = "IsEntityPlayingAnim",
    [0x9F47B058362C84B5] = "GetEntityModel"
}

function A.MachoHookNative(hash, fn)
    local n = A.__nativeNames[hash]
    if not n then return end
    local orig = _G[n]
    if type(orig) ~= "function" then return end
    _G[n] = function(...)
        local a, b = fn(...)
        if a then return orig(...) end
        return b
    end
end

function A.MachoWorldToScreen(x, y, z)
    local a, b = GetScreenCoordFromWorldCoord(x, y, z)
    if not a then return nil, nil end
    return b.x, b.y
end

function A.kbinput(prompt)
    A.__kb_open(prompt or "Input", "")
    local res = nil
    while true do
        local done, txt = A.__kb_poll()
        if done then res = txt break end
        Citizen.Wait(0)
    end
    A.__kb_close()
    return res
end
)LUA";

    int RunInner(lua_State* L, const char* code, size_t len) {
        __try {
            int base = p_gettop(L);
            if (p_checkstack && !p_checkstack(L, 48)) return -1;
            lua_State* C = p_newthread(L);
            if (!C) { p_settop(L, base); return -2; }
            if (p_loadbuffer(C, code, len, "=arya") != 0) {
                const char* e = p_tolstring(C, -1, nullptr);
                if (e) { AryaLog("lua load: %s", e); PushErr(e); }
                p_settop(L, base); return -3;
            }
            p_getglobal(C, "_aryaEnv");
            if (p_type(C, -1) != 5) { p_settop(L, base); return -4; }
            p_setupvalue(C, -2, 1);
            int r = p_pcall(C, 0, 0, 0);
            if (r != 0) {
                const char* e = p_tolstring(C, -1, nullptr);
                if (e) { AryaLog("lua err: %s", e); PushErr(e); }
            }
            p_settop(L, base);
            return r;
        }
        __except (EXCEPTION_EXECUTE_HANDLER) { return -9; }
    }

    int RunInnerIn(lua_State* L, const char* code, size_t len, int envRef) {
        __try {
            int base = p_gettop(L);
            if (p_checkstack && !p_checkstack(L, 48)) return -1;
            lua_State* C = p_newthread(L);
            if (!C) { p_settop(L, base); return -2; }
            if (p_loadbuffer(C, code, len, "=arya") != 0) {
                const char* e = p_tolstring(C, -1, nullptr);
                if (e) { AryaLog("lua load: %s", e); PushErr(e); }
                p_settop(L, base); return -3;
            }
            if (envRef >= 0) p_rawgeti(C, REG, envRef);
            else p_getglobal(C, "_aryaEnv");
            if (p_type(C, -1) != 5) { p_settop(L, base); return -4; }
            p_setupvalue(C, -2, 1);
            int r = p_pcall(C, 0, 0, 0);
            if (r != 0) {
                const char* e = p_tolstring(C, -1, nullptr);
                if (e) { AryaLog("lua err: %s", e); PushErr(e); }
            }
            p_settop(L, base);
            return r;
        }
        __except (EXCEPTION_EXECUTE_HANDLER) { return -9; }
    }

    bool RunPrelude(lua_State* L) {
        if (RunInner(L, Prelude, strlen(Prelude)) != 0) return false;
        int top = p_gettop(L);
        p_getglobal(L, "_aryaEnv");
        if (p_type(L, -1) != 5) { p_settop(L, top); return false; }
        struct { const char* n; int (*f)(lua_State*); } fns[] = {
            {"__arya_notify", cf_notify}, {"__arya_kb_open", cf_kb_open},
            {"__arya_kb_poll", cf_kb_poll}, {"__arya_kb_close", cf_kb_close},
            {"__arya_esp", cf_esp}, {"__arya_kbs", cf_keybinds},
            {"__arya_web", cf_web}, {"__arya_key", cf_key},
            {"__arya_clip", cf_clip},
            {"__arya_cfg_save", cf_cfg_save}, {"__arya_cfg_load", cf_cfg_load},
            {"__arya_run_in", cf_run_in}, {"__arya_res_known", cf_res_known}
        };
        for (auto& fn : fns) { p_pushcfunction(L, fn.f); p_setfield(L, -2, fn.n); }
        p_settop(L, top);
        return true;
    }

    void Enter(lua_State* L) {
        if (g_ready.load(std::memory_order_relaxed)) return;
        if (!Plausible(L)) return;
        if (p_pushthread) {
            int isMain = p_pushthread(L);
            p_settop(L, p_gettop(L) - 1);
            if (!isMain) return;
        }
        if (!BuildEnv(L)) return;
        if (!RunPrelude(L)) return;
        g_main = L;
        g_ready = true;
        snprintf(g_status, sizeof g_status, "lua: ready");
        AryaLog("lua: env adopted");
    }

    int hk_pcallk(lua_State* L, int na, int nr, int msgh, intptr_t c, void* k) {
        if (g_depth.fetch_add(1) == 0) { Enter(L); CaptureResEnv(L); }
        int r = o_pcallk(L, na, nr, msgh, c, k);
        g_depth.fetch_sub(1);
        return r;
    }
    int hk_pcall(lua_State* L, int na, int nr, int msgh) {
        if (g_depth.fetch_add(1) == 0) { Enter(L); CaptureResEnv(L); }
        int r = o_pcall(L, na, nr, msgh);
        g_depth.fetch_sub(1);
        return r;
    }

    DWORD WINAPI Worker(LPVOID) {
        while (g_run.load()) {
            Job job; bool has = false;
            {
                std::lock_guard<std::mutex> lk(g_qmx);
                if (!g_queue.empty()) { job = std::move(g_queue.front()); g_queue.pop_front(); has = true; }
            }
            if (has) {
                lua_State* L = g_main.load();
                if (L && g_ready.load())
                    RunInnerIn(L, job.code.c_str(), job.code.size(), job.envRef);
                Sleep(2);
                continue;
            }
            Sleep(6);
        }
        return 0;
    }
}

int cf_web(lua_State* L) {
    const char* url = p_tolstring(L, 1, nullptr);
    std::string body;
    if (url) {
        std::wstring w(url, url + strlen(url));
        HINTERNET s = WinHttpOpen(L"arya", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
            WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
        if (s) {
            URL_COMPONENTS uc{ sizeof uc };
            wchar_t host[256]{}, path[2048]{};
            uc.lpszHostName = host; uc.dwHostNameLength = 255;
            uc.lpszUrlPath = path; uc.dwUrlPathLength = 2047;
            if (WinHttpCrackUrl(w.c_str(), 0, 0, &uc)) {
                HINTERNET c = WinHttpConnect(s, host, uc.nPort, 0);
                if (c) {
                    HINTERNET r = WinHttpOpenRequest(c, L"GET", path, nullptr,
                        WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
                        uc.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0);
                    if (r) {
                        if (WinHttpSendRequest(r, WINHTTP_NO_ADDITIONAL_HEADERS, 0,
                            WINHTTP_NO_REQUEST_DATA, 0, 0, 0) && WinHttpReceiveResponse(r, nullptr)) {
                            DWORD av = 0, got = 0; char buf[4096];
                            do {
                                av = 0;
                                if (!WinHttpQueryDataAvailable(r, &av) || !av) break;
                                DWORD rd = av > sizeof buf ? sizeof buf : av;
                                if (!WinHttpReadData(r, buf, rd, &got)) break;
                                body.append(buf, got);
                            } while (av > 0);
                        }
                        WinHttpCloseHandle(r);
                    }
                    WinHttpCloseHandle(c);
                }
            }
            WinHttpCloseHandle(s);
        }
    }
    p_pushstring(L, body.c_str());
    return 1;
}

bool Lua::Init() {
    std::ifstream f("key.txt");
    if (f) { std::getline(f, Key); if (!Key.empty() && Key.back() == '\r') Key.pop_back(); }

    std::vector<HMODULE> mods(1024); DWORD need = 0;
    if (!EnumProcessModules(GetCurrentProcess(), mods.data(),
        (DWORD)(mods.size() * sizeof(HMODULE)), &need)) {
        strcpy_s(g_status, "lua: enum failed"); return false;
    }
    mods.resize(need / sizeof(HMODULE));

    HMODULE lua = nullptr;
    for (HMODULE m : mods) {
        char n[MAX_PATH]{};
        if (!GetModuleBaseNameA(GetCurrentProcess(), m, n, MAX_PATH)) continue;
        if (!strstr(n, "lua")) continue;
        p_loadbuffer = (t_loadbuffer)GetProcAddress(m, "luaL_loadbuffer");
        p_newthread = (t_newthread)GetProcAddress(m, "lua_newthread");
        p_pushthread = (t_pushthread)GetProcAddress(m, "lua_pushthread");
        p_pcallk = (t_pcallk)GetProcAddress(m, "lua_pcallk");
        p_pcall = (t_pcall)GetProcAddress(m, "lua_pcall");
        if (!p_loadbuffer || !p_newthread || (!p_pcall && !p_pcallk)) continue;
        p_tolstring = (t_tolstring)GetProcAddress(m, "lua_tolstring");
        p_settop = (t_settop)GetProcAddress(m, "lua_settop");
        p_gettop = (t_gettop)GetProcAddress(m, "lua_gettop");
        p_checkstack = (t_checkstack)GetProcAddress(m, "lua_checkstack");
        p_getglobal = (t_getglobal)GetProcAddress(m, "lua_getglobal");
        p_type = (t_type)GetProcAddress(m, "lua_type");
        p_getfield = (t_getfield)GetProcAddress(m, "lua_getfield");
        p_setfield = (t_setfield)GetProcAddress(m, "lua_setfield");
        p_setupvalue = (t_setupvalue)GetProcAddress(m, "lua_setupvalue");
        p_getstack = (t_getstack)GetProcAddress(m, "lua_getstack");
        p_getinfo = (t_getinfo)GetProcAddress(m, "lua_getinfo");
        p_getupvalue = (t_getupvalue)GetProcAddress(m, "lua_getupvalue");
        p_pushcfunction = (t_pushcfunction)GetProcAddress(m, "lua_pushcfunction");
        p_pushstring = (t_pushstring)GetProcAddress(m, "lua_pushstring");
        p_pushboolean = (t_pushboolean)GetProcAddress(m, "lua_pushboolean");
        p_lref = (t_lref)GetProcAddress(m, "luaL_ref");
        p_lunref = (t_lunref)GetProcAddress(m, "luaL_unref");
        p_rawgeti = (t_rawgeti)GetProcAddress(m, "lua_rawgeti");
        if (p_settop && p_gettop && p_getfield && p_getglobal && p_getupvalue &&
            p_pushcfunction && p_lref && p_rawgeti) {
            lua = m; break;
        }
    }
    if (!lua) { strcpy_s(g_status, "lua: NOT FOUND"); return false; }

    if (MH_Initialize() != MH_OK && MH_Initialize() != MH_ERROR_ALREADY_INITIALIZED) {
        strcpy_s(g_status, "lua: minhook fail"); return false;
    }
    if (p_pcallk) MH_CreateHook(p_pcallk, &hk_pcallk, (void**)&o_pcallk);
    if (!o_pcallk && p_pcall) MH_CreateHook(p_pcall, &hk_pcall, (void**)&o_pcall);
    if (!o_pcallk && !o_pcall) { strcpy_s(g_status, "lua: hook fail"); return false; }
    MH_EnableHook(MH_ALL_HOOKS);

    g_hooked = true; g_run = true;
    g_worker = CreateThread(nullptr, 0, Worker, nullptr, 0, nullptr);
    strcpy_s(g_status, "lua: hooked, waiting");
    return true;
}

void Lua::Shutdown() {
    g_ready = false; g_run = false;
    if (g_worker) { WaitForSingleObject(g_worker, 800); CloseHandle(g_worker); g_worker = nullptr; }
    ClearEnvs();
    g_main = nullptr;
    if (g_hooked.exchange(false)) MH_DisableHook(MH_ALL_HOOKS);
}

bool Lua::Ready() { return g_ready.load() && g_hooked.load(); }
const char* Lua::Status() { return g_status; }

int Lua::EnvCount() { std::lock_guard<std::mutex> lk(g_rmx); return (int)g_resEnv.size(); }

void Lua::ClearEnvs() {
    lua_State* L = g_main.load();
    std::lock_guard<std::mutex> lk(g_rmx);
    if (L && p_lunref) for (auto& kv : g_resEnv) p_lunref(L, REG, kv.second);
    g_resEnv.clear();
}

bool Lua::ExecRaw(const std::string& code) {
    if (!g_hooked.load()) return false;
    std::lock_guard<std::mutex> lk(g_qmx);
    if (g_queue.size() > 128) g_queue.pop_front();
    g_queue.push_back({ code, -1 });
    return true;
}

bool Lua::ExecIn(const std::string& res, const std::string& code) {
    if (!g_hooked.load()) return false;
    Job j;
    j.code = "Citizen.CreateThread(function()\n" + code + "\nend)";
    if (!res.empty() && res != "any") {
        std::lock_guard<std::mutex> lk(g_rmx);
        auto it = g_resEnv.find(res);
        if (it != g_resEnv.end()) j.envRef = it->second;
    }
    std::lock_guard<std::mutex> lk(g_qmx);
    if (g_queue.size() > 128) g_queue.pop_front();
    g_queue.push_back(std::move(j));
    return true;
}

bool Lua::Exec(const std::string& code) {
    return ExecRaw("Citizen.CreateThread(function()\n" + code + "\nend)");
}

void Lua::Set(const char* f, bool v) { if (f) ExecRaw(std::string(f) + (v ? " = true" : " = false")); }
void Lua::SetNum(const char* f, float v) {
    if (!f) return;
    char b[96]; snprintf(b, sizeof b, "%s = %.3f", f, v); ExecRaw(b);
}

bool Lua::Query(const std::string& expr, std::string& out) {
    lua_State* L = g_main.load();
    if (!L || !g_ready.load()) return false;
    int base = p_gettop(L);
    std::string c = "return " + expr;
    if (p_loadbuffer(L, c.c_str(), c.size(), "=q") != 0) { p_settop(L, base); return false; }
    p_getglobal(L, "_aryaEnv");
    p_setupvalue(L, -2, 1);
    if (p_pcall(L, 0, 1, 0) != 0) { p_settop(L, base); return false; }
    size_t n = 0; const char* s = p_tolstring(L, -1, &n);
    if (s) out.assign(s, n);
    p_settop(L, base);
    return s != nullptr;
}