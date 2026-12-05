#pragma once
#include <functional>
#include <string>
#include <vector>
#include "data.h"

enum class IT { Btn, Chk, Sld, Cmb, Sep };

struct Item {
    std::string label;
    IT type = IT::Btn;
    std::string hint;
    const char* icon = nullptr;
    std::function<void()> onConfirm;     // Btn / Cmb confirm
    bool* chk = nullptr;
    std::function<void(bool)> onToggle;
    float* val = nullptr; float mn = 0, mx = 100, step = 1;
    std::function<void(float)> onChange;
    const Feat* opts = nullptr; int nopts = 0; int* sel = nullptr;
};

struct Tab { const char* name; const char* icon; std::function<std::vector<Item>()> build; };

class Menu {
public:
    void Init();
    void Render();
    bool Visible() const { return open_; }
    void Toggle();
    void Close() { open_ = false; }
    void HandleKey(int vk);
    int  SelPlayerId() const;
    void SetPlayers(std::vector<std::pair<int, std::string>>);
    bool KbActive() const { return kb_; }
    void KbOpen(const std::string& prompt, const std::string& text);
    bool KbPoll(bool& done, std::string& text);
    void KbClose();
    std::vector<std::string> BindNames;   // لعرض الـ keybinds
    std::vector<int>        BindKeys;

private:
    bool open_ = false, kb_ = false;
    int tab_ = 0, idx_ = 0;
    std::string kbPrompt_, kbText_;
    std::vector<std::pair<int, std::string>> players_;
    std::vector<Tab> tabs_;
    std::vector<Item> cur_;
    void BuildTabs();
    void Rebuild();
    void DrawBanner();
    void DrawTabs();
    void DrawList();
    void DrawFooter();
    void BannerTex();
};
extern Menu GMenu;