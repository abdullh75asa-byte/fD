#include "menu.h"
#include "features.h"
#include "payloads.h"
#include "lua.h"
#include "theme.h"
#include "tex.h"
#include "log.h"
#include <windows.h>
#include <algorithm>

Menu GMenu;

static inline Item Btn(const char* l, std::function<void()> f, const char* icon = nullptr) {
    Item i; i.label = l; i.type = IT::Btn; i.onConfirm = std::move(f); i.icon = icon; return i;
}
static inline Item Chk(const char* l, bool* s, std::function<void(bool)> f, const char* icon = nullptr) {
    Item i; i.label = l; i.type = IT::Chk; i.chk = s; i.onToggle = std::move(f); i.icon = icon; return i;
}
static inline Item Sld(const char* l, float* v, float mn, float mx, float st, std::function<void(float)> f) {
    Item i; i.label = l; i.type = IT::Sld; i.val = v; i.mn = mn; i.mx = mx; i.step = st; i.onChange = std::move(f); return i;
}
static inline Item Cmb(const char* l, const Feat* o, int n, int* s, std::function<void(int)> f, const char* icon = nullptr) {
    Item i; i.label = l; i.type = IT::Cmb; i.opts = o; i.nopts = n; i.sel = s; i.onConfirm = [f, s]() { f(*s); }; i.icon = icon; return i;
}
static inline Item Sep(const char* l) { Item i; i.label = l; i.type = IT::Sep; return i; }

void Menu::BuildTabs() {
    using namespace Actions;
    tabs_.clear();

    tabs_.push_back({ "Player", "ph-user", [this]() {
        std::vector<Item> v;
        v.push_back(Chk("NoClip", &F.noClip, [](bool s) { NoClip(s); }));
        v.push_back(Sld("NoClip Speed", &F.noclipSpeed, 1, 10, 1, [](float x) { NoclipSpeed(x); }));
        v.push_back(Sld("Health", (float*)nullptr, 0, 10, 1, [](float) {}));
        {
 Item i = Sld("Health", nullptr, 0, 10, 1, [](float x) { Health((int)x); });
static float hv = 10; i.val = &hv; v.push_back(i);
}
{
static float av = 10; Item i = Sld("Armor", nullptr, 0, 10, 1, [](float x) { Armor((int)x); });
i.val = &av; v.push_back(i);
}
v.push_back(Btn("Revive", [] { Lua::Exec(P::Revive); }));
v.push_back(Chk("Godmode", &F.godmode, [](bool s) { Godmode(s); }));
v.push_back(Sep("Teleportation"));
v.push_back(Btn("Teleport To Waypoint", [] { Lua::Exec(P::TeleportWaypoint); }));
v.push_back(Cmb("Teleport To", g_teleports.data(), (int)g_teleports.size(), &F.teleportSel,
    [](int i) { TeleportSel(i); TeleportTo(); }));
return v;
} });

    tabs_.push_back({ "Online", "ph-users", [this]() {
        std::vector<Item> v;
        // players
        v.push_back(Btn("Search Player", [] { SearchPlayer(); }));
        v.push_back(Chk("Show Players in Vehicle Only", &F.vehicleFilter, [](bool s) {
            F.vehicleFilter = s; F.searchQuery.clear(); }));
        v.push_back(Sep("Players"));
        for (auto& p : players_) {
            bool on = std::find(F.playerChecked.begin(), F.playerChecked.end(), p.first) != F.playerChecked.end();
            std::string lbl = p.second;
            bool* st = new bool(on);
            v.push_back(Chk(lbl.c_str(), st, [this, id = p.first](bool s) {
                F.playerChecked.clear();
                if (s) F.playerChecked.push_back(id);
                char b[64]; snprintf(b, sizeof b, "_G.__aryaSel = %d", s ? id : 0);
                Lua::ExecRaw(b);
            }));
        }
        v.push_back(Sep("Safe"));
        v.push_back(Chk("Spectate", &F.spectate, [](bool s) { Spectate(s); }));
        v.push_back(Btn("Teleport To", [] { Lua::Exec(P::TpToSelected); }));
        v.push_back(Btn("Copy Outfit", [] { Lua::Exec(P::CopyOutfit); }));
        v.push_back(Sep("Safe Troll Options"));
        v.push_back(Cmb("Animations", g_anims.data(), (int)g_anims.size(), &F.animSel, [](int i) { Anim(i); }));
        v.push_back(Sep("Risky"));
        v.push_back(Btn("Attach Vehicles", [] { Lua::Exec(P::AttachVehicles); }));
        v.push_back(Chk("Ram Player", &F.ramPlayer, [](bool s) { RamPlayer(s); }));
        v.push_back(Btn("Launch Player", [] { Lua::Exec(P::LaunchPlayer); }));
        v.push_back(Btn("Taze Player", [] { Lua::Exec(P::TazePlayer); }));
        v.push_back(Btn("Explode Player", [] { Lua::Exec("AryaExplodePlayer()"); }));
        v.push_back(Btn("Silent Heli Kill", [] { Lua::Exec("AryaHeliKill()"); }));
        v.push_back(Btn("Cage Player", [] { Lua::Exec("AryaCage()"); }));
        v.push_back(Cmb("Attach Objects", g_attachObjects.data(), (int)g_attachObjects.size(), &F.attachObjSel,
            [](int i) { AttachObject(g_attachObjects[i].value); }));
        v.push_back(Btn("Steal Inventory", [] { Lua::Exec(P::StealInventory); }));
        v.push_back(Btn("Rob Cash", [] { Lua::Exec(P::RobCash); }));
        v.push_back(Sep("Vehicle"));
        v.push_back(Btn("NPC Hijack Vehicle", [] { Lua::Exec(P::NpcHijack); }));
        v.push_back(Btn("Explode Vehicle", [] { Lua::Exec(P::ExplodeVehicle); }));
        v.push_back(Btn("Delete Vehicle", [] { Lua::Exec(P::DeletePlayerVehicle); }));
        v.push_back(Btn("Launch Vehicle", [] { Lua::Exec(P::LaunchVehicle); }));
        v.push_back(Cmb("Steal Vehicle", g_steal.data(), 2, &F.stealSel,
            [](int i) { Lua::Exec(i == 0 ? "AryaSteal1()" : "AryaSteal2()"); }));
        v.push_back(Cmb("Kick From Vehicle", g_kick.data(), 2, &F.kickSel,
            [](int i) { Lua::Exec(i == 0 ? "AryaKick1()" : "AryaKick2()"); }));
        v.push_back(Btn("Teleport To Passenger seat", [] { Lua::Exec(P::TeleportPassenger); }));
        return v;
    } });

    tabs_.push_back({ "Server", "ph-gear-six", [this]() {
        std::vector<Item> v;
        v.push_back(Chk("Auto Loot Dead Players", &F.autoLoot, [](bool s) { Lua::Exec(s ? "AryaAutoLootStart()" : "AryaAutoLootStop()"); }));
        v.push_back(Chk("Kill All", &F.killAll, [](bool s) { KillAll(s); }));
        v.push_back(Chk("Taze All", &F.tazeAll, [](bool s) { TazeAll(s); }));
        v.push_back(Chk("Silent Kill All", &F.silentKillAll, [](bool s) { Lua::Exec(s ? "AryaSilentKillOn()" : "AryaSilentKillOff()"); }));
        v.push_back(Chk("Pull Admins", &F.pullAdmins, [](bool s) { Lua::Exec(s ? "AryaPullAdmins()" : "AryaPullAdminsStop()"); }));
        v.push_back(Chk("Voice Proximity Exploit", &F.voice, [](bool s) { Voice(s); }));
        v.push_back(Chk("Crasher", &F.crasher, [](bool s) { Crasher(s); }));
        v.push_back(Btn("Explode Nearby Players", [] { Lua::Exec("AryaExplodeNearby()"); }));
        v.push_back(Sep("Triggers"));
        v.push_back(Btn("Load Triggers", [] { Lua::Exec("AryaLoadTriggers()"); }));
        v.push_back(Btn("Load Custom Triggers", [] { Lua::Exec("AryaLoadCustomTriggers()"); }));
        return v;
    } });

    tabs_.push_back({ "Weapons", "ph-sword", [this]() {
        std::vector<Item> v;
        v.push_back(Btn("Custom Weapon (Safe)", [] { Lua::Exec("AryaCustomWeapon()"); }));
        v.push_back(Btn("Spawn Loadout (Safe)", [] { Lua::Exec(P::LoadoutSafe); }));
        v.push_back(Btn("Remove All Weapons", [] { Lua::Exec(P::RemoveAllWeapons); }));
        v.push_back(Sep("All Weapons"));
        static std::vector<Feat> melee = WeaponsByCategory("Melee");
        static std::vector<Feat> hand = WeaponsByCategory("HandGuns");
        static std::vector<Feat> smg = WeaponsByCategory("Smg");
        static std::vector<Feat> rif = WeaponsByCategory("Rifles");
        static std::vector<Feat> shot = WeaponsByCategory("Shotguns");
        static std::vector<Feat> heavy = WeaponsByCategory("Heavy");
        static std::vector<Feat> snip = WeaponsByCategory("Snipers");
        static std::vector<Feat> thr = WeaponsByCategory("Throwable");
        auto add = [&](const char* l, std::vector<Feat>& c, int* s) {
            if (!c.empty()) v.push_back(Cmb(l, c.data(), (int)c.size(), s, [&c](int i) { GiveWeapon(c[i].value); })); };
        add("Melee", melee, &F.wMelee); add("HandGuns", hand, &F.wHand);
        add("Smg", smg, &F.wSmg); add("Rifles", rif, &F.wRifle);
        add("Shotguns", shot, &F.wShot); add("Heavy", heavy, &F.wHeavy);
        add("Snipers", snip, &F.wSniper); add("Throwable", thr, &F.wThrow);
        v.push_back(Sep("Weapon"));
        v.push_back(Sld("Refill Ammo", nullptr, 0, 20, 1, [](float x) { RefillAmmo((int)x); }));
        v.push_back(Chk("Auto Refill Ammo", &F.infiniteAmmo, [](bool s) { InfiniteAmmo(s); }));
        v.push_back(Chk("Infinite Clip", &F.infiniteClip, [](bool s) { InfiniteClip(s); }));
        v.push_back(Sep("Attachments"));
        v.push_back(Btn("Max Out Weapon", [] { Lua::Exec(P::MaxOutWeapon); }));
        v.push_back(Btn("Add Suppressor", [] { Lua::Exec(P::AddSuppressor); }));
        v.push_back(Btn("Add Extended Clip", [] { Lua::Exec(P::AddExtendedClip); }));
        v.push_back(Btn("Add Flashlight", [] { Lua::Exec(P::AddFlashlight); }));
        v.push_back(Btn("Add Scope", [] { Lua::Exec(P::AddScope); }));
        v.push_back(Sep("Weapon Modifications"));
        v.push_back(Chk("Rapid Fire", &F.rapidFire, [](bool s) { RapidFire(s); }));
        v.push_back(Chk("No Recoil", &F.noRecoil, [](bool s) { NoRecoil(s); }));
        v.push_back(Chk("No Spread", &F.noSpread, [](bool s) { NoSpread(s); }));
        v.push_back(Chk("One Shot Kill", &F.oneShot, [](bool s) { OneShot(s); }));
        return v;
    } });

    tabs_.push_back({ "Vehicle", "ph-car", [this]() {
        std::vector<Item> v;
        v.push_back(Btn("Custom Vehicle", [] { Lua::Exec("AryaCustomVehicle()"); }));
        v.push_back(Sep("Vehicles"));
        struct { const char* n; const char* c; int* s; } cats[] = {
            {"Addon","addon",&F.vehAddon},{"Boats","Boats",&F.vehBoats},{"Helicopters","Helicopters",&F.vehHeli},
            {"Military","Military",&F.vehMil},{"Motorcycle","Motorcycle",&F.vehMoto},{"Muscle","Muscle",&F.vehMuscle},
            {"Planes","Planes",&F.vehPlanes},{"Sedan","Sedan",&F.vehSedan},{"Sport","Sport",&F.vehSport},
            {"Super","Super",&F.vehSuper},{"Suv","Suv",&F.vehSuv} };
        for (auto& c : cats) {
            auto& list = VehicleCat(c.c);
            if (!list.empty()) v.push_back(Cmb(c.n, list.data(), (int)list.size(), c.s,
                [&list](int i) { SpawnVehicle(list[i].value); }));
        }
        v.push_back(Sep("Vehicle Custom"));
        v.push_back(Btn("Repair Vehicle", [] { Lua::Exec(P::RepairVehicle); }));
        v.push_back(Btn("Clean Vehicle", [] { Lua::Exec(P::CleanVehicle); }));
        v.push_back(Chk("Auto Fix Vehicle", &F.autoFix, [](bool s) { AutoFix(s); }));
        v.push_back(Chk("Vehicle GodMode", &F.vehGod, [](bool s) { VehGod(s); }));
        v.push_back(Chk("Unlimited Fuel", &F.unlimitedFuel, [](bool s) { Fuel(s); }));
        v.push_back(Cmb("Vehicle Colors", g_vehColors.data(), (int)g_vehColors.size(), &F.vehColor,
            [](int i) { SetVehColor(atoi(g_vehColors[i].value)); }));
        v.push_back(Btn("Set License Plate", [] { Lua::Exec("AryaPlate()"); }));
        v.push_back(Chk("Vehicle Invisibility", &F.vehInvisible, [](bool s) { VehInvisible(s); }));
        v.push_back(Btn("Flip Vehicle", [] { Lua::Exec(P::FlipVehicle); }));
        v.push_back(Chk("No Fall", &F.noFall, [](bool s) { NoFall(s); }));
        v.push_back(Chk("Instant Brakes", &F.instantBrakes, [](bool s) { InstantBrakes(s); }));
        v.push_back(Chk("Bunnyhop", &F.bunnyHop, [](bool s) { Bunnyhop(s); }));
        v.push_back(Cmb("Doors", g_doors.data(), 2, &F.doorsSel, [](int i) { Doors(g_doors[i].value); }));
        v.push_back(Sep("Upgrades"));
        v.push_back(Btn("Tuning Upgrade", [] { Lua::Exec(P::TuningUpgrade); }));
        v.push_back(Btn("Body Upgrade", [] { Lua::Exec(P::BodyUpgrade); }));
        v.push_back(Chk("Power Multiplier", &F.powerMult, [](bool s) { PowerMult(s); }));
        v.push_back(Sld("Power Value", &F.powerVal, 1, 10, 1, [](float x) { PowerVal(x); }));
        v.push_back(Chk("Torque Multiplier", &F.torqueMult, [](bool s) { TorqueMult(s); }));
        v.push_back(Sld("Torque Value", &F.torqueVal, 1, 10, 1, [](float x) { TorqueVal(x); }));
        v.push_back(Sep("Server Vehicles"));
        v.push_back(Btn("Enter Nearest Vehicle", [] { Lua::Exec(P::EnterNearest); }));
        v.push_back(Cmb("Vehicle Lock", g_vehLock.data(), 2, &F.lockSel, [](int i) { VehLock(g_vehLock[i].value); }));
        v.push_back(Btn("Delete Vehicle", [] { Lua::Exec(P::DeleteVehicle); }));
        return v;
    } });

    tabs_.push_back({ "Visual", "ph-eye", [this]() {
        std::vector<Item> v;
        v.push_back(Chk("Player ESP", &F.esp, [](bool s) { Lua::Exec(s ? "AryaEspStart()" : "AryaEspStop()"); }));
        v.push_back(Chk("Vehicle ESP", &F.vehEsp, [](bool s) { Lua::Exec(s ? "AryaVehEspStart()" : "AryaVehEspStop()"); }));
        v.push_back(Chk("Show Distance", &F.showDistance, [](bool s) { Lua::ExecRaw(s ? "_G.__espDist2=true" : "_G.__espDist2=false"); }));
        v.push_back(Chk("Show Health & Armor", &F.showHealth, [](bool s) { Lua::ExecRaw(s ? "_G.__espHealth=true" : "_G.__espHealth=false"); }));
        v.push_back(Sld("Distance", nullptr, 1, 10, 1, [](float x) { char b[64]; snprintf(b,sizeof b,"espdistance = %d",(int)x * 150); Lua::ExecRaw(b); }));
        return v;
    } });

    tabs_.push_back({ "Miscellaneous", "ph-lightning", [this]() {
        std::vector<Item> v;
        v.push_back(Btn("Delete All Vehicles", [] { Lua::Exec(P::DeleteAllVeh); }));
        v.push_back(Btn("Delete All Objects", [] { Lua::Exec(P::DeleteAllObj); }));
        v.push_back(Btn("Delete All Peds", [] { Lua::Exec(P::DeleteAllPeds); }));
        v.push_back(Cmb("Change Weather Client Side", g_weather.data(), (int)g_weather.size(), &F.weather,
            [](int i) { Weather(g_weather[i].value); }));
        v.push_back(Sld("Change Time", nullptr, 0, 23, 1, [](float x) { Time((int)x); }));
        v.push_back(Chk("No Safe-Zone", &F.noSafeZone, [](bool s) { NoSafeZone(s); }));
        v.push_back(Chk("Solo Session", &F.solo, [](bool s) { Solo(s); }));
        v.push_back(Btn("Toggle All Resources", [] { ToggleResources(); }));
        v.push_back(Sep("vRP"));
        v.push_back(Chk("Money Exploit", &F.moneyExploit, [](bool s) { MoneyExploit(s); }));
        v.push_back(Chk("Give Players Money", &F.giveMoney, [](bool s) { Lua::Exec(s ? "AryaGiveMoney()" : "AryaGiveMoneyStop()"); }));
        v.push_back(Chk("Send Messages", &F.sendMsg, [](bool s) { Lua::Exec(s ? "AryaSendMsg()" : "AryaSendMsgStop()"); }));
        v.push_back(Btn("UnJail", [] { Lua::Exec(P::UnJail); }));
        v.push_back(Btn("UnCuff & UnDrag", [] { Lua::Exec(P::UnCuff); }));
        v.push_back(Chk("Blocker", &F.blocker, [](bool s) { Blocker(s); }));
        v.push_back(Btn("Blips", [] { Lua::Exec(P::Blips); }));
        v.push_back(Sep("FreeCam"));
        v.push_back(Chk("FreeCam", &F.freecam, [](bool s) { Freecam(s); }));
        v.push_back(Sld("FreeCam Speed", &F.freecamSpeed, 1, 10, 0.5f, [](float x) { FreecamSpeed(x); }));
        v.push_back(Sep("Bypasses"));
        v.push_back(Btn("Detect AC", [] { Lua::Exec(P::DetectAC); }));
        v.push_back(Btn("FiveGuard Bypass", [] { Lua::Exec(P::FiveGuardBypass); }));
        v.push_back(Btn("Eagle-AntiCheat Bypass", [] { Lua::Exec(P::EagleBypass); }));
        v.push_back(Btn("Miami Bypass", [] { Lua::Exec(P::MiamiBypass); }));
        v.push_back(Btn("Electron Bypass", [] { Lua::Exec(P::ElectronBypass); }));
        return v;
    } });

    tabs_.push_back({ "Settings", "ph-gear-six", [this]() {
        std::vector<Item> v;
        v.push_back(Cmb("Themes", g_themes.data(), (int)g_themes.size(), &F.theme,
            [](int i) { Theme::Set(i); Lua::ExecRaw("_G.__theme = true"); }));
        v.push_back(Btn("Toggle Menu Position", [] { Theme::MenuLeft = !Theme::MenuLeft; }));
        v.push_back(Btn("Toggle Keybinds Position", [] { F.kbLeft = !F.kbLeft; }));
        v.push_back(Btn("Destory Menu", [] { GMenu.Close(); }));
        v.push_back(Sep("Keybinds"));
        v.push_back(Btn("Clear Keybinds", [] { BindNames.clear(); BindKeys.clear(); }));
        v.push_back(Btn("Change Menu Open Key", [] { GMenu.KbOpen("Enter Menu Key", ""); }));
        v.push_back(Sep("Config"));
        v.push_back(Btn("Save Config", [] { Lua::Exec("AryaSaveConfig()"); }));
        v.push_back(Btn("Load Config", [] { Lua::Exec("AryaLoadConfig()"); }));
        return v;
    } });
}

void Menu::Init() { BuildTabs(); }

void Menu::Rebuild() {
    if (tab_ < 0 || tab_ >= (int)tabs_.size()) { tab_ = 0; idx_ = 0; }
    cur_ = tabs_[tab_].build();
    if (idx_ >= (int)cur_.size()) idx_ = std::max(0, (int)cur_.size() - 1);
}

void Menu::Toggle() { open_ = !open_; if (open_) { idx_ = 0; Rebuild(); } }

void Menu::HandleKey(int vk) {
    if (kb_) {
        if (vk == VK_RETURN) { kb_ = false; return; }
        if (vk == VK_BACK) { if (!kbText_.empty()) kbText_.pop_back(); else kb_ = false; return; }
        if (vk >= 0x20 && vk < 0x100) {
            BYTE st[256]; GetKeyboardState(st);
            char buf[4]{}; ToAscii(vk, MapVirtualKey(vk, MAPVK_VK_TO_VSC), st, (WORD*)buf, 0);
            if (buf[0]) kbText_ += buf;
        }
        return;
    }
    if (!open_) return;
    if (vk == VK_DOWN) { do { idx_ = (idx_ + 1) % (int)cur_.size(); } while (cur_[idx_].type == IT::Sep); }
    else if (vk == VK_UP) { do { idx_ = (idx_ - 1 + (int)cur_.size()) % (int)cur_.size(); } while (cur_[idx_].type == IT::Sep); }
    else if (vk == 'Q') { tab_ = (tab_ - 1 + (int)tabs_.size()) % (int)tabs_.size(); idx_ = 0; Rebuild(); }
    else if (vk == 'E') { tab_ = (tab_ + 1) % (int)tabs_.size(); idx_ = 0; Rebuild(); }
    else if (vk == VK_BACK) { Close(); }
    else if (vk == VK_RETURN) {
        if (cur_.empty()) return;
        Item& it = cur_[idx_];
        if (it.type == IT::Chk) { *it.chk = !*it.chk; if (it.onToggle) it.onToggle(*it.chk); }
        else if (it.onConfirm) it.onConfirm();
    }
    else if (vk == VK_LEFT && !cur_.empty()) {
        Item& it = cur_[idx_];
        if (it.type == IT::Cmb) { *it.sel = (*it.sel - 1 + it.nopts) % it.nopts; }
        if (it.type == IT::Sld) { *it.val = std::max(it.mn, *it.val - it.step); if (it.onChange) it.onChange(*it.val); }
    }
    else if (vk == VK_RIGHT && !cur_.empty()) {
        Item& it = cur_[idx_];
        if (it.type == IT::Cmb) { *it.sel = (*it.sel + 1) % it.nopts; }
        if (it.type == IT::Sld) { *it.val = std::min(it.mx, *it.val + it.step); if (it.onChange) it.onChange(*it.val); }
    }
}

int Menu::SelPlayerId() const { return F.playerChecked.empty() ? 0 : F.playerChecked[0]; }
void Menu::SetPlayers(std::vector<std::pair<int, std::string>> p) { players_ = std::move(p); }

void Menu::KbOpen(const std::string& p, const std::string& t) { kb_ = true; kbPrompt_ = p; kbText_ = t; }
bool Menu::KbPoll(bool& done, std::string& txt) { done = !kb_; txt = kbText_; return true; }
void Menu::KbClose() { kb_ = false; }

void Menu::DrawBanner() {
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0, 0, 0, 0.8f));
    ImGui::BeginChild("banner", ImVec2(0, 74), false);
    if (auto tex = Tex::Get(Theme::BannerURL()))
        ImGui::Image((ImTextureID)(intptr_t)tex, ImVec2(560, 74));
    ImGui::EndChild();
    ImGui::PopStyleColor();
}

void Menu::DrawTabs() {
    ImGui::BeginChild("tabs", ImVec2(0, 26), false);
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 0));
    float w = 560.f / (float)tabs_.size();
    for (int i = 0; i < (int)tabs_.size(); ++i) {
        if (i) ImGui::SameLine();
        bool act = (i == tab_);
        ImGui::PushStyleColor(ImGuiCol_Button, act ? ImVec4(1, 1, 1, 0.10f) : ImVec4(0, 0, 0, 0));
        if (ImGui::Button(tabs_[i].name, ImVec2(w, 24))) { tab_ = i; idx_ = 0; Rebuild(); }
        ImGui::PopStyleColor();
    }
    ImGui::PopStyleVar();
    ImGui::EndChild();
    ImGui::PushStyleColor(ImGuiCol_Separator, ImGui::ColorConvertU32ToFloat4(Theme::A(0.45f)));
    ImGui::Separator();
    ImGui::PopStyleColor();
}

void Menu::DrawList() {
    ImGui::BeginChild("list", ImVec2(0, 330), false);
    Rebuild();
    for (int i = 0; i < (int)cur_.size(); ++i) {
        Item& it = cur_[i];
        if (it.type == IT::Sep) {
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.67f, 0.67f, 0.67f, 0.9f));
            ImGui::TextUnformatted(it.label.c_str());
            ImGui::PopStyleColor();
            continue;
        }
        bool act = (i == idx_);
        if (act) {
            ImGui::PushStyleColor(ImGuiCol_Header, ImGui::ColorConvertU32ToFloat4(Theme::A(0.20f)));
            ImGui::Selectable("##sel", true, ImGuiSelectableFlags_AllowItemOverlap, ImVec2(0, 18));
            ImGui::PopStyleColor();
            ImGui::SameLine(8);
        }
        else ImGui::Dummy(ImVec2(8, 18)), ImGui::SameLine(8);

        ImGui::TextUnformatted(it.label.c_str());
        ImGui::SameLine();

        float rightX = 560.f - 24.f;
        switch (it.type) {
        case IT::Chk: {
            ImGui::SetCursorPosX(rightX - 26);
            bool v = it.chk && *it.chk;
            if (ImGui::Checkbox(("##c" + std::to_string(i)).c_str(), &v)) {
                *it.chk = v; if (it.onToggle) it.onToggle(v);
            }
        } break;
        case IT::Cmb: {
            const char* txt = it.opts && *it.sel < it.nopts ? it.opts[*it.sel].label : "-";
            ImGui::SetCursorPosX(rightX - 130);
            ImGui::TextUnformatted(("< " + std::string(txt) + " >").c_str());
            if (ImGui::IsItemClicked()) { idx_ = i; if (it.onConfirm) it.onConfirm(); }
        } break;
        case IT::Sld: {
            ImGui::SetCursorPosX(rightX - 150);
            ImGui::SetNextItemWidth(148);
            if (ImGui::SliderFloat(("##s" + std::to_string(i)).c_str(), it.val, it.mn, it.mx)) {
                idx_ = i; if (it.onChange) it.onChange(*it.val);
            }
        } break;
        default: {
            ImGui::SetCursorPosX(rightX - 30);
            ImGui::TextDisabled(">");
        } break;
        }
        if (it.type == IT::Btn && ImGui::IsItemHovered() && ImGui::IsMouseClicked(0)) {
            idx_ = i; if (it.onConfirm) it.onConfirm();
        }
        if (ImGui::IsItemHovered() && it.hint.size())
            ImGui::SetTooltip("%s", it.hint.c_str());
    }
    ImGui::EndChild();
}

void Menu::DrawFooter() {
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1, 1, 1, 0.55f));
    ImGui::Text("discord.gg/0e");
    ImGui::SameLine(560 - 70);
    ImGui::Text("%d/%d", idx_ + 1, (int)cur_.size());
    ImGui::PopStyleColor();
}

void Menu::Render() {
    if (!open_ && !kb_) return;
    ImGui::SetNextWindowSize(ImVec2(560, 470), ImGuiCond_Always);
    float x = Theme::MenuLeft ? 40.f : ImGui::GetIO().DisplaySize.x - 600.f;
    ImGui::SetNextWindowPos(ImVec2(x, 90), ImGuiCond_Always);
    ImGui::Begin("##arya", nullptr,
        ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoSavedSettings);

    DrawBanner();
    DrawTabs();
    DrawList();
    ImGui::Separator();
    DrawFooter();

    if (kb_) {
        ImGui::Separator();
        ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(Theme::A(1)), "%s", kbPrompt_.c_str());
        ImGui::SameLine();
        ImGui::TextUnformatted((kbText_ + "|").c_str());
    }
    ImGui::End();
}