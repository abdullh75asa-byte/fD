#pragma once
#include <vector>
#include <string>

struct Feat { const char* label; const char* value; };

extern std::vector<Feat> g_weapons, g_objects, g_peds, g_male, g_female,
g_animal, g_sex, g_mapDestroyer, g_anims,
g_vehColors, g_weather, g_doors, g_vehLock,
g_attachObjects, g_themes, g_teleports,
g_steal, g_kick, g_worldTeleport;

void DataInit();
std::vector<Feat> WeaponsByCategory(const char* cat);
// مجمّعات الأصناف (addon/boats/...) بتتبني وقت التشغيل من GetAllVehicleModels
std::vector<Feat>& VehicleCat(const std::string& name);
void BuildVehicleCats();
std::vector<Feat> CombinedVehicles();   // Sedan+Super+Sport+Muscle