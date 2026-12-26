// src: str (designer / class / description strings of 63 client.dll entity classes; each class info names its class);
//      disasm client.dll:0x001cb0 (587 B), 0x02d050, 0x9824e0.
// Entity class registrations in the shared-header form (source2/entity_class_init.h), one block per class in
// address order: the class info (designer name, C++ name, description, schema binding, data description map; a base
// class whose info is expanded in its derived classes' getters is given first) and the getter. A getter that only
// its own cache-pointer initialiser calls is expanded there (IMPLEMENT_ENTITY_CLASS: the initialiser is the shipped
// function); the others stay out of line and their 21-byte initialisers are in entity_class_instances_client.cpp.
// The classes of this source have no recorded data description; their maps are declared at namespace scope under
// guessed names (g_<class>_DataDescMap) until the classes are declared.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class C_BaseModelEntity;
class C_PointClientUIDialog;
class C_PointClientUIHUD;
class C_BaseEntity;
class C_EnvClock;
class C_EnvCombinedLightProbeVolume;
class C_EnvCubemap;
class C_EnvCubemapFog;
class C_EnvLightProbeVolume;
class C_EnvTimeOfDay2;
class C_TonemapController2;
class C_EnvVolumetricFogController;
class C_EnvVolumetricFogVolume;
class C_InfoVisibilityBox;
class C_LightSpotEntity;
class C_LightOrthoEntity;
class C_LightDirectionalEntity;
class C_PointCamera;
class C_EnvDetailController;
class C_PoseController;
class C_SpriteOriented;
class C_BaseDoor;
class C_ColorCorrection;
class C_EntityFlame;
class C_EnvProjectedTexture;
class C_FuncCombineBarrier;
class C_FuncElectrifiedVolume;
class C_PhysBox;
class C_PlayerResource;
class C_PostProcessController;
class C_Team;
class C_TriggerCamera;
class C_PathParticleRope;
class C_SkyCamera;
class CViewAngleAnimation;
class CInfoDynamicShadowHintBox;
class C_BaseFlex;
class C_DAC_Wearable;
class C_MaterialModifyControl;
class C_RagdollManager;
class C_ShadowControl;
class C_PointHMDAnchor;
class C_PointValueRemapper;
class C_PointWorldText;
class C_SoundOpvarSetPointEntity;
class C_SoundOpvarSetOBBEntity;
class C_EnvWind;
class C_EconEntity;
class C_TFWearableItem;
class C_EnvDeferredLight;
class C_EnvCubemapBox;
class C_TonemapController2Alias_env_tonemap_controller2;
class C_FogController;
class CInfoWorldLayer;
class C_GameRulesProxy;
class C_EnvWindClientside;
class C_TintController;
class C_EnvDeferredLightClientOnly;
class C_GlobalLight;
class C_DAC_Underlord;
class C_DacShadowmapBoundary;
class C_DACGameRulesProxy;
class C_GenericFlexCyclerAlias_cycler;
class C_PointHMDAnchorOverride;
class C_BaseAttributableItem;
class C_DOTA_LightInfo;

template <> ScriptClassDesc_t* GetScriptDesc<C_BaseModelEntity>(); // src: client.dll:0x2fb400 (script description getter of C_BaseModelEntity)
template <> ScriptClassDesc_t* GetScriptDesc<C_BaseEntity>(); // src: client.dll:0x2fdfc0 (script description getter of C_BaseEntity)
template <> ScriptClassDesc_t* GetScriptDesc<C_EnvTimeOfDay2>(); // src: client.dll:0x27c390 (script description getter of C_EnvTimeOfDay2)
template <> ScriptClassDesc_t* GetScriptDesc<C_BaseFlex>(); // src: client.dll:0x2fe8d0 (script description getter of C_BaseFlex)
template <> ScriptClassDesc_t* GetScriptDesc<C_PointWorldText>(); // src: client.dll:0x87dea0 (script description getter of C_PointWorldText)
template <> ScriptClassDesc_t* GetScriptDesc<CInfoWorldLayer>(); // src: client.dll:0x28d740 (script description getter of CInfoWorldLayer)

namespace ClientEntityClassInit {
using namespace EntityClassInit;

DECLARE_ENTITY_CLASS_INFO(C_BaseClientUIEntity); // src: client.dll:0x074150 (class info getter of C_BaseClientUIEntity, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(C_BaseEntity); // src: client.dll:0x090ac0 (class info getter of C_BaseEntity, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(C_LightEntity); // src: client.dll:0x28dab0 (class info getter of C_LightEntity, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(C_Sprite); // src: client.dll:0x29e3a0 (class info getter of C_Sprite, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(C_BaseToggle); // src: client.dll:0x290930 (class info getter of C_BaseToggle, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(C_ModelPointEntity); // src: client.dll:0x302d80 (class info getter of C_ModelPointEntity, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(C_FuncBrush); // src: client.dll:0x304c80 (class info getter of C_FuncBrush, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(C_Breakable); // src: client.dll:0x3059a0 (class info getter of C_Breakable, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CInfoDynamicShadowHint); // src: client.dll:0x3131b0 (class info getter of CInfoDynamicShadowHint, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(C_EconWearable); // src: client.dll:0x61c3a0 (class info getter of C_EconWearable, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(C_SoundOpvarSetAABBEntity); // src: client.dll:0x896fa0 (class info getter of C_SoundOpvarSetAABBEntity, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(C_BaseFlex); // src: client.dll:0x2fbfa0 (class info getter of C_BaseFlex, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(C_GenericFlexCycler); // src: client.dll:0x30e730 (class info getter of C_GenericFlexCycler, out of line in the shipped module)

extern datamap_t g_C_PointClientUIDialog_DataDescMap; // src: client.dll:0x10526b8; guess: name (the class's m_DataMap)
// src: str "point_clientui_dialog" / "C_PointClientUIDialog"; info static client.dll:0x1131550, schema binding client.dll:0x104fcc0, data description map client.dll:0x10526b8
IMPLEMENT_ENTITY_CLASS_INFO(C_PointClientUIDialog, C_BaseClientUIEntity, "point_clientui_dialog", "C_PointClientUIDialog",
                            &SchemaClassBindingStorage<C_PointClientUIDialog>::s_Binding, &g_C_PointClientUIDialog_DataDescMap);
// src: client.dll:0x001cb0 (587 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1190970
DECLARE_ENTITY_CLASS(C_PointClientUIDialog);
IMPLEMENT_ENTITY_CLASS(C_PointClientUIDialog, C_BaseModelEntity);

extern datamap_t g_C_PointClientUIHUD_DataDescMap; // src: client.dll:0x10524e0; guess: name (the class's m_DataMap)
// src: str "point_clientui_hud" / "C_PointClientUIHUD"; info static client.dll:0x1131518, schema binding client.dll:0x104fd30, data description map client.dll:0x10524e0
IMPLEMENT_ENTITY_CLASS_INFO(C_PointClientUIHUD, C_BaseClientUIEntity, "point_clientui_hud", "C_PointClientUIHUD",
                            &SchemaClassBindingStorage<C_PointClientUIHUD>::s_Binding, &g_C_PointClientUIHUD_DataDescMap);
// src: client.dll:0x002020 (587 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1190ab0
DECLARE_ENTITY_CLASS(C_PointClientUIHUD);
IMPLEMENT_ENTITY_CLASS(C_PointClientUIHUD, C_BaseModelEntity);

extern datamap_t g_C_EnvClock_DataDescMap; // src: client.dll:0x10592e0; guess: name (the class's m_DataMap)
// src: str "env_clock" / "C_EnvClock"; info static client.dll:0x1182168, schema binding client.dll:0x105a040, data description map client.dll:0x10592e0
IMPLEMENT_ENTITY_CLASS_INFO(C_EnvClock, C_BaseEntity, "env_clock", "C_EnvClock",
                            &SchemaClassBindingStorage<C_EnvClock>::s_Binding, &g_C_EnvClock_DataDescMap);
// src: client.dll:0x021b90 (587 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1195c90
DECLARE_ENTITY_CLASS(C_EnvClock);
IMPLEMENT_ENTITY_CLASS(C_EnvClock, C_BaseEntity);

extern datamap_t g_C_EnvCombinedLightProbeVolume_DataDescMap; // src: client.dll:0x10591f8; guess: name (the class's m_DataMap)
// src: str "env_combined_light_probe_volume" / "C_EnvCombinedLightProbeVolume"; info static client.dll:0x1182130, schema binding client.dll:0x105a0b0, data description map client.dll:0x10591f8
IMPLEMENT_ENTITY_CLASS_INFO(C_EnvCombinedLightProbeVolume, C_BaseEntity, "env_combined_light_probe_volume", "C_EnvCombinedLightProbeVolume",
                            &SchemaClassBindingStorage<C_EnvCombinedLightProbeVolume>::s_Binding, &g_C_EnvCombinedLightProbeVolume_DataDescMap);
// src: client.dll:0x021e80 (587 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1195dd0
DECLARE_ENTITY_CLASS(C_EnvCombinedLightProbeVolume);
IMPLEMENT_ENTITY_CLASS(C_EnvCombinedLightProbeVolume, C_BaseEntity);

extern datamap_t g_C_EnvCubemap_DataDescMap; // src: client.dll:0x1057fd8; guess: name (the class's m_DataMap)
// src: str "env_cubemap" / "C_EnvCubemap"; info static client.dll:0x1181fa0, schema binding client.dll:0x105a190, data description map client.dll:0x1057fd8
IMPLEMENT_ENTITY_CLASS_INFO(C_EnvCubemap, C_BaseEntity, "env_cubemap", "C_EnvCubemap",
                            &SchemaClassBindingStorage<C_EnvCubemap>::s_Binding, &g_C_EnvCubemap_DataDescMap);
// src: client.dll:0x0224c0 (587 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1195f10
DECLARE_ENTITY_CLASS(C_EnvCubemap);
IMPLEMENT_ENTITY_CLASS(C_EnvCubemap, C_BaseEntity);

extern datamap_t g_C_EnvCubemapFog_DataDescMap; // src: client.dll:0x10577b0; guess: name (the class's m_DataMap)
// src: str "env_cubemap_fog" / "C_EnvCubemapFog"; info static client.dll:0x1181fd8, schema binding client.dll:0x105a120, data description map client.dll:0x10577b0
IMPLEMENT_ENTITY_CLASS_INFO(C_EnvCubemapFog, C_BaseEntity, "env_cubemap_fog", "C_EnvCubemapFog",
                            &SchemaClassBindingStorage<C_EnvCubemapFog>::s_Binding, &g_C_EnvCubemapFog_DataDescMap);
// src: client.dll:0x022860 (587 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1182020
DECLARE_ENTITY_CLASS(C_EnvCubemapFog);
IMPLEMENT_ENTITY_CLASS(C_EnvCubemapFog, C_BaseEntity);

extern datamap_t g_C_EnvLightProbeVolume_DataDescMap; // src: client.dll:0x1057600; guess: name (the class's m_DataMap)
// src: str "env_light_probe_volume" / "C_EnvLightProbeVolume"; info static client.dll:0x1181ec0, schema binding client.dll:0x105a270, data description map client.dll:0x1057600
IMPLEMENT_ENTITY_CLASS_INFO(C_EnvLightProbeVolume, C_BaseEntity, "env_light_probe_volume", "C_EnvLightProbeVolume",
                            &SchemaClassBindingStorage<C_EnvLightProbeVolume>::s_Binding, &g_C_EnvLightProbeVolume_DataDescMap);
// src: client.dll:0x022b80 (587 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1196240
DECLARE_ENTITY_CLASS(C_EnvLightProbeVolume);
IMPLEMENT_ENTITY_CLASS(C_EnvLightProbeVolume, C_BaseEntity);

extern datamap_t g_C_EnvTimeOfDay2_DataDescMap; // src: client.dll:0x10566c0; guess: name (the class's m_DataMap)
// src: str "env_time_of_day" / "C_EnvTimeOfDay2"; info static client.dll:0x1181c10, schema binding client.dll:0x105a350, data description map client.dll:0x10566c0
IMPLEMENT_ENTITY_CLASS_INFO(C_EnvTimeOfDay2, C_BaseEntity, "env_time_of_day", "Entity for controlling time of day and weather effects",
                            &SchemaClassBindingStorage<C_EnvTimeOfDay2>::s_Binding, &g_C_EnvTimeOfDay2_DataDescMap);
// src: client.dll:0x0232a0 (594 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1181c60
DECLARE_ENTITY_CLASS(C_EnvTimeOfDay2);
IMPLEMENT_ENTITY_CLASS(C_EnvTimeOfDay2, C_EnvTimeOfDay2);

extern datamap_t g_C_TonemapController2_DataDescMap; // src: client.dll:0x1055aa8; guess: name (the class's m_DataMap)
// src: str "env_tonemap_controller" / "C_TonemapController2"; info static client.dll:0x1181bc8, schema binding client.dll:0x105a430, data description map client.dll:0x1055aa8
IMPLEMENT_ENTITY_CLASS_INFO(C_TonemapController2, C_BaseEntity, "env_tonemap_controller", "Entity for controlling tonemap values from the map.",
                            &SchemaClassBindingStorage<C_TonemapController2>::s_Binding, &g_C_TonemapController2_DataDescMap);
// src: client.dll:0x023610 (594 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1181ab0
DECLARE_ENTITY_CLASS(C_TonemapController2);
IMPLEMENT_ENTITY_CLASS(C_TonemapController2, C_BaseEntity);

extern datamap_t g_C_EnvVolumetricFogController_DataDescMap; // src: client.dll:0x105f8b0; guess: name (the class's m_DataMap)
// src: str "env_volumetric_fog_controller" / "C_EnvVolumetricFogController"; info static client.dll:0x1182df0, schema binding client.dll:0x105a4a0, data description map client.dll:0x105f8b0
IMPLEMENT_ENTITY_CLASS_INFO(C_EnvVolumetricFogController, C_BaseEntity, "env_volumetric_fog_controller", "C_EnvVolumetricFogController",
                            &SchemaClassBindingStorage<C_EnvVolumetricFogController>::s_Binding, &g_C_EnvVolumetricFogController_DataDescMap);
// src: client.dll:0x023960 (587 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x11965b0
DECLARE_ENTITY_CLASS(C_EnvVolumetricFogController);
IMPLEMENT_ENTITY_CLASS(C_EnvVolumetricFogController, C_BaseEntity);

extern datamap_t g_C_EnvVolumetricFogVolume_DataDescMap; // src: client.dll:0x105e570; guess: name (the class's m_DataMap)
// src: str "env_volumetric_fog_volume" / "C_EnvVolumetricFogVolume"; info static client.dll:0x1182c68, schema binding client.dll:0x105a580, data description map client.dll:0x105e570
IMPLEMENT_ENTITY_CLASS_INFO(C_EnvVolumetricFogVolume, C_BaseEntity, "env_volumetric_fog_volume", "C_EnvVolumetricFogVolume",
                            &SchemaClassBindingStorage<C_EnvVolumetricFogVolume>::s_Binding, &g_C_EnvVolumetricFogVolume_DataDescMap);
// src: client.dll:0x023c50 (587 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x11966f0
DECLARE_ENTITY_CLASS(C_EnvVolumetricFogVolume);
IMPLEMENT_ENTITY_CLASS(C_EnvVolumetricFogVolume, C_BaseEntity);

extern datamap_t g_C_InfoVisibilityBox_DataDescMap; // src: client.dll:0x105d010; guess: name (the class's m_DataMap)
// src: str "info_visibility_box" / "C_InfoVisibilityBox"; info static client.dll:0x1182b58, schema binding client.dll:0x105a740, data description map client.dll:0x105d010
IMPLEMENT_ENTITY_CLASS_INFO(C_InfoVisibilityBox, C_BaseEntity, "info_visibility_box", "C_InfoVisibilityBox",
                            &SchemaClassBindingStorage<C_InfoVisibilityBox>::s_Binding, &g_C_InfoVisibilityBox_DataDescMap);
// src: client.dll:0x0242e0 (587 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1196a90
DECLARE_ENTITY_CLASS(C_InfoVisibilityBox);
IMPLEMENT_ENTITY_CLASS(C_InfoVisibilityBox, C_BaseEntity);

extern datamap_t g_C_LightSpotEntity_DataDescMap; // src: client.dll:0x105c598; guess: name (the class's m_DataMap)
// src: str "light_spot" / "C_LightSpotEntity"; info static client.dll:0x11828c8, schema binding client.dll:0x105a900, data description map client.dll:0x105c598
IMPLEMENT_ENTITY_CLASS_INFO(C_LightSpotEntity, C_LightEntity, "light_spot", "A spot light entity",
                            &SchemaClassBindingStorage<C_LightSpotEntity>::s_Binding, &g_C_LightSpotEntity_DataDescMap);
// src: client.dll:0x024c40 (594 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1196d30
DECLARE_ENTITY_CLASS(C_LightSpotEntity);
IMPLEMENT_ENTITY_CLASS(C_LightSpotEntity, C_BaseModelEntity);

extern datamap_t g_C_LightOrthoEntity_DataDescMap; // src: client.dll:0x105c458; guess: name (the class's m_DataMap)
// src: str "light_ortho" / "C_LightOrthoEntity"; info static client.dll:0x11827e8, schema binding client.dll:0x105a820, data description map client.dll:0x105c458
IMPLEMENT_ENTITY_CLASS_INFO(C_LightOrthoEntity, C_LightEntity, "light_ortho", "An orthographic spot light entity",
                            &SchemaClassBindingStorage<C_LightOrthoEntity>::s_Binding, &g_C_LightOrthoEntity_DataDescMap);
// src: client.dll:0x024ea0 (594 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1196e70
DECLARE_ENTITY_CLASS(C_LightOrthoEntity);
IMPLEMENT_ENTITY_CLASS(C_LightOrthoEntity, C_BaseModelEntity);

extern datamap_t g_C_LightDirectionalEntity_DataDescMap; // src: client.dll:0x105c3e8; guess: name (the class's m_DataMap)
// src: str "light_directional" / "C_LightDirectionalEntity"; info static client.dll:0x1182820, schema binding client.dll:0x105a890, data description map client.dll:0x105c3e8
IMPLEMENT_ENTITY_CLASS_INFO(C_LightDirectionalEntity, C_LightEntity, "light_directional", "A directional light entity",
                            &SchemaClassBindingStorage<C_LightDirectionalEntity>::s_Binding, &g_C_LightDirectionalEntity_DataDescMap);
// src: client.dll:0x025100 (594 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1196fb0
DECLARE_ENTITY_CLASS(C_LightDirectionalEntity);
IMPLEMENT_ENTITY_CLASS(C_LightDirectionalEntity, C_BaseModelEntity);

extern datamap_t g_C_PointCamera_DataDescMap; // src: client.dll:0x105c328; guess: name (the class's m_DataMap)
// src: str "point_camera" / "C_PointCamera"; info static client.dll:0x1182698, schema binding client.dll:0x105a970, data description map client.dll:0x105c328
IMPLEMENT_ENTITY_CLASS_INFO(C_PointCamera, C_BaseEntity, "point_camera", "C_PointCamera",
                            &SchemaClassBindingStorage<C_PointCamera>::s_Binding, &g_C_PointCamera_DataDescMap);
// src: client.dll:0x025450 (587 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1182580
DECLARE_ENTITY_CLASS(C_PointCamera);
IMPLEMENT_ENTITY_CLASS(C_PointCamera, C_BaseEntity);

extern datamap_t g_C_EnvDetailController_DataDescMap; // src: client.dll:0x1096ee0; guess: name (the class's m_DataMap)
// src: str "env_detail_controller" / "C_EnvDetailController"; info static client.dll:0x1183518, schema binding client.dll:0x105fbf0, data description map client.dll:0x1096ee0
IMPLEMENT_ENTITY_CLASS_INFO(C_EnvDetailController, C_BaseEntity, "env_detail_controller", "C_EnvDetailController",
                            &SchemaClassBindingStorage<C_EnvDetailController>::s_Binding, &g_C_EnvDetailController_DataDescMap);
// src: client.dll:0x025d70 (587 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1183560
DECLARE_ENTITY_CLASS(C_EnvDetailController);
IMPLEMENT_ENTITY_CLASS(C_EnvDetailController, C_BaseEntity);

extern datamap_t g_C_PoseController_DataDescMap; // src: client.dll:0x1060180; guess: name (the class's m_DataMap)
// src: str "C_PoseController" (no designer name); info static client.dll:0x1183308, schema binding client.dll:0x105fcd0, data description map client.dll:0x1060180
IMPLEMENT_ENTITY_CLASS_INFO(C_PoseController, C_BaseEntity, nullptr, "C_PoseController",
                            &SchemaClassBindingStorage<C_PoseController>::s_Binding, &g_C_PoseController_DataDescMap);
// src: client.dll:0x026050 (580 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x11831f0
DECLARE_ENTITY_CLASS(C_PoseController);
IMPLEMENT_ENTITY_CLASS(C_PoseController, C_BaseEntity);

extern datamap_t g_C_SpriteOriented_DataDescMap; // src: client.dll:0x1063530; guess: name (the class's m_DataMap)
// src: str "env_sprite_oriented" / "C_SpriteOriented"; info static client.dll:0x1183d48, schema binding client.dll:0x1063090, data description map client.dll:0x1063530
IMPLEMENT_ENTITY_CLASS_INFO(C_SpriteOriented, C_Sprite, "env_sprite_oriented", "C_SpriteOriented",
                            &SchemaClassBindingStorage<C_SpriteOriented>::s_Binding, &g_C_SpriteOriented_DataDescMap);
// src: client.dll:0x0264d0 (587 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1183d90
DECLARE_ENTITY_CLASS(C_SpriteOriented);
IMPLEMENT_ENTITY_CLASS(C_SpriteOriented, C_BaseModelEntity);

extern datamap_t g_C_BaseDoor_DataDescMap; // src: client.dll:0x1068160; guess: name (the class's m_DataMap)
// src: str "C_BaseDoor" (no designer name); info static client.dll:0x1184980, schema binding client.dll:0x10656b0, data description map client.dll:0x1068160
IMPLEMENT_ENTITY_CLASS_INFO(C_BaseDoor, C_BaseToggle, nullptr, "C_BaseDoor",
                            &SchemaClassBindingStorage<C_BaseDoor>::s_Binding, &g_C_BaseDoor_DataDescMap);
// src: client.dll:0x0296c0 (580 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1184b10
DECLARE_ENTITY_CLASS(C_BaseDoor);
IMPLEMENT_ENTITY_CLASS(C_BaseDoor, C_BaseModelEntity);

extern datamap_t g_C_ColorCorrection_DataDescMap; // src: client.dll:0x1065a00; guess: name (the class's m_DataMap)
// src: str "C_ColorCorrection" (no designer name); info static client.dll:0x1184350, schema binding client.dll:0x1065800, data description map client.dll:0x1065a00
IMPLEMENT_ENTITY_CLASS_INFO(C_ColorCorrection, C_BaseEntity, nullptr, "C_ColorCorrection",
                            &SchemaClassBindingStorage<C_ColorCorrection>::s_Binding, &g_C_ColorCorrection_DataDescMap);
// src: client.dll:0x02a350 (580 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1184390
DECLARE_ENTITY_CLASS(C_ColorCorrection);
IMPLEMENT_ENTITY_CLASS(C_ColorCorrection, C_BaseEntity);

extern datamap_t g_C_EntityFlame_DataDescMap; // src: client.dll:0x1090c68; guess: name (the class's m_DataMap)
// src: str "entityflame" / "C_EntityFlame"; info static client.dll:0x1188140, schema binding client.dll:0x106cba0, data description map client.dll:0x1090c68
IMPLEMENT_ENTITY_CLASS_INFO(C_EntityFlame, C_BaseEntity, "entityflame", "C_EntityFlame",
                            &SchemaClassBindingStorage<C_EntityFlame>::s_Binding, &g_C_EntityFlame_DataDescMap);
// src: client.dll:0x02a6e0 (587 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1188180
DECLARE_ENTITY_CLASS(C_EntityFlame);
IMPLEMENT_ENTITY_CLASS(C_EntityFlame, C_BaseEntity);

extern datamap_t g_C_EnvProjectedTexture_DataDescMap; // src: client.dll:0x106c000; guess: name (the class's m_DataMap)
// src: str "C_EnvProjectedTexture" (no designer name); info static client.dll:0x1188098, schema binding client.dll:0x106cb30, data description map client.dll:0x106c000
IMPLEMENT_ENTITY_CLASS_INFO(C_EnvProjectedTexture, C_ModelPointEntity, nullptr, "C_EnvProjectedTexture",
                            &SchemaClassBindingStorage<C_EnvProjectedTexture>::s_Binding, &g_C_EnvProjectedTexture_DataDescMap);
// src: client.dll:0x02a930 (580 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1187f80
DECLARE_ENTITY_CLASS(C_EnvProjectedTexture);
IMPLEMENT_ENTITY_CLASS(C_EnvProjectedTexture, C_BaseModelEntity);

extern datamap_t g_C_FuncCombineBarrier_DataDescMap; // src: client.dll:0x106bf60; guess: name (the class's m_DataMap)
// src: str "C_FuncCombineBarrier" (no designer name); info static client.dll:0x1187e20, schema binding client.dll:0x106cc10, data description map client.dll:0x106bf60
IMPLEMENT_ENTITY_CLASS_INFO(C_FuncCombineBarrier, C_FuncBrush, nullptr, "C_FuncCombineBarrier",
                            &SchemaClassBindingStorage<C_FuncCombineBarrier>::s_Binding, &g_C_FuncCombineBarrier_DataDescMap);
// src: client.dll:0x02ada0 (580 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1187e60
DECLARE_ENTITY_CLASS(C_FuncCombineBarrier);
IMPLEMENT_ENTITY_CLASS(C_FuncCombineBarrier, C_BaseModelEntity);

extern datamap_t g_C_FuncElectrifiedVolume_DataDescMap; // src: client.dll:0x106beb0; guess: name (the class's m_DataMap)
// src: str "C_FuncElectrifiedVolume" (no designer name); info static client.dll:0x1187cd0, schema binding client.dll:0x106ce40, data description map client.dll:0x106beb0
IMPLEMENT_ENTITY_CLASS_INFO(C_FuncElectrifiedVolume, C_FuncBrush, nullptr, "C_FuncElectrifiedVolume",
                            &SchemaClassBindingStorage<C_FuncElectrifiedVolume>::s_Binding, &g_C_FuncElectrifiedVolume_DataDescMap);
// src: client.dll:0x02b020 (580 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1187d10
DECLARE_ENTITY_CLASS(C_FuncElectrifiedVolume);
IMPLEMENT_ENTITY_CLASS(C_FuncElectrifiedVolume, C_BaseModelEntity);

extern datamap_t g_C_PhysBox_DataDescMap; // src: client.dll:0x106bd38; guess: name (the class's m_DataMap)
// src: str "C_PhysBox" (no designer name); info static client.dll:0x1187308, schema binding client.dll:0x106cdd0, data description map client.dll:0x106bd38
IMPLEMENT_ENTITY_CLASS_INFO(C_PhysBox, C_Breakable, nullptr, "C_PhysBox",
                            &SchemaClassBindingStorage<C_PhysBox>::s_Binding, &g_C_PhysBox_DataDescMap);
// src: client.dll:0x02b530 (580 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1187350
DECLARE_ENTITY_CLASS(C_PhysBox);
IMPLEMENT_ENTITY_CLASS(C_PhysBox, C_BaseModelEntity);

extern datamap_t g_C_PlayerResource_DataDescMap; // src: client.dll:0x106b660; guess: name (the class's m_DataMap)
// src: str "C_PlayerResource" (no designer name); info static client.dll:0x1186ff0, schema binding client.dll:0x106cf90, data description map client.dll:0x106b660
IMPLEMENT_ENTITY_CLASS_INFO(C_PlayerResource, C_BaseEntity, nullptr, "C_PlayerResource",
                            &SchemaClassBindingStorage<C_PlayerResource>::s_Binding, &g_C_PlayerResource_DataDescMap);
// src: client.dll:0x02b7d0 (580 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1187030
DECLARE_ENTITY_CLASS(C_PlayerResource);
IMPLEMENT_ENTITY_CLASS(C_PlayerResource, C_BaseEntity);

extern datamap_t g_C_PostProcessController_DataDescMap; // src: client.dll:0x106b4d0; guess: name (the class's m_DataMap)
// src: str "C_PostProcessController" (no designer name); info static client.dll:0x1186e20, schema binding client.dll:0x106d000, data description map client.dll:0x106b4d0
IMPLEMENT_ENTITY_CLASS_INFO(C_PostProcessController, C_BaseEntity, nullptr, "C_PostProcessController",
                            &SchemaClassBindingStorage<C_PostProcessController>::s_Binding, &g_C_PostProcessController_DataDescMap);
// src: client.dll:0x02ba90 (580 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1186e60
DECLARE_ENTITY_CLASS(C_PostProcessController);
IMPLEMENT_ENTITY_CLASS(C_PostProcessController, C_BaseEntity);

extern datamap_t g_C_Team_DataDescMap; // src: client.dll:0x106a8b0; guess: name (the class's m_DataMap)
// src: str "C_Team" (no designer name); info static client.dll:0x11865e0, schema binding client.dll:0x106d230, data description map client.dll:0x106a8b0
IMPLEMENT_ENTITY_CLASS_INFO(C_Team, C_BaseEntity, nullptr, "C_Team",
                            &SchemaClassBindingStorage<C_Team>::s_Binding, &g_C_Team_DataDescMap);
// src: client.dll:0x02bea0 (580 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1186620
DECLARE_ENTITY_CLASS(C_Team);
IMPLEMENT_ENTITY_CLASS(C_Team, C_BaseEntity);

extern datamap_t g_C_TriggerCamera_DataDescMap; // src: client.dll:0x10922a0; guess: name (the class's m_DataMap)
// src: str "C_TriggerCamera" (no designer name); info static client.dll:0x1185f40, schema binding client.dll:0x106d3f0, data description map client.dll:0x10922a0
IMPLEMENT_ENTITY_CLASS_INFO(C_TriggerCamera, C_BaseEntity, nullptr, "C_TriggerCamera",
                            &SchemaClassBindingStorage<C_TriggerCamera>::s_Binding, &g_C_TriggerCamera_DataDescMap);
// src: client.dll:0x02c3c0 (580 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1185f80
DECLARE_ENTITY_CLASS(C_TriggerCamera);
IMPLEMENT_ENTITY_CLASS(C_TriggerCamera, C_BaseEntity);

extern datamap_t g_C_PathParticleRope_DataDescMap; // src: client.dll:0x1087230; guess: name (the class's m_DataMap)
// src: str "path_particle_rope" / "C_PathParticleRope"; info static client.dll:0x1188ed8, schema binding client.dll:0x106d700, data description map client.dll:0x1087230
IMPLEMENT_ENTITY_CLASS_INFO(C_PathParticleRope, C_BaseEntity, "path_particle_rope", "C_PathParticleRope",
                            &SchemaClassBindingStorage<C_PathParticleRope>::s_Binding, &g_C_PathParticleRope_DataDescMap);
// src: client.dll:0x02cc50 (587 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1188f20
DECLARE_ENTITY_CLASS(C_PathParticleRope);
IMPLEMENT_ENTITY_CLASS(C_PathParticleRope, C_BaseEntity);

extern datamap_t g_C_SkyCamera_DataDescMap; // src: client.dll:0x1099f20; guess: name (the class's m_DataMap)
// src: str "sky_camera" / "C_SkyCamera"; info static client.dll:0x1188a38, schema binding client.dll:0x106d8c0, data description map client.dll:0x1099f20
IMPLEMENT_ENTITY_CLASS_INFO(C_SkyCamera, C_BaseEntity, "sky_camera", "C_SkyCamera",
                            &SchemaClassBindingStorage<C_SkyCamera>::s_Binding, &g_C_SkyCamera_DataDescMap);
// src: client.dll:0x02d050 (587 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1188a80
DECLARE_ENTITY_CLASS(C_SkyCamera);
IMPLEMENT_ENTITY_CLASS(C_SkyCamera, C_BaseEntity);

extern datamap_t g_CViewAngleAnimation_DataDescMap; // src: client.dll:0x10707c0; guess: name (the class's m_DataMap)
// src: str "viewangleanim" / "CViewAngleAnimation"; info static client.dll:0x1189ae0, schema binding client.dll:0x1070690, data description map client.dll:0x10707c0
IMPLEMENT_ENTITY_CLASS_INFO(CViewAngleAnimation, C_BaseEntity, "viewangleanim", "CViewAngleAnimation",
                            &SchemaClassBindingStorage<CViewAngleAnimation>::s_Binding, &g_CViewAngleAnimation_DataDescMap);
// src: client.dll:0x02d2f0 (587 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1189b20
DECLARE_ENTITY_CLASS(CViewAngleAnimation);
IMPLEMENT_ENTITY_CLASS(CViewAngleAnimation, C_BaseEntity);

extern datamap_t g_CInfoDynamicShadowHintBox_DataDescMap; // src: client.dll:0x10531d8; guess: name (the class's m_DataMap)
// src: str "info_dynamic_shadow_hint_box" / "CInfoDynamicShadowHintBox"; info static client.dll:0x1189ed8, schema binding client.dll:0x1070c30, data description map client.dll:0x10531d8
IMPLEMENT_ENTITY_CLASS_INFO(CInfoDynamicShadowHintBox, CInfoDynamicShadowHint, "info_dynamic_shadow_hint_box", "CInfoDynamicShadowHintBox",
                            &SchemaClassBindingStorage<CInfoDynamicShadowHintBox>::s_Binding, &g_CInfoDynamicShadowHintBox_DataDescMap);
// src: client.dll:0x02d770 (587 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1189dc0
DECLARE_ENTITY_CLASS(CInfoDynamicShadowHintBox);
IMPLEMENT_ENTITY_CLASS(CInfoDynamicShadowHintBox, C_BaseEntity);

extern datamap_t g_C_DAC_Wearable_DataDescMap; // src: client.dll:0x107de20; guess: name (the class's m_DataMap)
// src: str "dac_wearable" / "C_DAC_Wearable"; info static client.dll:0x118cf78, schema binding client.dll:0x107d400, data description map client.dll:0x107de20
IMPLEMENT_ENTITY_CLASS_INFO(C_DAC_Wearable, C_EconWearable, "dac_wearable", "C_DAC_Wearable",
                            &SchemaClassBindingStorage<C_DAC_Wearable>::s_Binding, &g_C_DAC_Wearable_DataDescMap);
// src: client.dll:0x032760 (587 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x118ce60
DECLARE_ENTITY_CLASS(C_DAC_Wearable);
IMPLEMENT_ENTITY_CLASS(C_DAC_Wearable, C_BaseFlex);

extern datamap_t g_C_MaterialModifyControl_DataDescMap; // src: client.dll:0x1090e90; guess: name (the class's m_DataMap)
// src: str "C_MaterialModifyControl" (no designer name); info static client.dll:0x118e068, schema binding client.dll:0x1090bf0, data description map client.dll:0x1090e90
IMPLEMENT_ENTITY_CLASS_INFO(C_MaterialModifyControl, C_BaseEntity, nullptr, "C_MaterialModifyControl",
                            &SchemaClassBindingStorage<C_MaterialModifyControl>::s_Binding, &g_C_MaterialModifyControl_DataDescMap);
// src: client.dll:0x043930 (580 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x119c960
DECLARE_ENTITY_CLASS(C_MaterialModifyControl);
IMPLEMENT_ENTITY_CLASS(C_MaterialModifyControl, C_BaseEntity);

extern datamap_t g_C_RagdollManager_DataDescMap; // src: client.dll:0x1092cb8; guess: name (the class's m_DataMap)
// src: str "C_RagdollManager" (no designer name); info static client.dll:0x118e768, schema binding client.dll:0x1092380, data description map client.dll:0x1092cb8
IMPLEMENT_ENTITY_CLASS_INFO(C_RagdollManager, C_BaseEntity, nullptr, "C_RagdollManager",
                            &SchemaClassBindingStorage<C_RagdollManager>::s_Binding, &g_C_RagdollManager_DataDescMap);
// src: client.dll:0x044730 (580 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x119cb80
DECLARE_ENTITY_CLASS(C_RagdollManager);
IMPLEMENT_ENTITY_CLASS(C_RagdollManager, C_BaseEntity);

extern datamap_t g_C_ShadowControl_DataDescMap; // src: client.dll:0x1092c30; guess: name (the class's m_DataMap)
// src: str "C_ShadowControl" (no designer name); info static client.dll:0x118e6b8, schema binding client.dll:0x10923f0, data description map client.dll:0x1092c30
IMPLEMENT_ENTITY_CLASS_INFO(C_ShadowControl, C_BaseEntity, nullptr, "C_ShadowControl",
                            &SchemaClassBindingStorage<C_ShadowControl>::s_Binding, &g_C_ShadowControl_DataDescMap);
// src: client.dll:0x045440 (580 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x119cd50
DECLARE_ENTITY_CLASS(C_ShadowControl);
IMPLEMENT_ENTITY_CLASS(C_ShadowControl, C_BaseEntity);

extern datamap_t g_C_PointHMDAnchor_DataDescMap; // src: client.dll:0x10992c0; guess: name (the class's m_DataMap)
// src: str "point_hmd_anchor" / "C_PointHMDAnchor"; info static client.dll:0x118ed28, schema binding client.dll:0x10975e0, data description map client.dll:0x10992c0
IMPLEMENT_ENTITY_CLASS_INFO(C_PointHMDAnchor, C_BaseEntity, "point_hmd_anchor", "C_PointHMDAnchor",
                            &SchemaClassBindingStorage<C_PointHMDAnchor>::s_Binding, &g_C_PointHMDAnchor_DataDescMap);
// src: client.dll:0x051c90 (587 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x118ed70
DECLARE_ENTITY_CLASS(C_PointHMDAnchor);
IMPLEMENT_ENTITY_CLASS(C_PointHMDAnchor, C_BaseEntity);

extern datamap_t g_C_PointValueRemapper_DataDescMap; // src: client.dll:0x10985b8; guess: name (the class's m_DataMap)
// src: str "point_value_remapper" / "C_PointValueRemapper"; info static client.dll:0x118eaf0, schema binding client.dll:0x1097650, data description map client.dll:0x10985b8
IMPLEMENT_ENTITY_CLASS_INFO(C_PointValueRemapper, C_BaseEntity, "point_value_remapper", "C_PointValueRemapper",
                            &SchemaClassBindingStorage<C_PointValueRemapper>::s_Binding, &g_C_PointValueRemapper_DataDescMap);
// src: client.dll:0x0521b0 (587 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x119e2d0
DECLARE_ENTITY_CLASS(C_PointValueRemapper);
IMPLEMENT_ENTITY_CLASS(C_PointValueRemapper, C_BaseEntity);

extern datamap_t g_C_PointWorldText_DataDescMap; // src: client.dll:0x10984e8; guess: name (the class's m_DataMap)
// src: str "point_worldtext" / "C_PointWorldText"; info static client.dll:0x118ebd0, schema binding client.dll:0x1097570, data description map client.dll:0x10984e8
IMPLEMENT_ENTITY_CLASS_INFO(C_PointWorldText, C_ModelPointEntity, "point_worldtext", "C_PointWorldText",
                            &SchemaClassBindingStorage<C_PointWorldText>::s_Binding, &g_C_PointWorldText_DataDescMap);
// src: client.dll:0x052610 (587 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x118ec10
DECLARE_ENTITY_CLASS(C_PointWorldText);
IMPLEMENT_ENTITY_CLASS(C_PointWorldText, C_PointWorldText);

extern datamap_t g_C_SoundOpvarSetPointEntity_DataDescMap; // src: client.dll:0x10a2270; guess: name (the class's m_DataMap)
// src: str "snd_opvar_set_point" / "C_SoundOpvarSetPointEntity"; info static client.dll:0x118f4d8, schema binding client.dll:0x109eaf0, data description map client.dll:0x10a2270
IMPLEMENT_ENTITY_CLASS_INFO(C_SoundOpvarSetPointEntity, C_BaseEntity, "snd_opvar_set_point", "C_SoundOpvarSetPointEntity",
                            &SchemaClassBindingStorage<C_SoundOpvarSetPointEntity>::s_Binding, &g_C_SoundOpvarSetPointEntity_DataDescMap);
// src: client.dll:0x055cd0 (587 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x119e800
DECLARE_ENTITY_CLASS(C_SoundOpvarSetPointEntity);
IMPLEMENT_ENTITY_CLASS(C_SoundOpvarSetPointEntity, C_BaseEntity);

extern datamap_t g_C_SoundOpvarSetOBBEntity_DataDescMap; // src: client.dll:0x10a2238; guess: name (the class's m_DataMap)
// src: str "snd_opvar_set_obb" / "C_SoundOpvarSetOBBEntity"; info static client.dll:0x118f388, schema binding client.dll:0x109eb60, data description map client.dll:0x10a2238
IMPLEMENT_ENTITY_CLASS_INFO(C_SoundOpvarSetOBBEntity, C_SoundOpvarSetAABBEntity, "snd_opvar_set_obb", "C_SoundOpvarSetOBBEntity",
                            &SchemaClassBindingStorage<C_SoundOpvarSetOBBEntity>::s_Binding, &g_C_SoundOpvarSetOBBEntity_DataDescMap);
// src: client.dll:0x0560e0 (587 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x119ea80
DECLARE_ENTITY_CLASS(C_SoundOpvarSetOBBEntity);
IMPLEMENT_ENTITY_CLASS(C_SoundOpvarSetOBBEntity, C_BaseEntity);

extern datamap_t g_C_EnvWind_DataDescMap; // src: client.dll:0x10a2f40; guess: name (the class's m_DataMap)
// src: str "C_EnvWind" (no designer name); info static client.dll:0x118f6a0, schema binding client.dll:0x10a2d40, data description map client.dll:0x10a2f40
IMPLEMENT_ENTITY_CLASS_INFO(C_EnvWind, C_BaseEntity, nullptr, "C_EnvWind",
                            &SchemaClassBindingStorage<C_EnvWind>::s_Binding, &g_C_EnvWind_DataDescMap);
// src: client.dll:0x05ade0 (580 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x119ef70
DECLARE_ENTITY_CLASS(C_EnvWind);
IMPLEMENT_ENTITY_CLASS(C_EnvWind, C_BaseEntity);

extern datamap_t g_C_EconEntity_DataDescMap; // src: client.dll:0x10a4840; guess: name (the class's m_DataMap)
// src: str "C_EconEntity" (no designer name); info static client.dll:0x118cfb8, schema binding client.dll:0x10a47d0, data description map client.dll:0x10a4840
IMPLEMENT_ENTITY_CLASS_INFO(C_EconEntity, C_BaseFlex, nullptr, "C_EconEntity",
                            &SchemaClassBindingStorage<C_EconEntity>::s_Binding, &g_C_EconEntity_DataDescMap);
// src: client.dll:0x05d7a0 (580 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x118fa10
DECLARE_ENTITY_CLASS(C_EconEntity);
IMPLEMENT_ENTITY_CLASS(C_EconEntity, C_BaseFlex);

extern datamap_t g_C_TFWearableItem_DataDescMap; // src: client.dll:0x10a4ad0; guess: name (the class's m_DataMap)
// src: str "C_TFWearableItem" (no designer name); info static client.dll:0x118fd10, schema binding client.dll:0x10a49a0, data description map client.dll:0x10a4ad0
IMPLEMENT_ENTITY_CLASS_INFO(C_TFWearableItem, C_EconWearable, nullptr, "C_TFWearableItem",
                            &SchemaClassBindingStorage<C_TFWearableItem>::s_Binding, &g_C_TFWearableItem_DataDescMap);
// src: client.dll:0x05fd10 (580 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x118fee0
DECLARE_ENTITY_CLASS(C_TFWearableItem);
IMPLEMENT_ENTITY_CLASS(C_TFWearableItem, C_BaseFlex);

extern datamap_t g_C_EnvDeferredLight_DataDescMap; // src: client.dll:0x10755e0; guess: name (the class's m_DataMap)
// src: str "env_deferred_light" / "C_EnvDeferredLight"; info static client.dll:0x118c128, schema binding client.dll:0x10a5850, data description map client.dll:0x10755e0
IMPLEMENT_ENTITY_CLASS_INFO(C_EnvDeferredLight, C_ModelPointEntity, "env_deferred_light", "C_EnvDeferredLight",
                            &SchemaClassBindingStorage<C_EnvDeferredLight>::s_Binding, &g_C_EnvDeferredLight_DataDescMap);
// src: client.dll:0x061ec0 (587 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x11a12c0
DECLARE_ENTITY_CLASS(C_EnvDeferredLight);
IMPLEMENT_ENTITY_CLASS(C_EnvDeferredLight, C_BaseModelEntity);

extern datamap_t g_C_EnvCubemapBox_DataDescMap; // src: client.dll:0x1057fa0; guess: name (the class's m_DataMap)
// src: str "env_cubemap_box" / "C_EnvCubemapBox"; info static client.dll:0x1181f68, schema binding client.dll:0x105a200, data description map client.dll:0x1057fa0
IMPLEMENT_ENTITY_CLASS_INFO(C_EnvCubemapBox, C_EnvCubemap, "env_cubemap_box", "C_EnvCubemapBox",
                            &SchemaClassBindingStorage<C_EnvCubemapBox>::s_Binding, &g_C_EnvCubemapBox_DataDescMap);
// src: client.dll:0x266f90 (695 B): getter; cache pointer client.dll:0x1149e48, initialiser client.dll:0x022710 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_EnvCubemapBox);
ENTITY_CLASS_GETTER(C_EnvCubemapBox, C_BaseEntity)

extern datamap_t g_C_TonemapController2Alias_env_tonemap_controller2_DataDescMap; // src: client.dll:0x1055370; guess: name (the class's m_DataMap)
// src: str "env_tonemap_controller2" / "C_TonemapController2Alias_env_tonemap_controller2"; info static client.dll:0x1181a68, schema binding client.dll:0x105a3c0, data description map client.dll:0x1055370
IMPLEMENT_ENTITY_CLASS_INFO(C_TonemapController2Alias_env_tonemap_controller2, C_TonemapController2, "env_tonemap_controller2", "C_TonemapController2Alias_env_tonemap_controller2",
                            &SchemaClassBindingStorage<C_TonemapController2Alias_env_tonemap_controller2>::s_Binding, &g_C_TonemapController2Alias_env_tonemap_controller2_DataDescMap);
// src: client.dll:0x27e380 (702 B): getter; cache pointer client.dll:0x114a738, initialiser client.dll:0x0235a0 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_TonemapController2Alias_env_tonemap_controller2);
ENTITY_CLASS_GETTER(C_TonemapController2Alias_env_tonemap_controller2, C_BaseEntity)

extern datamap_t g_C_FogController_DataDescMap; // src: client.dll:0x105da80; guess: name (the class's m_DataMap)
// src: str "env_fog_controller" / "C_FogController"; info static client.dll:0x1182db0, schema binding client.dll:0x105a510, data description map client.dll:0x105da80
IMPLEMENT_ENTITY_CLASS_INFO(C_FogController, C_BaseEntity, "env_fog_controller", "C_FogController",
                            &SchemaClassBindingStorage<C_FogController>::s_Binding, &g_C_FogController_DataDescMap);
// src: client.dll:0x286d80 (560 B): getter; cache pointer client.dll:0x114a9a8, initialiser client.dll:0x024130 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_FogController);
ENTITY_CLASS_GETTER(C_FogController, C_BaseEntity)

extern datamap_t g_CInfoWorldLayer_DataDescMap; // src: client.dll:0x105ccf8; guess: name (the class's m_DataMap)
// src: str "info_world_layer" / "CInfoWorldLayer"; info static client.dll:0x1182ab0, schema binding client.dll:0x105a6d0, data description map client.dll:0x105ccf8
IMPLEMENT_ENTITY_CLASS_INFO(CInfoWorldLayer, C_BaseEntity, "info_world_layer", "CInfoWorldLayer",
                            &SchemaClassBindingStorage<CInfoWorldLayer>::s_Binding, &g_CInfoWorldLayer_DataDescMap);
// src: client.dll:0x28c6d0 (560 B): getter; cache pointer client.dll:0x114ac78, initialiser client.dll:0x024600 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(CInfoWorldLayer);
ENTITY_CLASS_GETTER(CInfoWorldLayer, CInfoWorldLayer)

extern datamap_t g_C_GameRulesProxy_DataDescMap; // src: client.dll:0x1061160; guess: name (the class's m_DataMap)
// src: str "C_GameRulesProxy" (no designer name); info static client.dll:0x11834d8, schema binding client.dll:0x105fc60, data description map client.dll:0x1061160
IMPLEMENT_ENTITY_CLASS_INFO(C_GameRulesProxy, C_BaseEntity, nullptr, "C_GameRulesProxy",
                            &SchemaClassBindingStorage<C_GameRulesProxy>::s_Binding, &g_C_GameRulesProxy_DataDescMap);
// src: client.dll:0x29a540 (553 B): getter; cache pointer client.dll:0x114c1d8, initialiser client.dll:0x025fc0 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_GameRulesProxy);
ENTITY_CLASS_GETTER(C_GameRulesProxy, C_BaseEntity)

extern datamap_t g_C_EnvWindClientside_DataDescMap; // src: client.dll:0x10a2cd0; guess: name (the class's m_DataMap)
// src: str "env_wind_clientside" / "C_EnvWindClientside"; info static client.dll:0x11885f0, schema binding client.dll:0x106c9e0, data description map client.dll:0x10a2cd0
IMPLEMENT_ENTITY_CLASS_INFO(C_EnvWindClientside, C_BaseEntity, "env_wind_clientside", "C_EnvWindClientside",
                            &SchemaClassBindingStorage<C_EnvWindClientside>::s_Binding, &g_C_EnvWindClientside_DataDescMap);
// src: client.dll:0x303a80 (560 B): getter; cache pointer client.dll:0x114f7f8, initialiser client.dll:0x02a670 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_EnvWindClientside);
ENTITY_CLASS_GETTER(C_EnvWindClientside, C_BaseEntity)

extern datamap_t g_C_TintController_DataDescMap; // src: client.dll:0x106a8e8; guess: name (the class's m_DataMap)
// src: str "tint_controller" / "C_TintController"; info static client.dll:0x1186420, schema binding client.dll:0x106d380, data description map client.dll:0x106a8e8
IMPLEMENT_ENTITY_CLASS_INFO(C_TintController, C_BaseEntity, "tint_controller", "C_TintController",
                            &SchemaClassBindingStorage<C_TintController>::s_Binding, &g_C_TintController_DataDescMap);
// src: client.dll:0x3086f0 (560 B): getter; cache pointer client.dll:0x1150848, initialiser client.dll:0x02c120 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_TintController);
ENTITY_CLASS_GETTER(C_TintController, C_BaseEntity)

extern datamap_t g_C_EnvDeferredLightClientOnly_DataDescMap; // src: client.dll:0x10a58c0; guess: name (the class's m_DataMap)
// src: str "env_deferred_light_client_only" / "C_EnvDeferredLightClientOnly"; info static client.dll:0x118c0e8, schema binding client.dll:0x10a57e0, data description map client.dll:0x10a58c0
IMPLEMENT_ENTITY_CLASS_INFO(C_EnvDeferredLightClientOnly, C_EnvDeferredLight, "env_deferred_light_client_only", "C_EnvDeferredLightClientOnly",
                            &SchemaClassBindingStorage<C_EnvDeferredLightClientOnly>::s_Binding, &g_C_EnvDeferredLightClientOnly_DataDescMap);
// src: client.dll:0x5c4590 (695 B): getter; cache pointer client.dll:0x1161a68, initialiser client.dll:0x062110 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_EnvDeferredLightClientOnly);
ENTITY_CLASS_GETTER(C_EnvDeferredLightClientOnly, C_BaseModelEntity)

extern datamap_t g_C_GlobalLight_DataDescMap; // src: client.dll:0x1076668; guess: name (the class's m_DataMap)
// src: str "env_global_light" / "C_GlobalLight"; info static client.dll:0x118c2a8, schema binding client.dll:0x10a5ad0, data description map client.dll:0x1076668
IMPLEMENT_ENTITY_CLASS_INFO(C_GlobalLight, C_BaseEntity, "env_global_light", "C_GlobalLight",
                            &SchemaClassBindingStorage<C_GlobalLight>::s_Binding, &g_C_GlobalLight_DataDescMap);
// src: client.dll:0x5cabf0 (560 B): getter; cache pointer client.dll:0x1161af8, initialiser client.dll:0x062160 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_GlobalLight);
ENTITY_CLASS_GETTER(C_GlobalLight, C_BaseEntity)

extern datamap_t g_C_DAC_Underlord_DataDescMap; // src: client.dll:0x107dc80; guess: name (the class's m_DataMap)
// src: str "dac_underlord" / "C_DAC_Underlord"; info static client.dll:0x118ccc8, schema binding client.dll:0x107d4e0, data description map client.dll:0x107dc80
IMPLEMENT_ENTITY_CLASS_INFO(C_DAC_Underlord, C_BaseFlex, "dac_underlord", "C_DAC_Underlord",
                            &SchemaClassBindingStorage<C_DAC_Underlord>::s_Binding, &g_C_DAC_Underlord_DataDescMap);
// src: client.dll:0x61f1c0 (560 B): getter; cache pointer client.dll:0x11529b8, initialiser client.dll:0x032650 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_DAC_Underlord);
ENTITY_CLASS_GETTER(C_DAC_Underlord, C_BaseFlex)

extern datamap_t g_C_DacShadowmapBoundary_DataDescMap; // src: client.dll:0x107e020; guess: name (the class's m_DataMap)
// src: str "dota_shadowmap_boundary" / "C_DacShadowmapBoundary"; info static client.dll:0x118c9f8, schema binding client.dll:0x107d550, data description map client.dll:0x107e020
IMPLEMENT_ENTITY_CLASS_INFO(C_DacShadowmapBoundary, C_BaseEntity, "dota_shadowmap_boundary", "C_DacShadowmapBoundary",
                            &SchemaClassBindingStorage<C_DacShadowmapBoundary>::s_Binding, &g_C_DacShadowmapBoundary_DataDescMap);
// src: client.dll:0x62f040 (560 B): getter; cache pointer client.dll:0x1152898, initialiser client.dll:0x0323e0 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_DacShadowmapBoundary);
ENTITY_CLASS_GETTER(C_DacShadowmapBoundary, C_BaseEntity)

extern datamap_t g_C_DACGameRulesProxy_DataDescMap; // src: client.dll:0x107f560; guess: name (the class's m_DataMap)
// src: str "dac_gamerules" / "C_DACGameRulesProxy"; info static client.dll:0x118d508, schema binding client.dll:0x107f4c0, data description map client.dll:0x107f560
IMPLEMENT_ENTITY_CLASS_INFO(C_DACGameRulesProxy, C_GameRulesProxy, "dac_gamerules", "C_DACGameRulesProxy",
                            &SchemaClassBindingStorage<C_DACGameRulesProxy>::s_Binding, &g_C_DACGameRulesProxy_DataDescMap);
// src: client.dll:0x667400 (688 B): getter; cache pointer client.dll:0x1153718, initialiser client.dll:0x037770 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_DACGameRulesProxy);
ENTITY_CLASS_GETTER(C_DACGameRulesProxy, C_BaseEntity)

extern datamap_t g_C_GenericFlexCyclerAlias_cycler_DataDescMap; // src: client.dll:0x10946b8; guess: name (the class's m_DataMap)
// src: str "cycler" / "C_GenericFlexCyclerAlias_cycler"; info static client.dll:0x118e8d8, schema binding client.dll:0x1096fc0, data description map client.dll:0x10946b8
IMPLEMENT_ENTITY_CLASS_INFO(C_GenericFlexCyclerAlias_cycler, C_GenericFlexCycler, "cycler", "C_GenericFlexCyclerAlias_cycler",
                            &SchemaClassBindingStorage<C_GenericFlexCyclerAlias_cycler>::s_Binding, &g_C_GenericFlexCyclerAlias_cycler_DataDescMap);
// src: client.dll:0x84c090 (560 B): getter; cache pointer client.dll:0x115c828, initialiser client.dll:0x04cfe0 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_GenericFlexCyclerAlias_cycler);
ENTITY_CLASS_GETTER(C_GenericFlexCyclerAlias_cycler, C_BaseFlex)

extern datamap_t g_C_PointHMDAnchorOverride_DataDescMap; // src: client.dll:0x1099278; guess: name (the class's m_DataMap)
// src: str "point_vr_anchor_override" / "C_PointHMDAnchorOverride"; info static client.dll:0x118eb28, schema binding client.dll:0x10976c0, data description map client.dll:0x1099278
IMPLEMENT_ENTITY_CLASS_INFO(C_PointHMDAnchorOverride, C_PointHMDAnchor, "point_vr_anchor_override", "C_PointHMDAnchorOverride",
                            &SchemaClassBindingStorage<C_PointHMDAnchorOverride>::s_Binding, &g_C_PointHMDAnchorOverride_DataDescMap);
// src: client.dll:0x8777c0 (695 B): getter; cache pointer client.dll:0x115d698, initialiser client.dll:0x051fa0 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_PointHMDAnchorOverride);
ENTITY_CLASS_GETTER(C_PointHMDAnchorOverride, C_BaseEntity)

extern datamap_t g_C_BaseAttributableItem_DataDescMap; // src: client.dll:0x10a3ef0; guess: name (the class's m_DataMap)
// src: str "C_BaseAttributableItem" (no designer name); info static client.dll:0x118fc48, schema binding client.dll:0x10a4880, data description map client.dll:0x10a3ef0
IMPLEMENT_ENTITY_CLASS_INFO(C_BaseAttributableItem, C_EconEntity, nullptr, "C_BaseAttributableItem",
                            &SchemaClassBindingStorage<C_BaseAttributableItem>::s_Binding, &g_C_BaseAttributableItem_DataDescMap);
// src: client.dll:0x8dfc00 (681 B): getter; cache pointer client.dll:0x1160898, initialiser client.dll:0x05d9f0 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_BaseAttributableItem);
ENTITY_CLASS_GETTER(C_BaseAttributableItem, C_BaseFlex)

extern datamap_t g_C_DOTA_LightInfo_DataDescMap; // src: client.dll:0x10a7290; guess: name (the class's m_DataMap)
// src: str "ent_dota_lightinfo" / "C_DOTA_LightInfo"; info static client.dll:0x1190640, schema binding client.dll:0x10a7310, data description map client.dll:0x10a7290
IMPLEMENT_ENTITY_CLASS_INFO(C_DOTA_LightInfo, C_BaseEntity, "ent_dota_lightinfo", "C_DOTA_LightInfo",
                            &SchemaClassBindingStorage<C_DOTA_LightInfo>::s_Binding, &g_C_DOTA_LightInfo_DataDescMap);
// src: client.dll:0x9824e0 (560 B): getter; cache pointer client.dll:0x1161dc8, initialiser client.dll:0x062720 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_DOTA_LightInfo);
ENTITY_CLASS_GETTER(C_DOTA_LightInfo, C_BaseEntity)

} // namespace ClientEntityClassInit
