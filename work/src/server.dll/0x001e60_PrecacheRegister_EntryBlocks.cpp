// Precache registration blocks of server.dll WITH resource entries: one dynamic initializer per block (each block
// came from its own translation unit; every member below is its own instantiation). Entry form and evidence:
// include/w218_precache_register.h (variant of include/w177_precache_register.h). The record contents (block
// name, manifest, __FILE__, __LINE__) are the .data records the initializers store into; global handle and getter
// names are placeholders derived from the resource and block names.
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.
#include "include/w218_precache_register.h"

// src: FUN_001e60 (server.dll 0x001e60, 215 B): unnamed block of point_clientui_world_text_panel.cpp line 50
// src: str "dev/panorama_world_panel_hint_ui.vmat"; record server.dll:0x11384c0
CStrongHandle<InfoForResourceTypeIMaterial2> g_hWorldPanelHintMaterial; // src: server.dll:0x126f0b8 (name guess)
inline const PrecacheList_t* PointClientUIWorldTextPanel_GetPrecacheList()
{
    static const PrecacheList_t s_List = { { PrecacheResource_t("dev/panorama_world_panel_hint_ui.vmat", &g_hWorldPanelHintMaterial) } };
    return &s_List;
}
PrecacheRegister_t g_PointClientUIWorldTextPanelPrecacheRegister = { nullptr, "GameStartup", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\point_clientui_world_text_panel.cpp", 50 };
PrecacheRegister_t* g_pPointClientUIWorldTextPanelPrecacheRegister = RegisterPrecacheList(&g_PointClientUIWorldTextPanelPrecacheRegister, PointClientUIWorldTextPanel_GetPrecacheList());

// src: FUN_038920 (server.dll 0x038920, 207 B): block "player_server" of dac_player.cpp line 5; str "player.ventr"
inline const PrecacheList_t* Player_GetPrecacheList()
{
    static const PrecacheList_t s_List = { { PrecacheResource_t("player.ventr") } };
    return &s_List;
}
PrecacheRegister_t g_PlayerPrecacheRegister = { "player_server", "GameSessionManifest_server", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\dac\\dac_player.cpp", 5 };
PrecacheRegister_t* g_pPlayerPrecacheRegister = RegisterPrecacheList(&g_PlayerPrecacheRegister, Player_GetPrecacheList());

// src: FUN_0525a0 (server.dll 0x0525a0, 215 B): unnamed block of env_time_of_day2.cpp line 28
// src: str "materials/skybox/sky_model.vmat"; record server.dll:0x1153218
CStrongHandle<InfoForResourceTypeIMaterial2> g_hSkyModelMaterial; // src: server.dll:0x12779d0 (name guess)
inline const PrecacheList_t* EnvTimeOfDay2_GetPrecacheList()
{
    static const PrecacheList_t s_List = { { PrecacheResource_t("materials/skybox/sky_model.vmat", &g_hSkyModelMaterial) } };
    return &s_List;
}
PrecacheRegister_t g_EnvTimeOfDay2PrecacheRegister = { nullptr, "GameStartup", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\env_time_of_day2.cpp", 28 };
PrecacheRegister_t* g_pEnvTimeOfDay2PrecacheRegister = RegisterPrecacheList(&g_EnvTimeOfDay2PrecacheRegister, EnvTimeOfDay2_GetPrecacheList());

// src: FUN_0572d0 (server.dll 0x0572d0, 331 B): block "PhysicsGameSystemManifest_server" of physicsgamesystem.cpp line 120
inline const PrecacheList_t* PhysicsGameSystemManifest_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {
        PrecacheResource_t("materials/tools/show_collision_geometry_wire_nodepth.vmat"),
        PrecacheResource_t("materials/physics/wireframe_basic.vmat"),
        PrecacheResource_t("materials/physics/wireframe_hidden.vmat"),
        PrecacheResource_t("materials/physics/flat_basic.vmat") } };
    return &s_List;
}
PrecacheRegister_t g_PhysicsGameSystemManifestPrecacheRegister = { "PhysicsGameSystemManifest_server", nullptr, nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\physicsgamesystem.cpp", 120 };
PrecacheRegister_t* g_pPhysicsGameSystemManifestPrecacheRegister = RegisterPrecacheList(&g_PhysicsGameSystemManifestPrecacheRegister, PhysicsGameSystemManifest_GetPrecacheList());

// src: FUN_0666b0 (server.dll 0x0666b0, 265 B): block "BaseEntity" of baseentity.cpp line 112
CStrongHandle<InfoForResourceTypeIMaterial2> g_hShowCollisionGeometryWireMaterial; // src: server.dll:0x127c1d8 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hShowCollisionGeometryMaterial;     // src: server.dll:0x127c268 (name guess)
inline const PrecacheList_t* BaseEntity_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {
        PrecacheResource_t("materials/tools/show_collision_geometry_wire.vmat", &g_hShowCollisionGeometryWireMaterial),
        PrecacheResource_t("materials/tools/show_collision_geometry.vmat", &g_hShowCollisionGeometryMaterial) } };
    return &s_List;
}
PrecacheRegister_t g_BaseEntityPrecacheRegister = { "BaseEntity", "GameStartup", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\baseentity.cpp", 112 };
PrecacheRegister_t* g_pBaseEntityPrecacheRegister = RegisterPrecacheList(&g_BaseEntityPrecacheRegister, BaseEntity_GetPrecacheList());

// src: FUN_07b9c0 (server.dll 0x07b9c0, 207 B): block "spraycan_server" of player.cpp line 7214; str "spraycan.ventr"
inline const PrecacheList_t* Spraycan_GetPrecacheList()
{
    static const PrecacheList_t s_List = { { PrecacheResource_t("spraycan.ventr") } };
    return &s_List;
}
PrecacheRegister_t g_SpraycanPrecacheRegister = { "spraycan_server", "GameSessionManifest_server", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\player.cpp", 7214 };
PrecacheRegister_t* g_pSpraycanPrecacheRegister = RegisterPrecacheList(&g_SpraycanPrecacheRegister, Spraycan_GetPrecacheList());

// src: FUN_07d9d0 (server.dll 0x07d9d0, 207 B): block "PrecacheTest2" of precache_register.cpp line 26
inline const PrecacheList_t* PrecacheTest2_GetPrecacheList()
{
    static const PrecacheList_t s_List = { { PrecacheResource_t("materials/correction/ghost.vtex") } };
    return &s_List;
}
PrecacheRegister_t g_PrecacheTest2PrecacheRegister = { "PrecacheTest2", nullptr, nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\precache_register.cpp", 26 };
PrecacheRegister_t* g_pPrecacheTest2PrecacheRegister = RegisterPrecacheList(&g_PrecacheTest2PrecacheRegister, PrecacheTest2_GetPrecacheList());

// src: FUN_07dac0 (server.dll 0x07dac0, 207 B): block "PrecacheTest3" of precache_register.cpp line 32
inline const PrecacheList_t* PrecacheTest3_GetPrecacheList()
{
    static const PrecacheList_t s_List = { { PrecacheResource_t("materials/correction/infected.vtex") } };
    return &s_List;
}
PrecacheRegister_t g_PrecacheTest3PrecacheRegister = { "PrecacheTest3", nullptr, nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\precache_register.cpp", 32 };
PrecacheRegister_t* g_pPrecacheTest3PrecacheRegister = RegisterPrecacheList(&g_PrecacheTest3PrecacheRegister, PrecacheTest3_GetPrecacheList());

// src: FUN_07dbb0 (server.dll 0x07dbb0, 372 B): block "PrecacheTest" (manifest "PrecacheTest_server") of
//      precache_register.cpp line 38; the second entry names block "PrecacheTest2" (flag byte 1)
inline const PrecacheList_t* PrecacheTest_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {
        PrecacheResource_t("materials/correction/cc_c1_main.vtex"),
        PrecacheResource_t("PrecacheTest2", true),
        PrecacheResource_t("precacheTest3.vrnmd"),
        PrecacheResource_t("effects/fleck_wood2.vmat"),
        PrecacheResource_t("entityflame.ventr") } };
    return &s_List;
}
PrecacheRegister_t g_PrecacheTestPrecacheRegister = { "PrecacheTest", "PrecacheTest_server", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\precache_register.cpp", 38 };
PrecacheRegister_t* g_pPrecacheTestPrecacheRegister = RegisterPrecacheList(&g_PrecacheTestPrecacheRegister, PrecacheTest_GetPrecacheList());

// src: FUN_08a190 (server.dll 0x08a190, 207 B): block "wearable_item_server" of econ_wearable.cpp line 34
inline const PrecacheList_t* WearableItem_GetPrecacheList()
{
    static const PrecacheList_t s_List = { { PrecacheResource_t("wearable_item.ventr") } };
    return &s_List;
}
PrecacheRegister_t g_WearableItemPrecacheRegister = { "wearable_item_server", "GameSessionManifest_server", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\econ\\econ_wearable.cpp", 34 };
PrecacheRegister_t* g_pWearableItemPrecacheRegister = RegisterPrecacheList(&g_WearableItemPrecacheRegister, WearableItem_GetPrecacheList());
