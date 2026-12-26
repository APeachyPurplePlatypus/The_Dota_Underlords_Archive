// src: str (class name strings of the 52 client.dll entity classes whose getter is out of line: each getter's
//      class info names the class); disasm client.dll:0x002570 (21 B), 0x002ba0, 0x062720.
// Dynamic initialisers of the entity-class cache pointers: `g_pEntityClass_<class> = GetEntityClass_<class>()`
// (ENTITY_CLASS_INSTANCE of source2/entity_class_init.h). The variable is the pointer the getter itself tests;
// each line's comment gives the initialiser, the pointer and the getter it calls. The getters are reached through
// their declarations here (their bodies are recorded in the entity-class getter sources; a class whose getter source
// holds the whole registration has its initialiser there).
#include "source2/entity_class_init.h"

namespace ClientEntityClassInit {
using namespace EntityClassInit;

// src: client.dll:0x002570 (21 B) pointer client.dll:0x1143f18, getter client.dll:0x07d7f0 str "CPointOffScreenIndicatorUi"
DECLARE_ENTITY_CLASS(CPointOffScreenIndicatorUi);
ENTITY_CLASS_INSTANCE(CPointOffScreenIndicatorUi);
// src: client.dll:0x002ba0 (21 B) pointer client.dll:0x1144198, getter client.dll:0x0813d0 str "C_PointClientUIWorldTextPanel"
DECLARE_ENTITY_CLASS(C_PointClientUIWorldTextPanel);
ENTITY_CLASS_INSTANCE(C_PointClientUIWorldTextPanel);
// src: client.dll:0x002c60 (21 B) pointer client.dll:0x1144348, getter client.dll:0x081c60 str "C_PointHintUi"
DECLARE_ENTITY_CLASS(C_PointHintUi);
ENTITY_CLASS_INSTANCE(C_PointHintUi);
// src: client.dll:0x021a90 (21 B) pointer client.dll:0x1149778, getter client.dll:0x2865a0 str "C_PointEntity"
DECLARE_ENTITY_CLASS(C_PointEntity);
ENTITY_CLASS_INSTANCE(C_PointEntity);
// src: client.dll:0x022710 (21 B) pointer client.dll:0x1149e48, getter client.dll:0x266f90 str "C_EnvCubemapBox"
DECLARE_ENTITY_CLASS(C_EnvCubemapBox);
ENTITY_CLASS_INSTANCE(C_EnvCubemapBox);
// src: client.dll:0x022e70 (21 B) pointer client.dll:0x114a1c8, getter client.dll:0x276580 str "C_EnvSky"
DECLARE_ENTITY_CLASS(C_EnvSky);
ENTITY_CLASS_INSTANCE(C_EnvSky);
// src: client.dll:0x0235a0 (21 B) pointer client.dll:0x114a738, getter client.dll:0x27e380 str "C_TonemapController2Alias_env_tonemap_controller2"
DECLARE_ENTITY_CLASS(C_TonemapController2Alias_env_tonemap_controller2);
ENTITY_CLASS_INSTANCE(C_TonemapController2Alias_env_tonemap_controller2);
// src: client.dll:0x024130 (21 B) pointer client.dll:0x114a9a8, getter client.dll:0x286d80 str "C_FogController"
DECLARE_ENTITY_CLASS(C_FogController);
ENTITY_CLASS_INSTANCE(C_FogController);
// src: client.dll:0x024150 (21 B) pointer client.dll:0x114aa38, getter client.dll:0x28b2d0 str "CInfoTarget"
DECLARE_ENTITY_CLASS(CInfoTarget);
ENTITY_CLASS_INSTANCE(CInfoTarget);
// src: client.dll:0x0241a0 (21 B) pointer client.dll:0x114aac8, getter client.dll:0x28b670 str "CInfoParticleTarget"
DECLARE_ENTITY_CLASS(CInfoParticleTarget);
ENTITY_CLASS_INSTANCE(CInfoParticleTarget);
// src: client.dll:0x024600 (21 B) pointer client.dll:0x114ac78, getter client.dll:0x28c6d0 str "CInfoWorldLayer"
DECLARE_ENTITY_CLASS(CInfoWorldLayer);
ENTITY_CLASS_INSTANCE(CInfoWorldLayer);
// src: client.dll:0x025360 (21 B) pointer client.dll:0x114b038, getter client.dll:0x28e780 str "C_LightEnvironmentEntity"
DECLARE_ENTITY_CLASS(C_LightEnvironmentEntity);
ENTITY_CLASS_INSTANCE(C_LightEnvironmentEntity);
// src: client.dll:0x025740 (21 B) pointer client.dll:0x114b808, getter client.dll:0x290ad0 str "C_PostProcessingVolume"
DECLARE_ENTITY_CLASS(C_PostProcessingVolume);
ENTITY_CLASS_INSTANCE(C_PostProcessingVolume);
// src: client.dll:0x025d10 (21 B) pointer client.dll:0x114c018, getter client.dll:0x299200 str "C_Beam"
DECLARE_ENTITY_CLASS(C_Beam);
ENTITY_CLASS_INSTANCE(C_Beam);
// src: client.dll:0x025fc0 (21 B) pointer client.dll:0x114c1d8, getter client.dll:0x29a540 str "C_GameRulesProxy"
DECLARE_ENTITY_CLASS(C_GameRulesProxy);
ENTITY_CLASS_INSTANCE(C_GameRulesProxy);
// src: client.dll:0x0292b0 (21 B) pointer client.dll:0x114cec8, getter client.dll:0x2f92d0 str "C_BaseAnimating"
DECLARE_ENTITY_CLASS(C_BaseAnimating);
ENTITY_CLASS_INSTANCE(C_BaseAnimating);
// src: client.dll:0x029370 (21 B) pointer client.dll:0x114d478, getter client.dll:0x303270 str "C_BaseModelEntity"
DECLARE_ENTITY_CLASS(C_BaseModelEntity);
ENTITY_CLASS_INSTANCE(C_BaseModelEntity);
// src: client.dll:0x0293d0 (21 B) pointer client.dll:0x114d608, getter client.dll:0x302ed0 str "CServerOnlyModelEntity"
DECLARE_ENTITY_CLASS(CServerOnlyModelEntity);
ENTITY_CLASS_INSTANCE(CServerOnlyModelEntity);
// src: client.dll:0x029980 (21 B) pointer client.dll:0x114db38, getter client.dll:0x302a80 str "C_BaseEntity"
DECLARE_ENTITY_CLASS(C_BaseEntity);
ENTITY_CLASS_INSTANCE(C_BaseEntity);
// src: client.dll:0x02a310 (21 B) pointer client.dll:0x114e0c8, getter client.dll:0x2fd6b0 str "C_ButtonTimed"
DECLARE_ENTITY_CLASS(C_ButtonTimed);
ENTITY_CLASS_INSTANCE(C_ButtonTimed);
// src: client.dll:0x02a600 (21 B) pointer client.dll:0x114e718, getter client.dll:0x303510 str "C_PrecipitationBlocker"
DECLARE_ENTITY_CLASS(C_PrecipitationBlocker);
ENTITY_CLASS_INSTANCE(C_PrecipitationBlocker);
// src: client.dll:0x02a650 (21 B) pointer client.dll:0x114f768, getter client.dll:0x3037c0 str "CClient_Precipitation"
DECLARE_ENTITY_CLASS(CClient_Precipitation);
ENTITY_CLASS_INSTANCE(CClient_Precipitation);
// src: client.dll:0x02a670 (21 B) pointer client.dll:0x114f7f8, getter client.dll:0x303a80 str "C_EnvWindClientside"
DECLARE_ENTITY_CLASS(C_EnvWindClientside);
ENTITY_CLASS_INSTANCE(C_EnvWindClientside);
// src: client.dll:0x02a690 (21 B) pointer client.dll:0x114f888, getter client.dll:0x303f90 str "C_EntityDissolve"
DECLARE_ENTITY_CLASS(C_EntityDissolve);
ENTITY_CLASS_INSTANCE(C_EntityDissolve);
// src: client.dll:0x02b2a0 (21 B) pointer client.dll:0x114fbe8, getter client.dll:0x305270 str "C_FuncOccluder"
DECLARE_ENTITY_CLASS(C_FuncOccluder);
ENTITY_CLASS_INSTANCE(C_FuncOccluder);
// src: client.dll:0x02b2f0 (21 B) pointer client.dll:0x114fc78, getter client.dll:0x305610 str "C_FuncRotating"
DECLARE_ENTITY_CLASS(C_FuncRotating);
ENTITY_CLASS_INSTANCE(C_FuncRotating);
// src: client.dll:0x02bd80 (21 B) pointer client.dll:0x11501a8, getter client.dll:0x3078e0 str "C_RopeKeyframe"
DECLARE_ENTITY_CLASS(C_RopeKeyframe);
ENTITY_CLASS_INSTANCE(C_RopeKeyframe);
// src: client.dll:0x02be10 (21 B) pointer client.dll:0x11502d8, getter client.dll:0x307e90 str "C_SceneEntity"
DECLARE_ENTITY_CLASS(C_SceneEntity);
ENTITY_CLASS_INSTANCE(C_SceneEntity);
// src: client.dll:0x02c120 (21 B) pointer client.dll:0x1150848, getter client.dll:0x3086f0 str "C_TintController"
DECLARE_ENTITY_CLASS(C_TintController);
ENTITY_CLASS_INSTANCE(C_TintController);
// src: client.dll:0x02c610 (21 B) pointer client.dll:0x1150a58, getter client.dll:0x308a10 str "C_TriggerVolume"
DECLARE_ENTITY_CLASS(C_TriggerVolume);
ENTITY_CLASS_INSTANCE(C_TriggerVolume);
// src: client.dll:0x02c660 (21 B) pointer client.dll:0x1150ae8, getter client.dll:0x308ce0 str "C_TriggerLerpObject"
DECLARE_ENTITY_CLASS(C_TriggerLerpObject);
ENTITY_CLASS_INSTANCE(C_TriggerLerpObject);
// src: client.dll:0x02cbd0 (21 B) pointer client.dll:0x1151650, getter client.dll:0x30f570 str "CLogicRelay"
DECLARE_ENTITY_CLASS(CLogicRelay);
ENTITY_CLASS_INSTANCE(CLogicRelay);
// src: client.dll:0x02cc10 (21 B) pointer client.dll:0x1151658, getter client.dll:0x30f920 str "C_ParticleSystem"
DECLARE_ENTITY_CLASS(C_ParticleSystem);
ENTITY_CLASS_INSTANCE(C_ParticleSystem);
// src: client.dll:0x0323e0 (21 B) pointer client.dll:0x1152898, getter client.dll:0x62f040 str "C_DacShadowmapBoundary"
DECLARE_ENTITY_CLASS(C_DacShadowmapBoundary);
ENTITY_CLASS_INSTANCE(C_DacShadowmapBoundary);
// src: client.dll:0x032650 (21 B) pointer client.dll:0x11529b8, getter client.dll:0x61f1c0 str "C_DAC_Underlord"
DECLARE_ENTITY_CLASS(C_DAC_Underlord);
ENTITY_CLASS_INSTANCE(C_DAC_Underlord);
// src: client.dll:0x032a30 (21 B) pointer client.dll:0x1152ce8, getter client.dll:0x632920 str "CDACWorldParticleSystem"
DECLARE_ENTITY_CLASS(CDACWorldParticleSystem);
ENTITY_CLASS_INSTANCE(CDACWorldParticleSystem);
// src: client.dll:0x037770 (21 B) pointer client.dll:0x1153718, getter client.dll:0x667400 str "C_DACGameRulesProxy"
DECLARE_ENTITY_CLASS(C_DACGameRulesProxy);
ENTITY_CLASS_INSTANCE(C_DACGameRulesProxy);
// src: client.dll:0x03ee80 (21 B) pointer client.dll:0x1156e08, getter client.dll:0x7a11d0 str "C_World"
DECLARE_ENTITY_CLASS(C_World);
ENTITY_CLASS_INSTANCE(C_World);
// src: client.dll:0x042660 (21 B) pointer client.dll:0x1158588, getter client.dll:0x7ef610 str "C_ColorCorrectionVolume"
DECLARE_ENTITY_CLASS(C_ColorCorrectionVolume);
ENTITY_CLASS_INSTANCE(C_ColorCorrectionVolume);
// src: client.dll:0x042880 (21 B) pointer client.dll:0x1158618, getter client.dll:0x7f0f60 str "C_DynamicLight"
DECLARE_ENTITY_CLASS(C_DynamicLight);
ENTITY_CLASS_INSTANCE(C_DynamicLight);
// src: client.dll:0x042ca0 (21 B) pointer client.dll:0x11586a8, getter client.dll:0x7f43b0 str "C_EnvDOFController"
DECLARE_ENTITY_CLASS(C_EnvDOFController);
ENTITY_CLASS_INSTANCE(C_EnvDOFController);
// src: client.dll:0x042ef0 (21 B) pointer client.dll:0x11587c8, getter client.dll:0x7f5a70 str "C_EnvScreenOverlay"
DECLARE_ENTITY_CLASS(C_EnvScreenOverlay);
ENTITY_CLASS_INSTANCE(C_EnvScreenOverlay);
// src: client.dll:0x042f40 (21 B) pointer client.dll:0x1158858, getter client.dll:0x7f6140 str "C_EnvScreenEffect"
DECLARE_ENTITY_CLASS(C_EnvScreenEffect);
ENTITY_CLASS_INSTANCE(C_EnvScreenEffect);
// src: client.dll:0x043020 (21 B) pointer client.dll:0x11588e8, getter client.dll:0x7f6960 str "C_FuncAreaPortalWindow"
DECLARE_ENTITY_CLASS(C_FuncAreaPortalWindow);
ENTITY_CLASS_INSTANCE(C_FuncAreaPortalWindow);
// src: client.dll:0x0432f0 (21 B) pointer client.dll:0x1158a08, getter client.dll:0x7f82e0 str "C_Func_LOD"
DECLARE_ENTITY_CLASS(C_Func_LOD);
ENTITY_CLASS_INSTANCE(C_Func_LOD);
// src: client.dll:0x04be90 (21 B) pointer client.dll:0x115c4c8, getter client.dll:0x837fc0 str "CHapticRelay"
DECLARE_ENTITY_CLASS(CHapticRelay);
ENTITY_CLASS_INSTANCE(CHapticRelay);
// src: client.dll:0x04cfe0 (21 B) pointer client.dll:0x115c828, getter client.dll:0x84c090 str "C_GenericFlexCyclerAlias_cycler"
DECLARE_ENTITY_CLASS(C_GenericFlexCyclerAlias_cycler);
ENTITY_CLASS_INSTANCE(C_GenericFlexCyclerAlias_cycler);
// src: client.dll:0x051fa0 (21 B) pointer client.dll:0x115d698, getter client.dll:0x8777c0 str "C_PointHMDAnchorOverride"
DECLARE_ENTITY_CLASS(C_PointHMDAnchorOverride);
ENTITY_CLASS_INSTANCE(C_PointHMDAnchorOverride);
// src: client.dll:0x05d9f0 (21 B) pointer client.dll:0x1160898, getter client.dll:0x8dfc00 str "C_BaseAttributableItem"
DECLARE_ENTITY_CLASS(C_BaseAttributableItem);
ENTITY_CLASS_INSTANCE(C_BaseAttributableItem);
// src: client.dll:0x062110 (21 B) pointer client.dll:0x1161a68, getter client.dll:0x5c4590 str "C_EnvDeferredLightClientOnly"
DECLARE_ENTITY_CLASS(C_EnvDeferredLightClientOnly);
ENTITY_CLASS_INSTANCE(C_EnvDeferredLightClientOnly);
// src: client.dll:0x062160 (21 B) pointer client.dll:0x1161af8, getter client.dll:0x5cabf0 str "C_GlobalLight"
DECLARE_ENTITY_CLASS(C_GlobalLight);
ENTITY_CLASS_INSTANCE(C_GlobalLight);
// src: client.dll:0x062720 (21 B) pointer client.dll:0x1161dc8, getter client.dll:0x9824e0 str "C_DOTA_LightInfo"
DECLARE_ENTITY_CLASS(C_DOTA_LightInfo);
ENTITY_CLASS_INSTANCE(C_DOTA_LightInfo);

} // namespace ClientEntityClassInit
