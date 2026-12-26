// The table of asset modifier types and the 55 objects that fill it when the module is loaded, server.dll and client.dll.
// src: strings and factory addresses in the 55 initializers from server.dll:0x883f0 and client.dll:0x5db70, same order in both
//      modules; the factories are recorded in econ_asset_modifier_factories.cpp. Class and object names are guesses.
// Built as one /GL source: every caller passes the same map, so the link removes that argument of Insert.
// CUtlStringMap::Insert (server.dll:0x9ca780, client.dll:0x920cd0, 523 B): real neighbour, does not match yet, no row.
// Open: shipped aligns the label behind EnsureCount to 16 bytes, this source does not; every instruction agrees.
// flags: --profile valve --toolset 14.29.30148 -- /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include
#include "source2/econ_asset_modifier_factory.h"
#include "source2/econ_asset_modifier_types.h"

// server.dll:0x88390, client.dll:0x5db10 (81 B)
CUtlStringMap<AssetModifierFactoryFn> g_mapAssetModifierFactories(false);

class CAssetModifierFactoryRegistration {
public:
    CAssetModifierFactoryRegistration(const char* pszType, AssetModifierFactoryFn pfnFactory) {
        g_mapAssetModifierFactories.Insert(pszType, pfnFactory);
    }
};

static CAssetModifierFactoryRegistration s_CActivityModifierRegistration("activity", CreateAssetModifier<CActivityModifier>);
static CAssetModifierFactoryRegistration s_CAnnouncerModifierRegistration("announcer", CreateAssetModifier<CAnnouncerModifier>);
static CAssetModifierFactoryRegistration s_CAnnouncerPreviewModifierRegistration("announcer_preview", CreateAssetModifier<CAnnouncerPreviewModifier>);
static CAssetModifierFactoryRegistration s_CHudSkinModifierRegistration("hud_skin", CreateAssetModifier<CHudSkinModifier>);
static CAssetModifierFactoryRegistration s_CAbilityNameModifierRegistration("ability_name", CreateAssetModifier<CAbilityNameModifier>);
static CAssetModifierFactoryRegistration s_CSoundModifierRegistration("sound", CreateAssetModifier<CSoundModifier>);
static CAssetModifierFactoryRegistration s_CSpeechModifierRegistration("speech", CreateAssetModifier<CSpeechModifier>);
static CAssetModifierFactoryRegistration s_CChatWheelModifierRegistration("chatwheel", CreateAssetModifier<CChatWheelModifier>);
static CAssetModifierFactoryRegistration s_CParticleModifierRegistration("particle", CreateAssetModifier<CParticleModifier>);
static CAssetModifierFactoryRegistration s_CParticleCreateModifierRegistration("particle_create", CreateAssetModifier<CParticleCreateModifier>);
static CAssetModifierFactoryRegistration s_CParticleSnapshotModifierRegistration("particle_snapshot", CreateAssetModifier<CParticleSnapshotModifier>);
static CAssetModifierFactoryRegistration s_CParticleControlPointModifierRegistration("particle_control_point", CreateAssetModifier<CParticleControlPointModifier>);
static CAssetModifierFactoryRegistration s_CParticleCombinedRegistration("particle_combined", CreateAssetModifier<CParticleCombined>);
static CAssetModifierFactoryRegistration s_CEntityModelModifierRegistration("entity_model", CreateAssetModifier<CEntityModelModifier>);
static CAssetModifierFactoryRegistration s_CEntityClientsideModelModifierRegistration("entity_clientside_model", CreateAssetModifier<CEntityClientsideModelModifier>);
static CAssetModifierFactoryRegistration s_CEntityScaleModifierRegistration("entity_scale", CreateAssetModifier<CEntityScaleModifier>);
static CAssetModifierFactoryRegistration s_CIconModifierRegistration("icon_replacement", CreateAssetModifier<CIconModifier>);
static CAssetModifierFactoryRegistration s_CIconModifier_HeroRegistration("icon_replacement_hero", CreateAssetModifier<CIconModifier_Hero>);
static CAssetModifierFactoryRegistration s_CIconModifier_HeroMinimapRegistration("icon_replacement_hero_minimap", CreateAssetModifier<CIconModifier_HeroMinimap>);
static CAssetModifierFactoryRegistration s_CInventoryIconModifierRegistration("inventory_icon", CreateAssetModifier<CInventoryIconModifier>);
static CAssetModifierFactoryRegistration s_CAbilityIconModifierRegistration("ability_icon", CreateAssetModifier<CAbilityIconModifier>);
static CAssetModifierFactoryRegistration s_CCourierModifierRegistration("courier", CreateAssetModifier<CCourierModifier>);
static CAssetModifierFactoryRegistration s_CCourierFlyingModifierRegistration("courier_flying", CreateAssetModifier<CCourierFlyingModifier>);
static CAssetModifierFactoryRegistration s_CHeroModelChangeModifierRegistration("hero_model_change", CreateAssetModifier<CHeroModelChangeModifier>);
static CAssetModifierFactoryRegistration s_CLoadingScreenModifierRegistration("loading_screen", CreateAssetModifier<CLoadingScreenModifier>);
static CAssetModifierFactoryRegistration s_CVersusScreenModifierRegistration("versus_screen", CreateAssetModifier<CVersusScreenModifier>);
static CAssetModifierFactoryRegistration s_CResponseCriteriaModifierRegistration("response_criteria", CreateAssetModifier<CResponseCriteriaModifier>);
static CAssetModifierFactoryRegistration s_CCustomKillEffectModifierRegistration("custom_kill_effect", CreateAssetModifier<CCustomKillEffectModifier>);
static CAssetModifierFactoryRegistration s_CHexModelModifierRegistration("hex_model", CreateAssetModifier<CHexModelModifier>);
static CAssetModifierFactoryRegistration s_CSoundscapeModifierRegistration("soundscape", CreateAssetModifier<CSoundscapeModifier>);
static CAssetModifierFactoryRegistration s_CWeatherModifierRegistration("weather", CreateAssetModifier<CWeatherModifier>);
static CAssetModifierFactoryRegistration s_CModelModifierRegistration("model", CreateAssetModifier<CModelModifier>);
static CAssetModifierFactoryRegistration s_CPortraitBackgroundModelModifierRegistration("portrait_background_model", CreateAssetModifier<CPortraitBackgroundModelModifier>);
static CAssetModifierFactoryRegistration s_CPortraitBackgroundLightModifierRegistration("portrait_background_light", CreateAssetModifier<CPortraitBackgroundLightModifier>);
static CAssetModifierFactoryRegistration s_CPortraitBackgroundCameraModifierRegistration("portrait_background_camera", CreateAssetModifier<CPortraitBackgroundCameraModifier>);
static CAssetModifierFactoryRegistration s_CPortraitBackgroundParticleModifierRegistration("portrait_background_particle", CreateAssetModifier<CPortraitBackgroundParticleModifier>);
static CAssetModifierFactoryRegistration s_CPortraitBackgroundMapModifierRegistration("portrait_background_map", CreateAssetModifier<CPortraitBackgroundMapModifier>);
static CAssetModifierFactoryRegistration s_CBuffModifierRegistration("buff_modifier", CreateAssetModifier<CBuffModifier>);
static CAssetModifierFactoryRegistration s_CCursorPackModifierRegistration("cursor_pack", CreateAssetModifier<CCursorPackModifier>);
static CAssetModifierFactoryRegistration s_CStrangeControlPointModifierRegistration("strange_control_point", CreateAssetModifier<CStrangeControlPointModifier>);
static CAssetModifierFactoryRegistration s_CPetModifierRegistration("pet", CreateAssetModifier<CPetModifier>);
static CAssetModifierFactoryRegistration s_CHealthBarModifierRegistration("healthbar_offset", CreateAssetModifier<CHealthBarModifier>);
static CAssetModifierFactoryRegistration s_CEntityHealthBarModifierRegistration("entity_healthbar_offset", CreateAssetModifier<CEntityHealthBarModifier>);
static CAssetModifierFactoryRegistration s_CPortraitModifier_GameRegistration("portrait_game", CreateAssetModifier<CPortraitModifier_Game>);
static CAssetModifierFactoryRegistration s_CAdditionalWearableModifierRegistration("additional_wearable", CreateAssetModifier<CAdditionalWearableModifier>);
static CAssetModifierFactoryRegistration s_CMapModifierRegistration("map_override", CreateAssetModifier<CMapModifier>);
static CAssetModifierFactoryRegistration s_CWeatherEffectModifierRegistration("weather_effect", CreateAssetModifier<CWeatherEffectModifier>);
static CAssetModifierFactoryRegistration s_CTerrainParticleEffectModifierRegistration("terrain_particle_effect", CreateAssetModifier<CTerrainParticleEffectModifier>);
static CAssetModifierFactoryRegistration s_CArcanaLevelModifierRegistration("arcana_level", CreateAssetModifier<CArcanaLevelModifier>);
static CAssetModifierFactoryRegistration s_CNamedValueModifierRegistration("named_value", CreateAssetModifier<CNamedValueModifier>);
static CAssetModifierFactoryRegistration s_CNPCMaterialOverrideModifierRegistration("npc_material_override", CreateAssetModifier<CNPCMaterialOverrideModifier>);
static CAssetModifierFactoryRegistration s_CSkinChangeModifierRegistration("model_skin", CreateAssetModifier<CSkinChangeModifier>);
static CAssetModifierFactoryRegistration s_CWaterMaterialOverrideModifierRegistration("water_material_override", CreateAssetModifier<CWaterMaterialOverrideModifier>);
static CAssetModifierFactoryRegistration s_CColorCorrectionMaterialOverrideModifierRegistration("color_correction_material_override", CreateAssetModifier<CColorCorrectionMaterialOverrideModifier>);
static CAssetModifierFactoryRegistration s_CDefaultIdleExpresionModifierRegistration("default_idle_expression", CreateAssetModifier<CDefaultIdleExpresionModifier>);
