// server.dll: file-scope registration objects (name, data/callback, help, flags) built by one of a few constructors,
// then FUN_c01700(destructor) is registered. One static object per function; names are shipped addresses.
// src: str "sv_crash_sentinel_filename"
typedef void (*PFN)();
// guess: ctor FUN_bda840
class CRegistration_bda840 { public: CRegistration_bda840(const char*, PFN, const char*, unsigned long long, PFN); ~CRegistration_bda840(); };
// guess: ctor FUN_bdabb0
class CRegistration_bdabb0 { public: CRegistration_bdabb0(const char*, const void*, const void*, unsigned long long, const void*); ~CRegistration_bdabb0(); };
// guess: ctor FUN_bdade0
class CRegistration_bdade0 { public: CRegistration_bdade0(const char*, const char*, int, const char*, PFN); ~CRegistration_bdade0(); };
extern const char g_data_c8cc30[];
extern const char g_data_c8cc32[];
extern const char g_data_c8ed78[];
extern const char g_data_d33a94[];
extern const char g_data_efcfa0[];
extern const char g_data_efd180[];
extern const char g_data_1183c88[];
extern const char g_data_1183c90[];
extern const char g_data_1183c98[];
extern const char g_data_1183ca0[];
extern void FUN_31b950();
extern void FUN_3f5c00();
extern void FUN_3f5e30();
extern void FUN_73af80();
extern void FUN_7d7f00();
extern void FUN_7db230();
extern void FUN_826150();
extern void FUN_846220();
extern void FUN_84c030();
extern void FUN_863a40();
extern void FUN_9285b0();
extern void FUN_944ca0();
extern void FUN_944fd0();
extern void FUN_94ad10();
extern void FUN_9e1900();
extern void FUN_9e1920();
extern void FUN_9e2100();
extern void FUN_9e2200();
extern void FUN_9e22f0();
extern void FUN_a18100();
extern void FUN_a18350();
extern void FUN_bb84f0();
static CRegistration_bdade0 g_FUN_03ca10("sv_crash_sentinel_filename", g_data_c8cc32, 0, "Filename of crash detection sentinel", FUN_31b950);
static CRegistration_bdade0 g_FUN_057460("phys_timescale", g_data_c8ed78, 0, "Scale time for physics", FUN_3f5c00);
static CRegistration_bdade0 g_FUN_0574f0("phys_parallel_islands", g_data_c8cc30, 0x2000, "Enable/Disable Parallel Island Solving", FUN_3f5e30);
static CRegistration_bdade0 g_FUN_062f00("save_maxarray_spew", g_data_d33a94, 0x80000, "Max number of array entries to spew when using SaveRestoreIO spewing.", FUN_73af80);
static CRegistration_bdade0 g_FUN_066a80("ai_debug_los", g_data_c8cc30, 0x4000, "NPC Line-Of-Sight debug mode. If 1, solid entities that block NPC LOC will be highlighted with white bounding boxes. If 2, it'll show non-solid entities that would do it if they were solid.", FUN_7d7f00);
static CRegistration_bda840 g_FUN_066af0("firetarget", FUN_7db230, 0, 0x4000, 0);
static CRegistration_bdabb0 g_FUN_066b40("ent_fire", g_data_1183c88, g_data_efd180, 0x8004000, g_data_1183c90);
static CRegistration_bdabb0 g_FUN_066be0("ent_fire_output", g_data_1183c98, g_data_efcfa0, 0x8004000, g_data_1183ca0);
static CRegistration_bda840 g_FUN_06b580("create_flashlight", FUN_826150, 0, 0x4000, 0);
static CRegistration_bdade0 g_FUN_06ea90("mapcyclefile", "mapcycle.txt", 0, "Name of the .txt file used to cycle the maps on multiplayer servers ", FUN_846220);
static CRegistration_bdade0 g_FUN_06f460("motdfile", "motd.txt", 0x80000, "The MOTD file to load.", FUN_84c030);
static CRegistration_bdade0 g_FUN_06f4b0("hostfile", "host.txt", 0x80000, "The HOST file to load.", FUN_84c030);
static CRegistration_bdade0 g_FUN_06fa70("mp_forcecamera", g_data_c8cc30, 0x2000, "Restricts spectator modes for dead players", FUN_863a40);
static CRegistration_bdade0 g_FUN_07ee90("prop_debug_vr_collision", g_data_c8cc30, 0x4000, "Highlights props based on their collision group: COLLISION_GROUP_PROPS(white), COLLISION_GROUP_PROPS_VR_INTERACTIVE_DEBRIS(green), COLLISION_GROUP_PROPS_VR_DEBRIS and will return to COLLISION_GROUP_PROPS_VR_INTERACTIVE_DEBRIS on sleeping(bright red), COLLISION_GROUP_PROPS_VR_DEBRIS permanently (dark red), COLLISION_GROUP_DEBRIS(blue), OTHER(grey)", FUN_9285b0);
static CRegistration_bda840 g_FUN_0803d0("scene_playvcd", FUN_944fd0, "Play the given VCD as an instanced scripted scene.", 0x4000, FUN_944ca0);
static CRegistration_bdade0 g_FUN_0818e0("sv_regeneration_force_on", g_data_c8cc30, 0x4000, "Cheat to test regenerative health systems", FUN_94ad10);
static CRegistration_bda840 g_FUN_08b990("nav_use_place", FUN_9e1920, "If used without arguments, all available Places will be listed. If a Place argument is given, the current Place is set.", 0x4004, FUN_9e1900);
static CRegistration_bda840 g_FUN_08bf80("nav_clear_attribute", FUN_9e2100, "Remove given nav attribute from all areas in the selected set.", 0x4000, FUN_bb84f0);
static CRegistration_bda840 g_FUN_08bfd0("nav_mark_attribute", FUN_9e2200, "Set nav attribute for all areas in the selected set.", 0x4000, FUN_bb84f0);
static CRegistration_bda840 g_FUN_08c020("nav_select_with_attribute", FUN_9e22f0, "Selects areas with the given attribute.", 0x4000, FUN_bb84f0);
static CRegistration_bda840 g_FUN_08e460("nav_merge_mesh", FUN_a18350, "Merges a saved selected set into the current mesh.", 0x4004, FUN_a18100);
