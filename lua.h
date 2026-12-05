#pragma once
#include <string>
#include <functional>

namespace Lua {
    bool Init();
    void Shutdown();
    bool Ready();
    const char* Status();
    int  EnvCount();
    void ClearEnvs();

    bool Exec(const std::string& code);                        // env الأساسي
    bool ExecRaw(const std::string& code);
    bool ExecIn(const std::string& res, const std::string& code); // env ريسورس
    void Set(const char* flag, bool v);
    void SetNum(const char* flag, float v);
    bool Query(const std::string& expr, std::string& out);

    extern std::function<void(const std::string&, int)> OnNotify;
    extern std::function<void(const std::string&, const std::string&)> OnKbOpen;
    extern std::function<bool(bool&, std::string&)> OnKbPoll;
    extern std::function<void()> OnKbClose;
    extern std::function<void(const std::string&)> OnEsp;
    extern std::function<void(const std::string&)> OnKeybinds;
    extern std::string Key;
}