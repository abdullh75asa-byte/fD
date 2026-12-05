#pragma once
#include <string>
#include <vector>

struct Features {
    // Player
    bool noClip = false, godmode = false, noRagdoll = false, superJump = false;
    bool infiniteStamina = false, superSpeed = false, invisible = false, clothes = false;
    bool antiCarry = false, antiTeleport = false, superPunch = false, laserEyes = false, tinyPed = false;
    float noclipSpeed = 3.f; int health = 10, armor = 10;
    int teleportSel = 0;
    // Wardrobe
    int pedMale = 0, pedFemale = 0, pedAnimal = 0, pedSex = 0;

    // Online
    std::vector<int> playerChecked; int selPlayer = 0;
    bool vehicleFilter = false; std::string searchQuery;
    bool spectate = false, ramPlayer = false, stickyCar = false;
    int animSel = 0, attachObjSel = 0, stealSel = 0, kickSel = 0;

    // Server
    bool autoLoot = false, killAll = false, tazeAll = false, silentKillAll = false;
    bool pullAdmins = false, voice = false, crasher = false;
    // Triggers
    struct Trig { std::string name, code; int id; bool custom; };
    std::vector<Trig> loaded;
    bool triggersLoaded = false;

    // Weapons
    int wMelee = 0, wHand = 0, wSmg = 0, wRifle = 0, wShot = 0, wHeavy = 0, wSniper = 0, wThrow = 0;
    int refillAmmo = 0;
    bool infiniteAmmo = false, infiniteClip = false, rapidFire = false;
    bool noRecoil = false, noSpread = false, oneShot = false;

    // Vehicle
    int vehAddon = 0, vehBoats = 0, vehHeli = 0, vehMil = 0, vehMoto = 0, vehMuscle = 0;
    int vehPlanes = 0, vehSedan = 0, vehSport = 0, vehSuper = 0, vehSuv = 0;
    bool autoFix = false, vehGod = false, unlimitedFuel = false, vehInvisible = false;
    bool noFall = false, instantBrakes = false, bunnyHop = false;
    bool powerMult = false, torqueMult = false; float powerVal = 1.f, torqueVal = 1.f;
    int vehColor = 0, doorsSel = 0, lockSel = 0;

    // Visual
    bool esp = false, vehEsp = false, showDistance = false, showHealth = false;
    int espDist = 3;

    // Misc
    int weather = 0, timeVal = 12; bool noSafeZone = false, solo = false;
    bool moneyExploit = false, giveMoney = false, sendMsg = false, blocker = false;
    bool freecam = false; float freecamSpeed = 0.5f;

    // Settings
    int theme = 0; bool menuLeft = true, kbLeft = false;
    int openKey = VK_INSERT;
};

extern Features F;