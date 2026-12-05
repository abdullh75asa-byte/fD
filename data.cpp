#include "data.h"
#include "lua.h"
#include <algorithm>
#include <cctype>
#include <cstring>

static std::vector<Feat> M(std::initializer_list<Feat> l) { return std::vector<Feat>(l); }

std::vector<Feat> g_weapons, g_objects, g_peds, g_male, g_female, g_animal,
g_sex, g_mapDestroyer, g_anims, g_vehColors, g_weather,
g_doors, g_vehLock, g_attachObjects, g_themes, g_teleports,
g_steal, g_kick, g_worldTeleport;

static std::vector<std::pair<std::string, std::vector<Feat>>> g_vehCats;
static std::vector<Feat> g_empty;

static bool Has(const std::string& s, const char* sub) {
    return s.find(sub) != std::string::npos;
}

void DataInit() {
    g_objects = M({
        {"prop_mp_barrier_02b","prop_mp_barrier_02b"},{"prop_barrier_work05","prop_barrier_work05"},
        {"prop_bench_01","prop_bench_01"},{"prop_chair_01a","prop_chair_01a"},
        {"prop_container_ld_d","prop_container_ld_d"},{"prop_crate_01a","prop_crate_01a"},
        {"prop_dumpster_01a","prop_dumpster_01a"},{"prop_fire_hydrant_1","prop_fire_hydrant_1"},
        {"prop_garbage_bin_01a","prop_garbage_bin_01a"},{"prop_gas_pump_1a","prop_gas_pump_1a"},
        {"prop_ice_box_01","prop_ice_box_01"},{"prop_jetski_ramp_01","prop_jetski_ramp_01"},
        {"prop_roadcone02a","prop_roadcone02a"},{"prop_traffic_01a","prop_traffic_01a"},
        {"prop_bollard_01a","prop_bollard_01a"},{"prop_barrier_work06","prop_barrier_work06"},
        {"prop_container_01a","prop_container_01a"},{"prop_container_01b","prop_container_01b"},
        {"prop_container_01c","prop_container_01c"},{"prop_container_01d","prop_container_01d"},
        {"prop_container_01e","prop_container_01e"},{"prop_container_01f","prop_container_01f"},
        {"prop_container_01g","prop_container_01g"},{"prop_container_01h","prop_container_01h"},
        {"prop_cs_cardbox_01","prop_cs_cardbox_01"},{"prop_cs_tablet","prop_cs_tablet"},
        {"prop_doghouse_01","prop_doghouse_01"},{"prop_fruit_basket","prop_fruit_basket"},
        {"prop_hockey_net_01","prop_hockey_net_01"},{"prop_jukebox_01","prop_jukebox_01"},
        {"prop_med_bag_01","prop_med_bag_01"},{"prop_pool_ball_01","prop_pool_ball_01"},
        {"prop_roadcone01a","prop_roadcone01a"},{"prop_streetlight_01","prop_streetlight_01"},
        {"prop_table_01","prop_table_01"},{"prop_toolchest_01","prop_toolchest_01"},
        {"prop_tree_olive_cr2","prop_tree_olive_cr2"},{"prop_wheelchair_01","prop_wheelchair_01"},
        {"prop_yacht_table_01","prop_yacht_table_01"}
        });

    g_peds = M({
        {"a_m_y_roadcyc_01","a_m_y_roadcyc_01"},{"a_m_y_business_01","a_m_y_business_01"},
        {"a_m_y_hipster_02","a_m_y_hipster_02"},{"a_m_y_vinewood_04","a_m_y_vinewood_04"},
        {"a_m_y_musclbeac_01","a_m_y_musclbeac_01"},{"a_m_m_golfer_01","a_m_m_golfer_01"},
        {"a_m_m_farmer_01","a_m_m_farmer_01"},{"a_m_m_beach_02","a_m_m_beach_02"},
        {"a_m_m_bevhills_01","a_m_m_bevhills_01"},{"a_m_y_hiker_01","a_m_y_hiker_01"},
        {"a_m_y_ktown_01","a_m_y_ktown_01"},{"a_m_y_skater_01","a_m_y_skater_01"},
        {"a_m_y_soucent_01","a_m_y_soucent_01"},{"a_f_y_business_01","a_f_y_business_01"},
        {"a_f_y_skater_01","a_f_y_skater_01"},{"a_f_y_fitness_01","a_f_y_fitness_01"},
        {"a_f_y_hipster_02","a_f_y_hipster_02"},{"a_f_y_bevhills_04","a_f_y_bevhills_04"},
        {"a_f_y_soucent_01","a_f_y_soucent_01"},{"a_f_y_hiker_01","a_f_y_hiker_01"},
        {"s_m_y_cop_01","s_m_y_cop_01"},{"s_f_y_cop_01","s_f_y_cop_01"},
        {"s_m_y_swat_01","s_m_y_swat_01"},{"s_m_y_fireman_01","s_m_y_fireman_01"},
        {"s_m_m_paramedic_01","s_m_m_paramedic_01"},{"s_m_y_armymech_01","s_m_y_armymech_01"},
        {"s_m_y_marine_01","s_m_y_marine_01"},{"ig_barry","ig_barry"},{"ig_bestmen","ig_bestmen"},
        {"ig_brad","ig_brad"},{"ig_lamar","ig_lamar"},{"ig_lestercrest","ig_lestercrest"},
        {"ig_talina","ig_talina"},{"ig_tomepsilon","ig_tomepsilon"},
        {"ig_tracydisanto","ig_tracydisanto"},{"ig_trafficwarden","ig_trafficwarden"},
        {"ig_tylerdix","ig_tylerdix"},{"ig_warehouseboss","ig_warehouseboss"},
        {"ig_wade","ig_wade"},{"ig_zimbor","ig_zimbor"}
        });

    g_mapDestroyer = M({
        {"Rings","ar_prop_ar_neon_gate8x_03a"},{"Mountain","ch1_lod_slod3e"},
        {"Port","po1_lod_slod4"},{"City","po1_lod_slod4"},
        {"Desert","xs_terrain_set_dystopian_06"},{"UFO","p_spinning_anus_s"},
        {"Huge Object","ar_prop_ar_bblock_huge_05"}
        });

    g_male = M({
        {"Road Cyclist","a_m_y_roadcyc_01"},{"South Central Young Male 4","a_m_y_soucent_04"},
        {"Tourist Male","a_m_m_tourist_01"},{"Transvestite Male 2","a_m_m_tranvest_02"},
        {"Hippie Male","a_m_y_hippy_01"},{"Hipster Male 2","a_m_y_hipster_02"},
        {"Business Young Male","a_m_y_business_01"},{"Vinewood Male 4","a_m_y_vinewood_04"},
        {"Vinewood Male 3","a_m_y_vinewood_03"},{"Beach Muscle Male","a_m_y_musclbeac_01"},
        {"Golfer Male","a_m_m_golfer_01"},{"Gay Male 2","a_m_y_gay_02"},
        {"Farmer","a_m_m_farmer_01"},{"Business Casual","a_m_y_busicas_01"},
        {"Beach Male 2","a_m_m_beach_02"},{"Beverly Hills Male","a_m_m_bevhills_01"},
        {"Hiker Male","a_m_y_hiker_01"},{"South Central Young Male 2","a_m_y_soucent_02"},
        {"Epsilon Male","a_m_y_epsilon_01"},{"Korean Young Male","a_m_y_ktown_01"},
        {"Skater Young Male","a_m_y_skater_01"},{"Hipster Male 3","a_m_y_hipster_03"},
        {"Car Club Male","a_m_y_carclub_01"},{"Fat Latino Male","a_m_m_fatlatin_01"},
        {"Altruist Cult Young Male 2","a_m_y_acult_02"},{"Hillbilly Male 2","a_m_m_hillbilly_02"},
        {"Beach Male","a_m_m_beach_01"},{"Black Street Male 2","a_m_y_stbla_02"},
        {"Mexican Thug","a_m_y_mexthug_01"},{"General Street Young Male 2","a_m_y_genstreet_02"},
        {"Breakdancer Male","a_m_y_breakdance_01"},{"Skater Male","a_m_m_skater_01"},
        {"Golfer Young Male","a_m_y_golfer_01"},{"Salton Male","a_m_m_salton_01"},
        {"South Central Young Male 3","a_m_y_soucent_03"},{"Hillbilly Male","a_m_m_hillbilly_01"},
        {"Beach Young Male","a_m_y_beach_01"},{"Korean Young Male 2","a_m_y_ktown_02"},
        {"Jogger Male 2","a_m_y_runner_02"},{"Epsilon Male 2","a_m_y_epsilon_02"},
        {"Korean Old Male","a_m_o_ktown_01"},{"Tramp Old Male","a_m_o_tramp_01"},
        {"Business Young Male 3","a_m_y_business_03"},{"Beverly Hills Young Male 2","a_m_y_bevhills_02"},
        {"Polynesian","a_m_m_polynesian_01"},{"Hipster Male","a_m_y_hipster_01"},
        {"Beach Young Male 4","a_m_y_beach_04"},{"Indian Young Male","a_m_y_indian_01"},
        {"Salton Young Male","a_m_y_salton_01"},{"Indian Male","a_m_m_indian_01"},
        {"Salton Male 3","a_m_m_salton_03"},{"East SA Male","a_m_m_eastsa_01"},
        {"Rural Meth Addict Male","a_m_m_rurmeth_01"},{"Polynesian Young","a_m_y_polynesian_01"},
        {"Mexican Rural","a_m_m_mexcntry_01"},{"Sunbather Male","a_m_y_sunbathe_01"},
        {"Korean Male","a_m_m_ktown_01"},{"Surfer","a_m_y_surfer_01"},
        {"South Central Old Male 2","a_m_o_soucent_02"},{"Club Customer Male 3","a_m_y_clubcust_03"},
        {"Black Street Male","a_m_y_stbla_01"},{"Beach Tramp Male","a_m_m_trampbeac_01"},
        {"Altruist Cult Old Male 2","a_m_o_acult_02"},{"Meth Addict","a_m_y_methhead_01"},
        {"Midlife Crisis Casino Bikers","a_m_m_mlcrisis_01"},{"Club Customer Male 4","a_m_y_clubcust_04"},
        {"Salton Male 4","a_m_m_salton_04"},{"Formel Casino Guests","a_m_y_smartcaspat_01"},
        {"Tramp Male","a_m_m_tramp_01"},{"Downhill Cyclist","a_m_y_dhill_01"},
        {"Altruist Cult Young Male","a_m_y_acult_01"},{"Gay Male","a_m_y_gay_01"},
        {"Latino Young Male","a_m_y_latino_01"},{"Beach Old Male","a_m_o_beach_01"},
        {"Tattoo Cust Male","a_m_y_tattoocust_01"},{"Jogger Male","a_m_y_runner_01"},
        {"East SA Young Male","a_m_y_eastsa_01"},{"African American Male","a_m_m_afriamer_01"},
        {"General Street Old Male","a_m_o_genstreet_01"},{"General Street Young Male","a_m_y_genstreet_01"},
        {"Yoga Male","a_m_y_yoga_01"},{"Paparazzi Male","a_m_m_paparazzi_01"},
        {"Club Customer Male 1","a_m_y_clubcust_01"},{"White Street Male 2","a_m_y_stwhi_02"},
        {"White Street Male","a_m_y_stwhi_01"},{"Beach Young Male 3","a_m_y_beach_03"},
        {"Vinewood Male 2","a_m_y_vinewood_02"},{"Hasidic Jew Young Male","a_m_y_hasjew_01"},
        {"Vinewood Male","a_m_y_vinewood_01"},{"Altruist Cult Mid-Age Male","a_m_m_acult_01"},
        {"Jetskier","a_m_y_jetski_01"},{"Vinewood Douche","a_m_y_vindouche_01"},
        {"East SA Male 2","a_m_m_eastsa_02"},{"Malibu Male","a_m_m_malibu_01"},
        {"Vespucci Beach Male 2","a_m_y_beachvesp_02"},{"Downtown Male","a_m_y_downtown_01"},
        {"General Fat Male","a_m_m_genfat_01"},{"General Fat Male 2","a_m_m_genfat_02"},
        {"Vespucci Beach Male","a_m_y_beachvesp_01"},{"Business Young Male 2","a_m_y_business_02"},
        {"Beverly Hills Male 2","a_m_m_bevhills_02"},{"Transvestite Male","a_m_m_tranvest_01"},
        {"South Central Young Male","a_m_y_soucent_01"},{"OG Boss","a_m_m_og_boss_01"},
        {"Tennis Player Male","a_m_m_tennis_01"},{"Altruist Cult Old Male","a_m_o_acult_01"},
        {"Beach Old Male 2","a_m_o_beach_02"},{"South Central Old Male","a_m_o_soucent_01"},
        {"Latino Street Young Male","a_m_y_stlat_01"},{"Beach Young Male 2","a_m_y_beach_02"},
        {"South Central Old Male 3","a_m_o_soucent_03"},{"Juggalo Male","a_m_y_juggalo_01"},
        {"Skid Row Male","a_m_m_skidrow_01"},{"South Central Male 4","a_m_m_soucent_04"},
        {"South Central Male 3","a_m_m_soucent_03"},{"South Central Male 2","a_m_m_soucent_02"},
        {"South Central Male","a_m_m_soucent_01"},{"Beverly Hills Young Male","a_m_y_bevhills_01"},
        {"Business Male","a_m_m_business_01"},{"Salton Male 2","a_m_m_salton_02"},
        {"South Central Latino Male","a_m_m_socenlat_01"},{"Salton Old Male","a_m_o_salton_01"},
        {"Skater Young Male 2","a_m_y_skater_02"},{"East SA Young Male 2","a_m_y_eastsa_02"},
        {"Mexican Labourer","a_m_m_mexlabor_01"},{"Prologue Host Male","a_m_m_prolhost_01"},
        {"Club Customer Male 2","a_m_y_clubcust_02"},{"Casual Casino Guests","a_m_y_gencaspat_01"},
        {"Motocross Biker 2","a_m_y_motox_02"},{"Beach Muscle Male 2","a_m_y_musclbeac_02"},
        {"Latino Street Male 2","a_m_m_stlat_02"},{"Cyclist Male","a_m_y_cyclist_01"},
        {"Motocross Biker","a_m_y_motox_01"}
        });

    g_female = M({
        {"Salton Old Female","a_f_o_salton_01"},{"Business Young Female","a_f_y_business_01"},
        {"Skater Female","a_f_y_skater_01"},{"Juggalo Female","a_f_y_juggalo_01"},
        {"East SA Young Female 3","a_f_y_eastsa_03"},{"South Central Young Female 2","a_f_y_soucent_02"},
        {"East SA Female","a_f_m_eastsa_01"},{"Fat White Female","a_f_m_fatwhite_01"},
        {"Fitness Female","a_f_y_fitness_01"},{"Hipster Female 2","a_f_y_hipster_02"},
        {"Casual Casino Guest","a_f_y_gencaspat_01"},{"Beverly Hills Young Female 4","a_f_y_bevhills_04"},
        {"Downtown Female","a_f_m_downtown_01"},{"General Hot Young Female","a_f_y_genhot_01"},
        {"South Central Young Female","a_f_y_soucent_01"},{"Fat Cult Female","a_f_m_fatcult_01"},
        {"Hiker Female","a_f_y_hiker_01"},{"Club Customer Female 1","a_f_y_clubcust_01"},
        {"Formel Casino Guest","a_f_y_smartcaspat_01"},{"Beverly Hills Young Female 3","a_f_y_bevhills_03"},
        {"East SA Female 2","a_f_m_eastsa_02"},{"Vinewood Female 2","a_f_y_vinewood_02"},
        {"Indian Young Female","a_f_y_indian_01"},{"Tourist Female","a_f_m_tourist_01"},
        {"Beverly Hills Young Female 2","a_f_y_bevhills_02"},{"Beverly Hills Female","a_f_m_bevhills_01"},
        {"Club Customer Female 2","a_f_y_clubcust_02"},{"Business Young Female 3","a_f_y_business_03"},
        {"Dressy Female","a_f_y_scdressy_01"},{"Beach Young Female 2","a_f_y_beach_02"},
        {"Yoga Female","a_f_y_yoga_01"},{"East SA Young Female","a_f_y_eastsa_01"},
        {"Business Female 2","a_f_m_business_02"},{"Skid Row Female","a_f_m_skidrow_01"},
        {"South Central Female","a_f_m_soucent_01"},{"South Central MC Female","a_f_m_soucentmc_01"},
        {"Car Club Female","a_f_y_carclub_01"},{"Beach Young Female","a_f_y_beach_01"},
        {"Hipster Female 3","a_f_y_hipster_03"},{"Beach Female","a_f_m_beach_01"},
        {"Tramp Female","a_f_m_tramp_01"},{"Korean Female","a_f_m_ktown_01"},
        {"Beverly Hills Female 2","a_f_m_bevhills_02"},{"Indian Old Female","a_f_o_indian_01"},
        {"Golfer Young Female","a_f_y_golfer_01"},{"Tourist Young Female 2","a_f_y_tourist_02"},
        {"Fat Black Female","a_f_m_fatbla_01"},{"Beverly Hills Young Female 5","a_f_y_bevhills_05"},
        {"Club Customer Female 4","a_f_y_clubcust_04"},{"Club Customer Female 3","a_f_y_clubcust_03"},
        {"Vinewood Female 4","a_f_y_vinewood_04"},{"Vinewood Female 3","a_f_y_vinewood_03"},
        {"Vinewood Female","a_f_y_vinewood_01"},{"Tourist Young Female","a_f_y_tourist_01"},
        {"Hipster Female","a_f_y_hipster_01"},{"Bodybuilder Female","a_f_m_bodybuild_01"},
        {"Business Young Female 2","a_f_y_business_02"},{"Korean Old Female","a_f_o_ktown_01"},
        {"Epsilon Female","a_f_y_epsilon_01"},{"South Central Old Female","a_f_o_soucent_01"},
        {"Jogger Female","a_f_y_runner_01"},{"Female Agent","a_f_y_femaleagent"},
        {"Beverly Hills Young Female","a_f_y_bevhills_01"},{"South Central Young Female 3","a_f_y_soucent_03"},
        {"Hipster Female 4","a_f_y_hipster_04"},{"Prologue Host Female","a_f_m_prolhost_01"},
        {"South Central Old Female 2","a_f_o_soucent_02"},{"Tennis Player Female","a_f_y_tennis_01"},
        {"South Central Female 2","a_f_m_soucent_02"},{"Business Young Female 4","a_f_y_business_04"},
        {"Fitness Female 2","a_f_y_fitness_02"},{"East SA Young Female 2","a_f_y_eastsa_02"},
        {"Salton Female","a_f_m_salton_01"},{"Beach Tramp Female","a_f_m_trampbeac_01"},
        {"Rural Meth Addict Female","a_f_y_rurmeth_01"},{"General Street Old Female","a_f_o_genstreet_01"},
        {"Korean Female 2","a_f_m_ktown_02"},{"Hippie Female","a_f_y_hippie_01"},
        {"Topless","a_f_y_topless_01"},{"Miranda","u_f_m_miranda"},
        {"Corpse Young Female","u_f_y_corpse_01"},{"Casino Cashier","u_f_m_casinocash_01"},
        {"Female Club Dancer (Rave)","u_f_y_dancerave_01"},{"Poppy Mitchell","u_f_y_poppymich"},
        {"Jeweller Assistant","u_f_y_jewelass_01"},{"Prologue Mourner Female","u_f_m_promourn_01"},
        {"Poppy Mitchell 2","u_f_y_poppymich_02"},{"Biker Chic Female","u_f_y_bikerchic"},
        {"Jane","u_f_y_comjane"},{"Casino shop owner","u_f_m_casinoshop_01"},
        {"Carol","u_f_o_carol"},{"Spy Actress","u_f_y_spyactress"},{"Eileen","u_f_o_eileen"},
        {"Female Club Dancer (Burlesque)","u_f_y_danceburl_01"},
        {"Prologue Host Old Female","u_f_o_prolhost_01"},{"Debbie","u_f_m_debbie_01"},
        {"Movie Star Female","u_f_o_moviestar"},{"Taylor","u_f_y_taylor"},
        {"Female Club Dancer (Leather)","u_f_y_dancelthr_01"},{"Mistress","u_f_y_mistress"},
        {"Corpse Young Female 2","u_f_y_corpse_02"},{"Miranda 2","u_f_m_miranda_02"},
        {"Lauren","u_f_y_lauren"},{"Princess","u_f_y_princess"},{"Corpse Female","u_f_m_corpse_01"},
        {"يهودي","a_m_m_hasjew_01"},{"Hot Posh Female","u_f_y_hotposh_01"},{"Beth","u_f_y_beth"}
        });

    g_animal = M({
        {"Hawk","a_c_chickenhawk"},{"Crow","a_c_crow"},{"Coyote","a_c_coyote"},{"Boar","a_c_boar"},
        {"Pug","a_c_pug"},{"Deer","a_c_deer"},{"Hen","a_c_hen"},{"Mountain Lion","a_c_mtlion"},
        {"Cow","a_c_cow"},{"Hammerhead Shark","a_c_sharkhammer"},{"Pigeon","a_c_pigeon"},
        {"Rottweiler","a_c_rottweiler"},{"Seagull","a_c_seagull"},{"Pig","a_c_pig"},
        {"Humpback","a_c_humpback"},{"Australian Shepherd","a_c_shepherd"},
        {"Killer Whale","a_c_killerwhale"},{"Dolphin","a_c_dolphin"},{"Fish","a_c_fish"},
        {"Westie","a_c_westy"},{"Tiger Shark","a_c_sharktiger"},{"Panther","a_c_panther"},
        {"Cat","a_c_cat_01"},{"Husky","a_c_husky"},{"Cormorant","a_c_cormorant"},
        {"Retriever","a_c_retriever"},{"Rabbit","a_c_rabbit_01"},{"Rat","a_c_rat"},
        {"Chimp","a_c_chimp"},{"Stingray","a_c_stingray"},{"Poodle","a_c_poodle"},
        {"Chop","a_c_chop"},{"Rhesus","a_c_rhesus"}
        });

    g_sex = M({
        {"خلود دشتي","ig_jimmydisanto"},{"مفصخ","a_m_m_acult_01"},
        {"مفصخ شايب","A_M_O_ACult_01"},{"مفصخ منتهي","A_M_Y_ACult_01"}
        });

    g_anims = M({
        {"Jerk Off","jerk_off"},{"Fuck Him","rape2"},{"Rape Him","rape1"},
        {"Suck My Dick","suck"},{"Suck My Dick 2","suck2"},{"Piss On Him","pee"},
        {"Slap Him","slap"},{"Shit On Him","shit"},{"Kick His Head","kick"},
        {"Blame Carry","blame_carry"},{"Blame Cuff & Drag","blame_cuff_drag"},{"Drag","kxnigro"}
        });

    g_teleports = M({ {"Malakiya","malakiya"},{"Malakiya's Garage","malakiya_garage"},
                     {"Paleto Bay","paleto_bay"},{"Shipment","shipment"} });

    g_worldTeleport = M({ {"Clear","CLEAR"},{"Extra Sunny","EXTRASUNNY"},{"Clouds","CLOUDS"},
        {"Overcast","OVERCAST"},{"Rain","RAIN"},{"Clearing","CLEARING"},{"Thunder","THUNDER"},
        {"Smog","SMOG"},{"Foggy","FOGGY"},{"Xmas","XMAS"},{"Snowlight","SNOWLIGHT"},
        {"Blizzard","BLIZZARD"} });

    g_doors = M({ {"Open All","open"},{"Close All","close"} });
    g_vehLock = M({ {"Unlock Nearby Vehicles","unlock_vehicles"},{"Lock Nearby Vehicles","lock_vehicles"} });
    g_steal = M({ {"Method 1","bug1"},{"Method 2","bug2"} });
    g_kick = M({ {"Method 1","bug2"},{"Method 2","bug3"} });

    g_attachObjects = M({
        {"trash","prop_bin_08a"},{"Foot","prop_hand_toilet"},{"Dildo","v_res_d_dildo_f"},
        {"prop_mp_barrier_02b","prop_mp_barrier_02b"},{"prop_barrier_work05","prop_barrier_work05"},
        {"prop_bench_01","prop_bench_01"},{"prop_chair_01a","prop_chair_01a"},
        {"prop_container_ld_d","prop_container_ld_d"},{"prop_crate_01a","prop_crate_01a"},
        {"prop_dumpster_01a","prop_dumpster_01a"},{"prop_fire_hydrant_1","prop_fire_hydrant_1"},
        {"prop_garbage_bin_01a","prop_garbage_bin_01a"},{"prop_gas_pump_1a","prop_gas_pump_1a"},
        {"prop_ice_box_01","prop_ice_box_01"},{"prop_jetski_ramp_01","prop_jetski_ramp_01"},
        {"prop_roadcone02a","prop_roadcone02a"},{"prop_traffic_01a","prop_traffic_01a"},
        {"prop_bollard_01a","prop_bollard_01a"},{"prop_barrier_work06","prop_barrier_work06"},
        {"prop_container_01a","prop_container_01a"},{"prop_container_01b","prop_container_01b"},
        {"prop_container_01c","prop_container_01c"},{"prop_container_01d","prop_container_01d"},
        {"prop_container_01e","prop_container_01e"},{"prop_container_01f","prop_container_01f"},
        {"prop_container_01g","prop_container_01g"},{"prop_container_01h","prop_container_01h"},
        {"prop_cs_cardbox_01","prop_cs_cardbox_01"},{"prop_cs_tablet","prop_cs_tablet"},
        {"prop_doghouse_01","prop_doghouse_01"},{"prop_fruit_basket","prop_fruit_basket"},
        {"prop_hockey_net_01","prop_hockey_net_01"},{"prop_jukebox_01","prop_jukebox_01"},
        {"prop_med_bag_01","prop_med_bag_01"},{"prop_pool_ball_01","prop_pool_ball_01"},
        {"prop_roadcone01a","prop_roadcone01a"},{"prop_streetlight_01","prop_streetlight_01"},
        {"prop_table_01","prop_table_01"},{"prop_toolchest_01","prop_toolchest_01"},
        {"prop_tree_olive_cr2","prop_tree_olive_cr2"},{"prop_wheelchair_01","prop_wheelchair_01"},
        {"prop_yacht_table_01","prop_yacht_table_01"}
        });

    g_themes = M({ {"Grey Theme","0"},{"Blue Theme","1"},{"Red Theme","2"},
                  {"Futuristic Theme","3"},{"Minion Theme","4"} });

    g_vehColors = M({
        {"Black","0"},{"Carbon Black","147"},{"Graphite","1"},{"Anhracite Black","11"},
        {"Black Steel","2"},{"Dark Steel","3"},{"Silver","4"},{"Bluish Silver","5"},
        {"Rolled Steel","6"},{"Shadow Silver","7"},{"Stone Silver","8"},{"Midnight Silver","9"},
        {"Cast Iron Silver","10"},{"Red","27"},{"Torino Red","28"},{"Formula Red","29"},
        {"Lava Red","150"},{"Blaze Red","30"},{"Grace Red","31"},{"Garnet Red","32"},
        {"Sunset Red","33"},{"Cabernet Red","34"},{"Wine Red","143"},{"Candy Red","35"},
        {"Hot Pink","135"},{"Pfsiter Pink","137"},{"Salmon Pink","136"},{"Sunrise Orange","36"},
        {"Orange","38"},{"Bright Orange","138"},{"Gold","99"},{"Bronze","90"},{"Yellow","88"},
        {"Race Yellow","89"},{"Dew Yellow","91"},{"Dark Green","49"},{"Racing Green","50"},
        {"Sea Green","51"},{"Olive Green","52"},{"Bright Green","53"},{"Gasoline Green","54"},
        {"Lime Green","92"},{"Midnight Blue","141"},{"Galaxy Blue","61"},{"Dark Blue","62"},
        {"Saxon Blue","63"},{"Blue","64"},{"Mariner Blue","65"},{"Harbor Blue","66"},
        {"Diamond Blue","67"},{"Surf Blue","68"},{"Nautical Blue","69"},{"Racing Blue","70"},
        {"Ultra Blue","71"},{"Light Blue","72"},{"Chocolate Brown","101"},{"Bison Brown","95"},
        {"Creek Brown","96"},{"Feltzer Brown","97"},{"Maple Brown","98"},{"Beechwood Brown","100"},
        {"Sienna Brown","102"},{"Saddle Brown","103"},{"Moss Brown","104"},{"Woodbeech Brown","105"},
        {"Straw Brown","106"},{"Sandy Brown","107"},{"Bleached Brown","108"},
        {"Schafter Purple","71"},{"Spinnaker Purple","72"},{"Midnight Purple","142"},
        {"Bright Purple","145"},{"Cream","107"},{"Ice White","111"},{"Frost White","112"}
        });

    g_weather = g_worldTeleport;
}

std::vector<Feat>& VehicleCat(const std::string& n) {
    for (auto& p : g_vehCats) if (p.first == n) return p.second;
    return g_empty;
}

void BuildVehicleCats() {
    g_vehCats.clear();
    const char* names[] = { "Compacts","Sedan","Suv","Coupes","Muscle","Sports Classics",
        "Sport","Super","Motorcycle","Off-road","Industrial","Utility","Vans","Cycles",
        "Boats","Helicopters","Planes","Service","Emergency","Military","Commercial",
        "Trains","addon" };
    for (auto n : names) g_vehCats.push_back({ n, {} });

    std::string models;
    if (!Lua::Query("__arya_vehicles()", models)) return;
    size_t p = 0;
    while (p < models.size()) {
        size_t e = models.find('\n', p);
        if (e == std::string::npos) e = models.size();
        std::string line = models.substr(p, e - p); p = e + 1;
        if (line.empty()) continue;
        size_t bar = line.find('|');
        int cls = bar == std::string::npos ? -1 : atoi(line.substr(0, bar).c_str());
        std::string model = bar == std::string::npos ? line : line.substr(bar + 1);
        static const char* map[] = { "Compacts","Sedan","Suv","Coupes","Muscle","Sports Classics",
            "Sport","Super","Motorcycle","Off-road","Industrial","Utility","Vans","Cycles",
            "Boats","Helicopters","Planes","Service","Emergency","Military","Commercial","Trains" };
        std::string cat = (cls >= 0 && cls <= 21) ? map[cls] : "addon";
        for (auto& c : g_vehCats)
            if (c.first == cat) { c.second.push_back({ model.c_str(), model.c_str() }); break; }
    }
}

std::vector<Feat> CombinedVehicles() {
    std::vector<Feat> out;
    for (const char* c : { "Sedan","Super","Sport","Muscle" })
        for (auto& f : VehicleCat(c)) out.push_back(f);
    return out;
}

std::vector<Feat> WeaponsByCategory(const char* cat) {
    static const Feat wh[] = {
        {"Unarmed","WEAPON_UNARMED"},{"Knife","WEAPON_KNIFE"},{"Knuckle","WEAPON_KNUCKLE"},
        {"Nightstick","WEAPON_NIGHTSTICK"},{"Hammer","WEAPON_HAMMER"},{"Bat","WEAPON_BAT"},
        {"Golfclub","WEAPON_GOLFCLUB"},{"Crowbar","WEAPON_CROWBAR"},{"Bottle","WEAPON_BOTTLE"},
        {"Dagger","WEAPON_DAGGER"},{"Hatchet","WEAPON_HATCHET"},{"Switchblade","WEAPON_SWITCHBLADE"},
        {"Flashlight","WEAPON_FLASHLIGHT"},{"Pistol","WEAPON_PISTOL"},
        {"Pistol MK2","WEAPON_PISTOL_MK2"},{"Combat Pistol","WEAPON_COMBATPISTOL"},
        {"APPistol","WEAPON_APPISTOL"},{"Pistol50","WEAPON_PISTOL50"},{"SNS Pistol","WEAPON_SNSPISTOL"},
        {"SNS Pistol MK2","WEAPON_SNSPISTOL_MK2"},{"Heavy Pistol","WEAPON_HEAVYPISTOL"},
        {"Vintage Pistol","WEAPON_VINTAGEPISTOL"},{"Stungun","WEAPON_STUNGUN"},
        {"Micro SMG","WEAPON_MICROSMG"},{"SMG","WEAPON_SMG"},{"SMG MK2","WEAPON_SMG_MK2"},
        {"Assault SMG","WEAPON_ASSAULTSMG"},{"Combat PDW","WEAPON_COMBATPDW"},
        {"Machine Pistol","WEAPON_MACHINEPISTOL"},{"Assault Rifle","WEAPON_ASSAULTRIFLE"},
        {"Assault Rifle MK2","WEAPON_ASSAULTRIFLE_MK2"},{"Carbine Rifle","WEAPON_CARBINERIFLE"},
        {"Carbine Rifle MK2","WEAPON_CARBINERIFLE_MK2"},{"Advanced Rifle","WEAPON_ADVANCEDRIFLE"},
        {"Special Carbine","WEAPON_SPECIALCARBINE"},{"Special Carbine MK2","WEAPON_SPECIALCARBINE_MK2"},
        {"Bullpup Rifle","WEAPON_BULLPUPRIFLE"},{"Bullpup Rifle MK2","WEAPON_BULLPUPRIFLE_MK2"},
        {"Compact Rifle","WEAPON_COMPACTRIFLE"},{"Pump Shotgun","WEAPON_PUMPSHOTGUN"},
        {"Shotgun MK2","WEAPON_PUMPSHOTGUN_MK2"},{"Sawn-off Shotgun","WEAPON_SAWNOFFSHOTGUN"},
        {"Assault Shotgun","WEAPON_ASSAULTSHOTGUN"},{"Bullpup Shotgun","WEAPON_BULLPUPSHOTGUN"},
        {"Musket","WEAPON_MUSKET"},{"Double Barrel Shotgun","WEAPON_DBSHOTGUN"},
        {"Heavy Shotgun","WEAPON_HEAVYSHOTGUN"},{"Sniper Rifle","WEAPON_SNIPERRIFLE"},
        {"Heavy Sniper","WEAPON_HEAVYSNIPER"},{"Heavy Sniper MK2","WEAPON_HEAVYSNIPER_MK2"},
        {"Marksman Rifle","WEAPON_MARKSMANRIFLE"},{"Marksman Rifle MK2","WEAPON_MARKSMANRIFLE_MK2"},
        {"Minigun","WEAPON_MINIGUN"},{"Grenade Launcher","WEAPON_GRENADELAUNCHER"},
        {"Grenade Launcher Smoke","WEAPON_GRENADELAUNCHER_SMOKE"},{"RPG","WEAPON_RPG"},
        {"Stinger","WEAPON_STINGER"},{"Firework Launcher","WEAPON_FIREWORK"},
        {"Homing Launcher","WEAPON_HOMINGLAUNCHER"},{"Grenade","WEAPON_GRENADE"},
        {"C4","WEAPON_STICKYBOMB"},{"Proximity Mine","WEAPON_PROXMINE"},
        {"Smoke","WEAPON_SMOKEGRENADE"},{"Molotov","WEAPON_MOLOTOV"},{"Gas","WEAPON_BZGAS"},
        {"Snowball","WEAPON_SNOWBALL"},{"Fire Extinguisher","WEAPON_FIREEXTINGUISHER"},
        {"Petrol Can","WEAPON_PETROLCAN"},{"Flare","WEAPON_FLARE"}
    };
    std::vector<Feat> out;
    std::string c = cat;
    for (auto& w : wh) {
        std::string m = w.label; std::transform(m.begin(), m.end(), m.begin(), ::tolower);
        bool take = false;
        if (c == "Melee")
            take = (m == "knife" || m == "knuckle" || m == "bat" || m == "crowbar" || m == "hammer" || m == "dagger" ||
                m == "golfclub" || m == "hatchet" || m == "switchblade");
        else if (c == "HandGuns")
            take = Has(m, "pistol") || m == "appistol" || m == "stungun";
        else if (c == "Smg") take = Has(m, "smg") || m == "machine pistol" || m == "combat pdw";
        else if (c == "Rifles")
            take = ((Has(m, "rifle") && !Has(m, "sniper") && !Has(m, "marksman")) || Has(m, "carbine"));
        else if (c == "Shotguns") take = Has(m, "shotgun") || m == "musket";
        else if (c == "Heavy")
            take = m == "minigun" || Has(m, "launcher") || m == "rpg" || m == "stinger" || m == "firework launcher";
        else if (c == "Snipers") take = Has(m, "sniper") || Has(m, "marksman");
        else if (c == "Throwable")
            take = m == "grenade" || m == "c4" || m == "proximity mine" || m == "molotov" || m == "smoke" ||
            m == "gas" || m == "snowball" || m == "flare" || m == "petrol can";
        if (take) out.push_back(w);
    }
    return out;
}