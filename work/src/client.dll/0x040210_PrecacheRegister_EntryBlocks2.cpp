// Precache registration blocks of client.dll WITH resource entries that work/src/client.dll/0x001590_PrecacheRegister_EntryBlocks.cpp
// does not cover: two blocks that list one material twice with two different global handles (name kept in one register), and
// five large blocks whose list-building and registration sit in an out-of-line function that a 21-byte dynamic initializer calls
// and stores the returned record pointer from (client.dll 0x010b10, 0x034e50, 0x035b30, 0x038750, 0x03d1e0).
// That out-of-line callee is the evidence for the form used here: each block is ONE function that builds its static
// std::initializer_list and registers it, returning the record (the compiler inlines it for small blocks, which gives the same
// bytes as the two-function form of the file above, and keeps it out of line for the large ones).
// Entry form and record layout: work/src/server.dll/include/w218_precache_register.h. Record contents (block name, manifest,
// __FILE__, __LINE__) are the client .data records the functions store into; handle, function and global names are guesses
// derived from the resource and block names.
// Recipe: game area (client.dll < 0xa44650). The block rows were recorded on 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast
// and are byte-identical on 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast, the recipe the handle destructors are recorded on.
#include "../server.dll/include/w218_precache_register.h"
// src: FUN_040210 (client.dll 0x040210, 263 B): block "_BaseEntity" of c_baseentity.cpp line 87; record client.dll:0x108a848
CStrongHandle<InfoForResourceTypeIMaterial2> g_hShowCollisionGeometryWire; // src: client.dll:0x11580e8 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hShowCollisionGeometryWire2; // src: client.dll:0x1158178 (name guess)
PrecacheRegister_t g_BaseEntityPrecacheRegister = { "_BaseEntity", "GameStartup", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\c_baseentity.cpp", 87 };
inline PrecacheRegister_t* BaseEntity_RegisterPrecacheList()
{
    static const PrecacheList_t s_List = { {
        PrecacheResource_t("materials/tools/show_collision_geometry_wire.vmat", &g_hShowCollisionGeometryWire),
        PrecacheResource_t("materials/tools/show_collision_geometry_wire.vmat", &g_hShowCollisionGeometryWire2) } };
    return RegisterPrecacheList(&g_BaseEntityPrecacheRegister, &s_List);
}
PrecacheRegister_t* g_pBaseEntityPrecacheRegister = BaseEntity_RegisterPrecacheList();

// src: FUN_047610 (client.dll 0x047610, 263 B): block "PrecacheGlowAssets_client" of clientglowproperty.cpp line 19; record client.dll:0x1094060
CStrongHandle<InfoForResourceTypeIMaterial2> g_hGlowAssetsGlowproperty; // src: client.dll:0x115bfe8 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hGlowAssetsGlowproperty2; // src: client.dll:0x115c078 (name guess)
PrecacheRegister_t g_PrecacheGlowAssetsPrecacheRegister = { "PrecacheGlowAssets_client", "GameSessionManifest_client", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\clientglowproperty.cpp", 19 };
inline PrecacheRegister_t* PrecacheGlowAssets_RegisterPrecacheList()
{
    static const PrecacheList_t s_List = { {
        PrecacheResource_t("materials/dev/glowproperty.vmat", &g_hGlowAssetsGlowproperty),
        PrecacheResource_t("materials/dev/glowproperty.vmat", &g_hGlowAssetsGlowproperty2) } };
    return RegisterPrecacheList(&g_PrecacheGlowAssetsPrecacheRegister, &s_List);
}
PrecacheRegister_t* g_pPrecacheGlowAssetsPrecacheRegister = PrecacheGlowAssets_RegisterPrecacheList();

// src: FUN_14e1d0 (client.dll 0x14e1d0, 1324 B): block "PrecacheDACHUD_client" of dac_ui_hud.cpp line 325; record client.dll:0x1052dc0
PrecacheRegister_t g_PrecacheDACHUDPrecacheRegister = { "PrecacheDACHUD_client", "GameSessionManifest_client", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\dac\\panorama\\dac_ui_hud.cpp", 325 };
inline PrecacheRegister_t* PrecacheDACHUD_RegisterPrecacheList()
{
    static const PrecacheList_t s_List = { {
        PrecacheResource_t("particles/ui/shop/ui_shop_gold_gain.vpcf"),
        PrecacheResource_t("particles/ui/xp/ui_xp_lvlup.vpcf"),
        PrecacheResource_t("particles/ui/xp/ui_xp_invest.vpcf"),
        PrecacheResource_t("particles/ui/shop/ui_shop_sell.vpcf"),
        PrecacheResource_t("particles/ui/end_of_round/defeat/eor_defeat_unit_01.vpcf"),
        PrecacheResource_t("particles/ui/end_of_round/defeat/eor_defeat_unit_02.vpcf"),
        PrecacheResource_t("particles/ui/end_of_round/defeat/eor_defeat_unit_03.vpcf"),
        PrecacheResource_t("particles/items/vicious_intent/eog_vicious_intent_unit.vpcf"),
        PrecacheResource_t("particles/ui/end_of_round/defeat/eor_defeat_proj.vpcf"),
        PrecacheResource_t("particles/ui/end_of_round/victory/eor_victory.vpcf"),
        PrecacheResource_t("particles/ui/selection/board_selection.vpcf"),
        PrecacheResource_t("particles/ui/selection/bench_selection.vpcf"),
        PrecacheResource_t("particles/gameplay/synergy/synergy_highlight.vpcf"),
        PrecacheResource_t("particles/gameplay/synergy/synergy_highlight_bench.vpcf"),
        PrecacheResource_t("particles/gameplay/synergy/synergy_highlight_bench_surplus.vpcf"),
        PrecacheResource_t("particles/ui/timer/ui_timer_ticks.vpcf"),
        PrecacheResource_t("particles/ui/bench/ui_bench_hero_psst.vpcf"),
        PrecacheResource_t("particles/ui/end_of_round/victory/eor_victory_proj.vpcf"),
        PrecacheResource_t("particles/generic_hero_status/hero_levelup_2.vpcf"),
        PrecacheResource_t("particles/generic_hero_status/hero_levelup_3.vpcf"),
        PrecacheResource_t("particles/ui/end_of_round/victory/eor_victory_hero.vpcf"),
        PrecacheResource_t("particles/fluff/yo/fluff_yo.vpcf"),
        PrecacheResource_t("particles/ui/end_of_round/exit_tp/exit_tp.vpcf"),
        PrecacheResource_t("particles/ui/bench/receive_duos_unit.vpcf"),
        PrecacheResource_t("particles/ui/end_of_round/defeat/eor_defeat_heartbreak0.vpcf"),
        PrecacheResource_t("particles/ui/end_of_round/defeat/eor_defeat_heartbreak1.vpcf"),
        PrecacheResource_t("particles/ui/end_of_round/defeat/eor_defeat_heartbreak2.vpcf"),
        PrecacheResource_t("particles/ui/end_of_round/defeat/eor_defeat_heartbreak3.vpcf"),
        PrecacheResource_t("particles/ui/end_of_round/eor_gold_fountain.vpcf") } };
    return RegisterPrecacheList(&g_PrecacheDACHUDPrecacheRegister, &s_List);
}
PrecacheRegister_t* g_pPrecacheDACHUDPrecacheRegister = PrecacheDACHUD_RegisterPrecacheList();

// src: FUN_64e3d0 (client.dll 0x64e3d0, 844 B): block "PrecacheDACClientInput_client" of dac_clientinput.cpp line 37; record client.dll:0x107f388
PrecacheRegister_t g_PrecacheDACClientInputPrecacheRegister = { "PrecacheDACClientInput_client", "GameSessionManifest_client", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\dac\\dac_clientinput.cpp", 37 };
inline PrecacheRegister_t* PrecacheDACClientInput_RegisterPrecacheList()
{
    static const PrecacheList_t s_List = { {
        PrecacheResource_t("particles/ui/selection/selection_grid_origin.vpcf"),
        PrecacheResource_t("particles/ui/selection/selection_grid.vpcf"),
        PrecacheResource_t("particles/ui/selection/grid_highlight.vpcf"),
        PrecacheResource_t("particles/ui/selection/selection_hover.vpcf"),
        PrecacheResource_t("particles/ui/items/generic/ui_item_assign.vpcf"),
        PrecacheResource_t("particles/ui/selection/selection_drag.vpcf"),
        PrecacheResource_t("particles/ui/selection/selection_drag_source.vpcf"),
        PrecacheResource_t("particles/ui/selection/selection_drag_target.vpcf"),
        PrecacheResource_t("particles/ui/selection/selection_directional.vpcf"),
        PrecacheResource_t("particles/ui/selection/selection_directional_target.vpcf"),
        PrecacheResource_t("particles/ui/selection/selection_bench.vpcf"),
        PrecacheResource_t("particles/gameplay/synergy/synergy_placement.vpcf"),
        PrecacheResource_t("particles/ui/selection/board_placement_hover.vpcf"),
        PrecacheResource_t("particles/ui/selection/grid.vpcf"),
        PrecacheResource_t("particles/ui/selection/grid_range_bonus.vpcf"),
        PrecacheResource_t("particles/board_sprays/boardspray_placement.vpcf"),
        PrecacheResource_t("particles/props_gameplay/map_prop_clicked.vpcf") } };
    return RegisterPrecacheList(&g_PrecacheDACClientInputPrecacheRegister, &s_List);
}
PrecacheRegister_t* g_pPrecacheDACClientInputPrecacheRegister = PrecacheDACClientInput_RegisterPrecacheList();

// src: FUN_6676c0 (client.dll 0x6676c0, 1324 B): block "PrecacheDACClientSimulation_client" of dac_clientsimulation.cpp line 63; record client.dll:0x107f818
PrecacheRegister_t g_PrecacheDACClientSimulationPrecacheRegister = { "PrecacheDACClientSimulation_client", "GameSessionManifest_client", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\dac\\dac_clientsimulation.cpp", 63 };
inline PrecacheRegister_t* PrecacheDACClientSimulation_RegisterPrecacheList()
{
    static const PrecacheList_t s_List = { {
        PrecacheResource_t("particles/units/heroes/hero_drow/drow_base_attack.vpcf"),
        PrecacheResource_t("particles/msg_fx/msg_damage_numbers_outgoing.vpcf"),
        PrecacheResource_t("particles/msg_fx/msg_damage_numbers_incoming.vpcf"),
        PrecacheResource_t("particles/msg_fx/msg_crit.vpcf"),
        PrecacheResource_t("particles/msg_fx/msg_evade.vpcf"),
        PrecacheResource_t("particles/msg_fx/msg_miss.vpcf"),
        PrecacheResource_t("particles/msg_fx/msg_block.vpcf"),
        PrecacheResource_t("particles/msg_fx/msg_synergy_numbers_totes_final.vpcf"),
        PrecacheResource_t("particles/msg_fx/msg_death.vpcf"),
        PrecacheResource_t("particles/generic_hero_status/hero_levelup.vpcf"),
        PrecacheResource_t("models/props_winter/present_centered.vmdl"),
        PrecacheResource_t("particles/generic_gameplay/generic_slowed_cold.vpcf"),
        PrecacheResource_t("particles/generic_gameplay/generic_manaburn.vpcf"),
        PrecacheResource_t("particles/ui/selection/board_placement.vpcf"),
        PrecacheResource_t("particles/ui/selection/board_placement_overfill.vpcf"),
        PrecacheResource_t("particles/ui/selection/selection_overfill_grid.vpcf"),
        PrecacheResource_t("particles/ui/selection/board_placement_underfill.vpcf"),
        PrecacheResource_t("particles/ui/shop/ui_shop_hero_combine.vpcf"),
        PrecacheResource_t("particles/ui/shop/ui_shop_hero_combine_preview.vpcf"),
        PrecacheResource_t("particles/ui/shop/ui_shop_hero_hover.vpcf"),
        PrecacheResource_t("particles/ui/shop/ui_shop_hero_purchase.vpcf"),
        PrecacheResource_t("particles/ui/selection/ui_bench_ready.vpcf"),
        PrecacheResource_t("particles/ui/bench/ui_bench_hero_psst.vpcf"),
        PrecacheResource_t("particles/gameplay/synergy/dwarf/dwarf_target.vpcf"),
        PrecacheResource_t("particles/gameplay/synergy/druids/druids.vpcf"),
        PrecacheResource_t("particles/items/soul_sucking_syphon/soul_syphon.vpcf"),
        PrecacheResource_t("particles/items/brooch_of_the_aggressor/brooch_aggressor.vpcf"),
        PrecacheResource_t("particles/items/purge_the_unclean/purge_unclean.vpcf"),
        PrecacheResource_t("particles/items/unstable_reactor/unstable_reactor.vpcf") } };
    return RegisterPrecacheList(&g_PrecacheDACClientSimulationPrecacheRegister, &s_List);
}
PrecacheRegister_t* g_pPrecacheDACClientSimulationPrecacheRegister = PrecacheDACClientSimulation_RegisterPrecacheList();

// src: FUN_6bd260 (client.dll 0x6bd260, 2507 B): block "StatusEffectProxyManifest" of dac_material_proxies.cpp line 13; record client.dll:0x107fb48
// One array of 49 strong texture handles, client.dll:0x115e710..0x115e898: the shipped binary destroys it with a single
// atexit destructor that walks 49 elements backwards (client.dll 0xc77dd0, 166 B) and has no per-handle destructor,
// and the block lists element 48 between elements 44 and 45, so the entries index the array (most likely by a status
// effect enumeration whose names did not survive; the indices are written as numbers).
CStrongHandle<InfoForResourceTypeCTextureBase> g_hStatusEffectTextures[49]; // src: client.dll:0x115e710 (name guess)
CStrongHandle<InfoForResourceTypeCTextureBase> g_hBlankmasks1; // src: client.dll:0x11538c8 (name guess)
PrecacheRegister_t g_StatusEffectProxyManifestPrecacheRegister = { "StatusEffectProxyManifest", "GameStartup", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\dac\\dac_material_proxies.cpp", 13 };
inline PrecacheRegister_t* StatusEffectProxyManifest_RegisterPrecacheList()
{
    static const PrecacheList_t s_List = { {
        PrecacheResource_t("materials/models/heroes/statuseffects/frozen.vtex", &g_hStatusEffectTextures[0]),
        PrecacheResource_t("materials/models/heroes/statuseffects/frozen.vtex", &g_hStatusEffectTextures[1]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_frost.vtex", &g_hStatusEffectTextures[2]),
        PrecacheResource_t("materials/models/heroes/statuseffects/electric.vtex", &g_hStatusEffectTextures[3]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_banegrip.vtex", &g_hStatusEffectTextures[4]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_electrical.vtex", &g_hStatusEffectTextures[5]),
        PrecacheResource_t("materials/models/heroes/statuseffects/rupture.vtex", &g_hStatusEffectTextures[6]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_rupture.vtex", &g_hStatusEffectTextures[7]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_illusion.vtex", &g_hStatusEffectTextures[8]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_goldenglow.vtex", &g_hStatusEffectTextures[9]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_goldenglow2.vtex", &g_hStatusEffectTextures[10]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_icechrome.vtex", &g_hStatusEffectTextures[11]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_redchrome.vtex", &g_hStatusEffectTextures[12]),
        PrecacheResource_t("materials/models/heroes/statuseffects/burning.vtex", &g_hStatusEffectTextures[13]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_morphling1.vtex", &g_hStatusEffectTextures[14]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_morphling2.vtex", &g_hStatusEffectTextures[15]),
        PrecacheResource_t("materials/models/heroes/statuseffects/shadow_shackle.vtex", &g_hStatusEffectTextures[16]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_maledict.vtex", &g_hStatusEffectTextures[17]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_desat.vtex", &g_hStatusEffectTextures[18]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_desat_huskar.vtex", &g_hStatusEffectTextures[19]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_gods_strength.vtex", &g_hStatusEffectTextures[20]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_blur.vtex", &g_hStatusEffectTextures[21]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_dust.vtex", &g_hStatusEffectTextures[22]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_item_view.vtex", &g_hStatusEffectTextures[23]),
        PrecacheResource_t("materials/models/heroes/statuseffects/stone_status.vtex", &g_hStatusEffectTextures[24]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_inversion.vtex", &g_hStatusEffectTextures[25]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_duel.vtex", &g_hStatusEffectTextures[26]),
        PrecacheResource_t("materials/models/heroes/statuseffects/mossy_stone_status.vtex", &g_hStatusEffectTextures[27]),
        PrecacheResource_t("materials/models/heroes/statuseffects/compendium_2014_stone.vtex", &g_hStatusEffectTextures[28]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_c2014_radiant.vtex", &g_hStatusEffectTextures[29]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_c2014_dire.vtex", &g_hStatusEffectTextures[30]),
        PrecacheResource_t("materials/models/heroes/statuseffects/statue_frosty_rad.vtex", &g_hStatusEffectTextures[31]),
        PrecacheResource_t("materials/models/heroes/statuseffects/statue_frosty_dire.vtex", &g_hStatusEffectTextures[32]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_frosty_effigy_radiant.vtex", &g_hStatusEffectTextures[33]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_frosty_effigy_dire.vtex", &g_hStatusEffectTextures[34]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_jade_stone.vtex", &g_hStatusEffectTextures[35]),
        PrecacheResource_t("materials/models/heroes/statuseffects/gold_statue.vtex", &g_hStatusEffectTextures[36]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_goldenmetal.vtex", &g_hStatusEffectTextures[37]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_specgoldenmetal.vtex", &g_hStatusEffectTextures[38]),
        PrecacheResource_t("materials/models/heroes/statuseffects/jade_statue.vtex", &g_hStatusEffectTextures[39]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_jade_stone_dire.vtex", &g_hStatusEffectTextures[40]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_c2015_radiant.vtex", &g_hStatusEffectTextures[41]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_c2015_dire.vtex", &g_hStatusEffectTextures[42]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_c2015_lvl2_radiant.vtex", &g_hStatusEffectTextures[43]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_c2015_lvl2_dire.vtex", &g_hStatusEffectTextures[44]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_savage_roar.vtex", &g_hStatusEffectTextures[48]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_burning.vtex", &g_hStatusEffectTextures[45]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_frosty_effigy_radiant_2d.vtex", &g_hStatusEffectTextures[46]),
        PrecacheResource_t("materials/models/heroes/statuseffects/colorwarp_frosty_effigy_dire_2d.vtex", &g_hStatusEffectTextures[47]),
        PrecacheResource_t("materials/models/heroes/statuseffects/blankmasks1.vtex", &g_hBlankmasks1) } };
    return RegisterPrecacheList(&g_StatusEffectProxyManifestPrecacheRegister, &s_List);
}
PrecacheRegister_t* g_pStatusEffectProxyManifestPrecacheRegister = StatusEffectProxyManifest_RegisterPrecacheList();

// src: FUN_75cd80 (client.dll 0x75cd80, 1057 B): block "RenderingPipelineDotaSharedManifest" of renderingpipeline_dota_shared.cpp line 52; record client.dll:0x10851a8
CStrongHandle<InfoForResourceTypeCTextureBase> g_hRenderingPipelineFlatNormal; // src: client.dll:0x1155958 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hDeferredPostProcess; // src: client.dll:0x11559e8 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hFxaa; // src: client.dll:0x1155a78 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hUpsample; // src: client.dll:0x1155b08 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hSsao; // src: client.dll:0x1155b98 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hVisualizeDepth; // src: client.dll:0x1155c28 (name guess)
CStrongHandle<InfoForResourceTypeCTextureBase> g_hFowToolsMask; // src: client.dll:0x1155cb8 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hDesaturate; // src: client.dll:0x1155d48 (name guess)
CStrongHandle<InfoForResourceTypeCTextureBase> g_hFullyLitLightingBuffer; // src: client.dll:0x1155dd8 (name guess)
CStrongHandle<InfoForResourceTypeCTextureBase> g_hIdentitylightwarp; // src: client.dll:0x1155e68 (name guess)
CStrongHandle<InfoForResourceTypeCTextureBase> g_hRgbtograyscale; // src: client.dll:0x1155ef8 (name guess)
CStrongHandle<InfoForResourceTypeCTextureBase> g_hPrimaryWhiteColor; // src: client.dll:0x1155f88 (name guess)
CStrongHandle<InfoForResourceTypeCTextureBase> g_hPrimaryBlackColorAlpha0; // src: client.dll:0x1156018 (name guess)
CStrongHandle<InfoForResourceTypeCTextureBase> g_hWarptogray50; // src: client.dll:0x11560a8 (name guess)
CStrongHandle<InfoForResourceTypeCTextureBase> g_hWireframeWarp; // src: client.dll:0x1156138 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hSimpleDownsample; // src: client.dll:0x11561c8 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hFlowMapPreview; // src: client.dll:0x1156258 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hRadialDistortion; // src: client.dll:0x11562e8 (name guess)
CStrongHandle<InfoForResourceTypeIMaterial2> g_hRadialDistortionAlpha; // src: client.dll:0x1156378 (name guess)
PrecacheRegister_t g_RenderingPipelineDotaSharedManifestPrecacheRegister = { "RenderingPipelineDotaSharedManifest", nullptr, nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\renderingpipeline_dota_shared.cpp", 52 };
inline PrecacheRegister_t* RenderingPipelineDotaSharedManifest_RegisterPrecacheList()
{
    static const PrecacheList_t s_List = { {
        PrecacheResource_t("materials/dev/flat_normal.vtex", &g_hRenderingPipelineFlatNormal),
        PrecacheResource_t("materials/dev/deferred_post_process.vmat", &g_hDeferredPostProcess),
        PrecacheResource_t("materials/dev/fxaa.vmat", &g_hFxaa),
        PrecacheResource_t("materials/dev/upsample.vmat", &g_hUpsample),
        PrecacheResource_t("materials/dev/ssao.vmat", &g_hSsao),
        PrecacheResource_t("materials/dev/visualize_depth.vmat", &g_hVisualizeDepth),
        PrecacheResource_t("materials/dev/fow_tools_mask.vtex", &g_hFowToolsMask),
        PrecacheResource_t("materials/dev/desaturate.vmat", &g_hDesaturate),
        PrecacheResource_t("materials/dev/fully_lit_lighting_buffer.vtex", &g_hFullyLitLightingBuffer),
        PrecacheResource_t("materials/dev/identitylightwarp.vtex", &g_hIdentitylightwarp),
        PrecacheResource_t("materials/dev/rgbtograyscale.vtex", &g_hRgbtograyscale),
        PrecacheResource_t("materials/dev/primary_white_color.vtex", &g_hPrimaryWhiteColor),
        PrecacheResource_t("materials/dev/primary_black_color_alpha0.vtex", &g_hPrimaryBlackColorAlpha0),
        PrecacheResource_t("materials/dev/warptogray50.vtex", &g_hWarptogray50),
        PrecacheResource_t("materials/dev/wireframe_warp.vtex", &g_hWireframeWarp),
        PrecacheResource_t("materials/dev/simple_downsample.vmat", &g_hSimpleDownsample),
        PrecacheResource_t("materials/dev/flow_map_preview.vmat", &g_hFlowMapPreview),
        PrecacheResource_t("materials/dev/radial_distortion.vmat", &g_hRadialDistortion),
        PrecacheResource_t("materials/dev/radial_distortion_alpha.vmat", &g_hRadialDistortionAlpha) } };
    return RegisterPrecacheList(&g_RenderingPipelineDotaSharedManifestPrecacheRegister, &s_List);
}
PrecacheRegister_t* g_pRenderingPipelineDotaSharedManifestPrecacheRegister = RenderingPipelineDotaSharedManifest_RegisterPrecacheList();
