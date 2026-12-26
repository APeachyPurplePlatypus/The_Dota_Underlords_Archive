// src: str (designer / class / description strings of 35 client.dll entity classes; each class info names its class);
//      disasm client.dll:0x002320 (587 B), 0x305270, 0x837fc0.
// Entity class registrations in the shared-header form (source2/entity_class_init.h), one block per class in
// address order: the class info (designer name, C++ name, description, schema binding, data description map; a base
// class whose info is expanded in its derived classes' getters is given first) and the getter. A getter that only
// its own cache-pointer initialiser calls is expanded there (IMPLEMENT_ENTITY_CLASS: the initialiser is the shipped
// function); the others stay out of line and their 21-byte initialisers are in entity_class_instances_client.cpp.
// This source holds the classes that have (or whose expanded base has) a recorded data description: those maps are
// the classes' own m_DataMap, so the classes come from their shared headers.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"
#include "source2/client_base_trigger.h"
#include "source2/client_entities.h"
#include "source2/client_generic_flex_cycler.h"
#include "source2/client_logic_relay.h"
#include "source2/client_point_entity.h"
#include "source2/client_point_hint_ui.h"

class CPointOffScreenIndicatorUi;
class C_PointClientUIWorldTextPanel;
class CInfoTarget;
class CInfoParticleTarget;
class C_PostProcessingVolume;
class C_Beam;
class CServerOnlyModelEntity;
class C_PrecipitationBlocker;
class CClient_Precipitation;
class C_EntityDissolve;
class C_FuncOccluder;
class C_FuncRotating;
class C_RopeKeyframe;
class C_SceneEntity;
class C_TriggerVolume;
class C_ParticleSystem;
class CDACWorldParticleSystem;
class C_World;
class C_ColorCorrectionVolume;
class C_DynamicLight;
class C_EnvDOFController;
class C_EnvScreenOverlay;
class C_EnvScreenEffect;
class C_FuncAreaPortalWindow;
class C_Func_LOD;
class CHapticRelay;

template <> ScriptClassDesc_t* GetScriptDesc<C_BaseModelEntity>(); // src: client.dll:0x2fb400 (script description getter of C_BaseModelEntity)
template <> ScriptClassDesc_t* GetScriptDesc<C_BaseEntity>(); // src: client.dll:0x2fdfc0 (script description getter of C_BaseEntity)
template <> ScriptClassDesc_t* GetScriptDesc<C_BaseFlex>(); // src: client.dll:0x2fe8d0 (script description getter of C_BaseFlex)

namespace ClientEntityClassInit {
using namespace EntityClassInit;

DECLARE_ENTITY_CLASS_INFO(C_BaseClientUIEntity); // src: client.dll:0x074150 (class info getter of C_BaseClientUIEntity, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(C_BaseEntity); // src: client.dll:0x090ac0 (class info getter of C_BaseEntity, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(C_BaseToggle); // src: client.dll:0x290930 (class info getter of C_BaseToggle, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(C_BaseFlex); // src: client.dll:0x2fbfa0 (class info getter of C_BaseFlex, out of line in the shipped module)

// src: str "point_clientui_world_panel" / "C_PointClientUIWorldPanel"; info static client.dll:0x11314d8, schema binding client.dll:0x104fda0, data description map client.dll:0x1051d48
IMPLEMENT_ENTITY_CLASS_INFO(C_PointClientUIWorldPanel, C_BaseClientUIEntity, "point_clientui_world_panel", "C_PointClientUIWorldPanel",
                            &SchemaClassBindingStorage<C_PointClientUIWorldPanel>::s_Binding, &C_PointClientUIWorldPanel::m_DataMap);
// src: client.dll:0x002320 (587 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x11313c0
DECLARE_ENTITY_CLASS(C_PointClientUIWorldPanel);
IMPLEMENT_ENTITY_CLASS(C_PointClientUIWorldPanel, C_BaseModelEntity);

// src: str "CLogicalEntity" (no designer name); info static client.dll:0x1184670, schema binding client.dll:0x1067490, data description map client.dll:0x10906a8
IMPLEMENT_ENTITY_CLASS_INFO(CLogicalEntity, C_BaseEntity, nullptr, "CLogicalEntity",
                            &SchemaClassBindingStorage<CLogicalEntity>::s_Binding, &CLogicalEntity::m_DataMap);
// src: client.dll:0x0299a0 (580 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x11846b0
DECLARE_ENTITY_CLASS(CLogicalEntity);
IMPLEMENT_ENTITY_CLASS(CLogicalEntity, C_BaseEntity);

// src: str "func_button" / "C_BaseButton"; info static client.dll:0x1184d48, schema binding client.dll:0x1065640, data description map client.dll:0x1090600
IMPLEMENT_ENTITY_CLASS_INFO(C_BaseButton, C_BaseToggle, "func_button", "C_BaseButton",
                            &SchemaClassBindingStorage<C_BaseButton>::s_Binding, &C_BaseButton::m_DataMap);
// src: client.dll:0x02a0c0 (587 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1184d90
DECLARE_ENTITY_CLASS(C_BaseButton);
IMPLEMENT_ENTITY_CLASS(C_BaseButton, C_BaseModelEntity);

// src: str "C_BaseTrigger" (no designer name); info static client.dll:0x11824f8, schema binding client.dll:0x106c900, data description map client.dll:0x1092460
IMPLEMENT_ENTITY_CLASS_INFO(C_BaseTrigger, C_BaseToggle, nullptr, "C_BaseTrigger",
                            &SchemaClassBindingStorage<C_BaseTrigger>::s_Binding, &C_BaseTrigger::m_DataMap);
// src: client.dll:0x02c170 (580 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1186100
DECLARE_ENTITY_CLASS(C_BaseTrigger);
IMPLEMENT_ENTITY_CLASS(C_BaseTrigger, C_BaseModelEntity);

// src: str "C_FlexCycler" (no designer name); info static client.dll:0x1189450, schema binding client.dll:0x106d540, data description map client.dll:0x1096e70
IMPLEMENT_ENTITY_CLASS_INFO(C_FlexCycler, C_BaseFlex, nullptr, "C_FlexCycler",
                            &SchemaClassBindingStorage<C_FlexCycler>::s_Binding, &C_FlexCycler::m_DataMap);
// src: client.dll:0x02c780 (580 B): initialiser of the cache pointer, getter expanded in it; class static client.dll:0x1189490
DECLARE_ENTITY_CLASS(C_FlexCycler);
IMPLEMENT_ENTITY_CLASS(C_FlexCycler, C_BaseFlex);

extern datamap_t g_CPointOffScreenIndicatorUi_DataDescMap; // src: client.dll:0x1050d20; guess: name (the class's m_DataMap)
// src: str "point_offscreen_indicator_ui" / "CPointOffScreenIndicatorUi"; info static client.dll:0x1131378, schema binding client.dll:0x104fe10, data description map client.dll:0x1050d20
IMPLEMENT_ENTITY_CLASS_INFO(CPointOffScreenIndicatorUi, C_PointClientUIWorldPanel, "point_offscreen_indicator_ui", "CPointOffScreenIndicatorUi",
                            &SchemaClassBindingStorage<CPointOffScreenIndicatorUi>::s_Binding, &g_CPointOffScreenIndicatorUi_DataDescMap);
// src: client.dll:0x07d7f0 (695 B): getter; cache pointer client.dll:0x1143f18, initialiser client.dll:0x002570 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(CPointOffScreenIndicatorUi);
ENTITY_CLASS_GETTER(CPointOffScreenIndicatorUi, C_BaseModelEntity)

extern datamap_t g_C_PointClientUIWorldTextPanel_DataDescMap; // src: client.dll:0x1050ce8; guess: name (the class's m_DataMap)
// src: str "point_clientui_world_text_panel" / "C_PointClientUIWorldTextPanel"; info static client.dll:0x11311a8, schema binding client.dll:0x104fe80, data description map client.dll:0x1050ce8
IMPLEMENT_ENTITY_CLASS_INFO(C_PointClientUIWorldTextPanel, C_PointClientUIWorldPanel, "point_clientui_world_text_panel", "C_PointClientUIWorldTextPanel",
                            &SchemaClassBindingStorage<C_PointClientUIWorldTextPanel>::s_Binding, &g_C_PointClientUIWorldTextPanel_DataDescMap);
// src: client.dll:0x0813d0 (695 B): getter; cache pointer client.dll:0x1144198, initialiser client.dll:0x002ba0 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_PointClientUIWorldTextPanel);
ENTITY_CLASS_GETTER(C_PointClientUIWorldTextPanel, C_BaseModelEntity)

extern datamap_t g_C_PointHintUi_DataDescMap; // src: client.dll:0x1050a70; guess: name (the class's m_DataMap)
// src: str "point_hint_ui" / "C_PointHintUi"; info static client.dll:0x1130d88, schema binding client.dll:0x104ffd0, data description map client.dll:0x1050a70
IMPLEMENT_ENTITY_CLASS_INFO(C_PointHintUi, C_PointClientUIWorldPanel, "point_hint_ui", "C_PointHintUi",
                            &SchemaClassBindingStorage<C_PointHintUi>::s_Binding, &g_C_PointHintUi_DataDescMap);
// src: client.dll:0x081c60 (695 B): getter; cache pointer client.dll:0x1144348, initialiser client.dll:0x002c60 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_PointHintUi);
ENTITY_CLASS_GETTER(C_PointHintUi, C_BaseModelEntity)

// src: str "C_PointEntity" (no designer name); info static client.dll:0x11822d8, schema binding client.dll:0x1059590, data description map client.dll:0x105a000
IMPLEMENT_ENTITY_CLASS_INFO(C_PointEntity, C_BaseEntity, nullptr, "C_PointEntity",
                            &SchemaClassBindingStorage<C_PointEntity>::s_Binding, &C_PointEntity::m_DataMap);
extern datamap_t g_CInfoTarget_DataDescMap; // src: client.dll:0x105d090; guess: name (the class's m_DataMap)
// src: str "info_target" / "CInfoTarget"; info static client.dll:0x1182c30, schema binding client.dll:0x105a5f0, data description map client.dll:0x105d090
IMPLEMENT_ENTITY_CLASS_INFO(CInfoTarget, C_PointEntity, "info_target", "CInfoTarget",
                            &SchemaClassBindingStorage<CInfoTarget>::s_Binding, &g_CInfoTarget_DataDescMap);
// src: client.dll:0x28b2d0 (688 B): getter; cache pointer client.dll:0x114aa38, initialiser client.dll:0x024150 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(CInfoTarget);
ENTITY_CLASS_GETTER(CInfoTarget, C_BaseEntity)

extern datamap_t g_CInfoParticleTarget_DataDescMap; // src: client.dll:0x105d048; guess: name (the class's m_DataMap)
// src: str "info_particle_target" / "CInfoParticleTarget"; info static client.dll:0x1182bf8, schema binding client.dll:0x105a660, data description map client.dll:0x105d048
IMPLEMENT_ENTITY_CLASS_INFO(CInfoParticleTarget, C_PointEntity, "info_particle_target", "CInfoParticleTarget",
                            &SchemaClassBindingStorage<CInfoParticleTarget>::s_Binding, &g_CInfoParticleTarget_DataDescMap);
// src: client.dll:0x28b670 (688 B): getter; cache pointer client.dll:0x114aac8, initialiser client.dll:0x0241a0 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(CInfoParticleTarget);
ENTITY_CLASS_GETTER(CInfoParticleTarget, C_BaseEntity)

extern datamap_t g_C_PostProcessingVolume_DataDescMap; // src: client.dll:0x105b120; guess: name (the class's m_DataMap)
// src: str "post_processing_volume" / "C_PostProcessingVolume"; info static client.dll:0x11824b8, schema binding client.dll:0x105aa50, data description map client.dll:0x105b120
IMPLEMENT_ENTITY_CLASS_INFO(C_PostProcessingVolume, C_BaseTrigger, "post_processing_volume", "C_PostProcessingVolume",
                            &SchemaClassBindingStorage<C_PostProcessingVolume>::s_Binding, &g_C_PostProcessingVolume_DataDescMap);
// src: client.dll:0x290ad0 (688 B): getter; cache pointer client.dll:0x114b808, initialiser client.dll:0x025740 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_PostProcessingVolume);
ENTITY_CLASS_GETTER(C_PostProcessingVolume, C_BaseModelEntity)

// src: str "basemodelentity" / "C_BaseModelEntity"; info static client.dll:0x1131808, schema binding client.dll:0x106a1c0, data description map client.dll:0x107d240
IMPLEMENT_ENTITY_CLASS_INFO(C_BaseModelEntity, C_BaseEntity, "basemodelentity", "C_BaseModelEntity",
                            &SchemaClassBindingStorage<C_BaseModelEntity>::s_Binding, &C_BaseModelEntity::m_DataMap);
extern datamap_t g_C_Beam_DataDescMap; // src: client.dll:0x1090800; guess: name (the class's m_DataMap)
// src: str "beam" / "C_Beam"; info static client.dll:0x1183698, schema binding client.dll:0x105fb80, data description map client.dll:0x1090800
IMPLEMENT_ENTITY_CLASS_INFO(C_Beam, C_BaseModelEntity, "beam", "C_Beam",
                            &SchemaClassBindingStorage<C_Beam>::s_Binding, &g_C_Beam_DataDescMap);
// src: client.dll:0x299200 (695 B): getter; cache pointer client.dll:0x114c018, initialiser client.dll:0x025d10 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_Beam);
ENTITY_CLASS_GETTER(C_Beam, C_BaseModelEntity)

extern datamap_t g_C_ButtonTimed_DataDescMap; // src: client.dll:0x1090638; guess: name (the class's m_DataMap)
// src: str "C_ButtonTimed" (no designer name); info static client.dll:0x11849c0, schema binding client.dll:0x1065720, data description map client.dll:0x1090638
IMPLEMENT_ENTITY_CLASS_INFO(C_ButtonTimed, C_BaseButton, nullptr, "C_ButtonTimed",
                            &SchemaClassBindingStorage<C_ButtonTimed>::s_Binding, &g_C_ButtonTimed_DataDescMap);
// src: client.dll:0x2fd6b0 (688 B): getter; cache pointer client.dll:0x114e0c8, initialiser client.dll:0x02a310 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_ButtonTimed);
ENTITY_CLASS_GETTER(C_ButtonTimed, C_BaseModelEntity)

extern datamap_t g_CServerOnlyModelEntity_DataDescMap; // src: client.dll:0x107ce80; guess: name (the class's m_DataMap)
// src: str "CServerOnlyModelEntity" (no designer name); info static client.dll:0x1185858, schema binding client.dll:0x1068b90, data description map client.dll:0x107ce80
IMPLEMENT_ENTITY_CLASS_INFO(CServerOnlyModelEntity, C_BaseModelEntity, nullptr, "CServerOnlyModelEntity",
                            &SchemaClassBindingStorage<CServerOnlyModelEntity>::s_Binding, &g_CServerOnlyModelEntity_DataDescMap);
// src: client.dll:0x302ed0 (688 B): getter; cache pointer client.dll:0x114d608, initialiser client.dll:0x0293d0 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(CServerOnlyModelEntity);
ENTITY_CLASS_GETTER(CServerOnlyModelEntity, C_BaseModelEntity)

extern datamap_t g_C_PrecipitationBlocker_DataDescMap; // src: client.dll:0x106c8b0; guess: name (the class's m_DataMap)
// src: str "C_PrecipitationBlocker" (no designer name); info static client.dll:0x11885b0, schema binding client.dll:0x106c970, data description map client.dll:0x106c8b0
IMPLEMENT_ENTITY_CLASS_INFO(C_PrecipitationBlocker, C_BaseModelEntity, nullptr, "C_PrecipitationBlocker",
                            &SchemaClassBindingStorage<C_PrecipitationBlocker>::s_Binding, &g_C_PrecipitationBlocker_DataDescMap);
// src: client.dll:0x303510 (688 B): getter; cache pointer client.dll:0x114e718, initialiser client.dll:0x02a600 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_PrecipitationBlocker);
ENTITY_CLASS_GETTER(C_PrecipitationBlocker, C_BaseModelEntity)

extern datamap_t g_CClient_Precipitation_DataDescMap; // src: client.dll:0x10a2d08; guess: name (the class's m_DataMap)
// src: str "func_precipitation" / "CClient_Precipitation"; info static client.dll:0x1188578, schema binding client.dll:0x106ca50, data description map client.dll:0x10a2d08
IMPLEMENT_ENTITY_CLASS_INFO(CClient_Precipitation, C_BaseModelEntity, "func_precipitation", "CClient_Precipitation",
                            &SchemaClassBindingStorage<CClient_Precipitation>::s_Binding, &g_CClient_Precipitation_DataDescMap);
// src: client.dll:0x3037c0 (695 B): getter; cache pointer client.dll:0x114f768, initialiser client.dll:0x02a650 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(CClient_Precipitation);
ENTITY_CLASS_GETTER(CClient_Precipitation, C_BaseModelEntity)

extern datamap_t g_C_EntityDissolve_DataDescMap; // src: client.dll:0x106c6d0; guess: name (the class's m_DataMap)
// src: str "env_entity_dissolver" / "C_EntityDissolve"; info static client.dll:0x1188290, schema binding client.dll:0x106cac0, data description map client.dll:0x106c6d0
IMPLEMENT_ENTITY_CLASS_INFO(C_EntityDissolve, C_BaseModelEntity, "env_entity_dissolver", "C_EntityDissolve",
                            &SchemaClassBindingStorage<C_EntityDissolve>::s_Binding, &g_C_EntityDissolve_DataDescMap);
// src: client.dll:0x303f90 (695 B): getter; cache pointer client.dll:0x114f888, initialiser client.dll:0x02a690 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_EntityDissolve);
ENTITY_CLASS_GETTER(C_EntityDissolve, C_BaseModelEntity)

extern datamap_t g_C_FuncOccluder_DataDescMap; // src: client.dll:0x106bdf0; guess: name (the class's m_DataMap)
// src: str "C_FuncOccluder" (no designer name); info static client.dll:0x11879e0, schema binding client.dll:0x106ceb0, data description map client.dll:0x106bdf0
IMPLEMENT_ENTITY_CLASS_INFO(C_FuncOccluder, C_BaseModelEntity, nullptr, "C_FuncOccluder",
                            &SchemaClassBindingStorage<C_FuncOccluder>::s_Binding, &g_C_FuncOccluder_DataDescMap);
// src: client.dll:0x305270 (688 B): getter; cache pointer client.dll:0x114fbe8, initialiser client.dll:0x02b2a0 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_FuncOccluder);
ENTITY_CLASS_GETTER(C_FuncOccluder, C_BaseModelEntity)

extern datamap_t g_C_FuncRotating_DataDescMap; // src: client.dll:0x106bdb8; guess: name (the class's m_DataMap)
// src: str "C_FuncRotating" (no designer name); info static client.dll:0x11877b0, schema binding client.dll:0x106cd60, data description map client.dll:0x106bdb8
IMPLEMENT_ENTITY_CLASS_INFO(C_FuncRotating, C_BaseModelEntity, nullptr, "C_FuncRotating",
                            &SchemaClassBindingStorage<C_FuncRotating>::s_Binding, &g_C_FuncRotating_DataDescMap);
// src: client.dll:0x305610 (688 B): getter; cache pointer client.dll:0x114fc78, initialiser client.dll:0x02b2f0 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_FuncRotating);
ENTITY_CLASS_GETTER(C_FuncRotating, C_BaseModelEntity)

extern datamap_t g_C_RopeKeyframe_DataDescMap; // src: client.dll:0x106b1e0; guess: name (the class's m_DataMap)
// src: str "keyframe_rope" / "C_RopeKeyframe"; info static client.dll:0x1186a80, schema binding client.dll:0x106d150, data description map client.dll:0x106b1e0
IMPLEMENT_ENTITY_CLASS_INFO(C_RopeKeyframe, C_BaseModelEntity, "keyframe_rope", "C_RopeKeyframe",
                            &SchemaClassBindingStorage<C_RopeKeyframe>::s_Binding, &g_C_RopeKeyframe_DataDescMap);
// src: client.dll:0x3078e0 (695 B): getter; cache pointer client.dll:0x11501a8, initialiser client.dll:0x02bd80 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_RopeKeyframe);
ENTITY_CLASS_GETTER(C_RopeKeyframe, C_BaseModelEntity)

extern datamap_t g_C_SceneEntity_DataDescMap; // src: client.dll:0x106aa38; guess: name (the class's m_DataMap)
// src: str "scripted_scene" / "C_SceneEntity"; info static client.dll:0x1186738, schema binding client.dll:0x106d1c0, data description map client.dll:0x106aa38
IMPLEMENT_ENTITY_CLASS_INFO(C_SceneEntity, C_PointEntity, "scripted_scene", "C_SceneEntity",
                            &SchemaClassBindingStorage<C_SceneEntity>::s_Binding, &g_C_SceneEntity_DataDescMap);
// src: client.dll:0x307e90 (688 B): getter; cache pointer client.dll:0x11502d8, initialiser client.dll:0x02be10 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_SceneEntity);
ENTITY_CLASS_GETTER(C_SceneEntity, C_BaseEntity)

extern datamap_t g_C_TriggerVolume_DataDescMap; // src: client.dll:0x106a7e8; guess: name (the class's m_DataMap)
// src: str "trigger_transition" / "C_TriggerVolume"; info static client.dll:0x1186258, schema binding client.dll:0x106d310, data description map client.dll:0x106a7e8
IMPLEMENT_ENTITY_CLASS_INFO(C_TriggerVolume, C_BaseModelEntity, "trigger_transition", "C_TriggerVolume",
                            &SchemaClassBindingStorage<C_TriggerVolume>::s_Binding, &g_C_TriggerVolume_DataDescMap);
// src: client.dll:0x308a10 (695 B): getter; cache pointer client.dll:0x1150a58, initialiser client.dll:0x02c610 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_TriggerVolume);
ENTITY_CLASS_GETTER(C_TriggerVolume, C_BaseModelEntity)

extern datamap_t g_C_TriggerLerpObject_DataDescMap; // src: client.dll:0x10922d8; guess: name (the class's m_DataMap)
// src: str "C_TriggerLerpObject" (no designer name); info static client.dll:0x1186218, schema binding client.dll:0x106d2a0, data description map client.dll:0x10922d8
IMPLEMENT_ENTITY_CLASS_INFO(C_TriggerLerpObject, C_BaseTrigger, nullptr, "C_TriggerLerpObject",
                            &SchemaClassBindingStorage<C_TriggerLerpObject>::s_Binding, &g_C_TriggerLerpObject_DataDescMap);
// src: client.dll:0x308ce0 (681 B): getter; cache pointer client.dll:0x1150ae8, initialiser client.dll:0x02c660 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_TriggerLerpObject);
ENTITY_CLASS_GETTER(C_TriggerLerpObject, C_BaseModelEntity)

extern datamap_t g_CLogicRelay_DataDescMap; // src: client.dll:0x10872a0; guess: name (the class's m_DataMap)
// src: str "logic_relay" / "CLogicRelay"; info static client.dll:0x1189198, schema binding client.dll:0x106d690, data description map client.dll:0x10872a0
IMPLEMENT_ENTITY_CLASS_INFO(CLogicRelay, CLogicalEntity, "logic_relay", "CLogicRelay",
                            &SchemaClassBindingStorage<CLogicRelay>::s_Binding, &g_CLogicRelay_DataDescMap);
// src: client.dll:0x30f570 (688 B): getter; cache pointer client.dll:0x1151650, initialiser client.dll:0x02cbd0 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(CLogicRelay);
ENTITY_CLASS_GETTER(CLogicRelay, C_BaseEntity)

extern datamap_t g_C_ParticleSystem_DataDescMap; // src: client.dll:0x1087268; guess: name (the class's m_DataMap)
// src: str "info_particle_system" / "C_ParticleSystem"; info static client.dll:0x1189158, schema binding client.dll:0x106d620, data description map client.dll:0x1087268
IMPLEMENT_ENTITY_CLASS_INFO(C_ParticleSystem, C_BaseModelEntity, "info_particle_system", "C_ParticleSystem",
                            &SchemaClassBindingStorage<C_ParticleSystem>::s_Binding, &g_C_ParticleSystem_DataDescMap);
// src: client.dll:0x30f920 (695 B): getter; cache pointer client.dll:0x1151658, initialiser client.dll:0x02cc10 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_ParticleSystem);
ENTITY_CLASS_GETTER(C_ParticleSystem, C_BaseModelEntity)

extern datamap_t g_CDACWorldParticleSystem_DataDescMap; // src: client.dll:0x107d8f0; guess: name (the class's m_DataMap)
// src: str "dota_world_particle_system" / "CDACWorldParticleSystem"; info static client.dll:0x118c8e0, schema binding client.dll:0x107d630, data description map client.dll:0x107d8f0
IMPLEMENT_ENTITY_CLASS_INFO(CDACWorldParticleSystem, C_BaseModelEntity, "dota_world_particle_system", "CDACWorldParticleSystem",
                            &SchemaClassBindingStorage<CDACWorldParticleSystem>::s_Binding, &g_CDACWorldParticleSystem_DataDescMap);
// src: client.dll:0x632920 (695 B): getter; cache pointer client.dll:0x1152ce8, initialiser client.dll:0x032a30 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(CDACWorldParticleSystem);
ENTITY_CLASS_GETTER(CDACWorldParticleSystem, C_BaseModelEntity)

extern datamap_t g_C_World_DataDescMap; // src: client.dll:0x1087350; guess: name (the class's m_DataMap)
// src: str "worldent" / "C_World"; info static client.dll:0x118db60, schema binding client.dll:0x10872e0, data description map client.dll:0x1087350
IMPLEMENT_ENTITY_CLASS_INFO(C_World, C_BaseModelEntity, "worldent", "C_World",
                            &SchemaClassBindingStorage<C_World>::s_Binding, &g_C_World_DataDescMap);
// src: client.dll:0x7a11d0 (695 B): getter; cache pointer client.dll:0x1156e08, initialiser client.dll:0x03ee80 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_World);
ENTITY_CLASS_GETTER(C_World, C_BaseModelEntity)

extern datamap_t g_C_ColorCorrectionVolume_DataDescMap; // src: client.dll:0x1091990; guess: name (the class's m_DataMap)
// src: str "C_ColorCorrectionVolume" (no designer name); info static client.dll:0x118e4f8, schema binding client.dll:0x1090950, data description map client.dll:0x1091990
IMPLEMENT_ENTITY_CLASS_INFO(C_ColorCorrectionVolume, C_BaseTrigger, nullptr, "C_ColorCorrectionVolume",
                            &SchemaClassBindingStorage<C_ColorCorrectionVolume>::s_Binding, &g_C_ColorCorrectionVolume_DataDescMap);
// src: client.dll:0x7ef610 (681 B): getter; cache pointer client.dll:0x1158588, initialiser client.dll:0x042660 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_ColorCorrectionVolume);
ENTITY_CLASS_GETTER(C_ColorCorrectionVolume, C_BaseModelEntity)

extern datamap_t g_C_DynamicLight_DataDescMap; // src: client.dll:0x10915d8; guess: name (the class's m_DataMap)
// src: str "C_DynamicLight" (no designer name); info static client.dll:0x118e458, schema binding client.dll:0x10908e0, data description map client.dll:0x10915d8
IMPLEMENT_ENTITY_CLASS_INFO(C_DynamicLight, C_BaseModelEntity, nullptr, "C_DynamicLight",
                            &SchemaClassBindingStorage<C_DynamicLight>::s_Binding, &g_C_DynamicLight_DataDescMap);
// src: client.dll:0x7f0f60 (688 B): getter; cache pointer client.dll:0x1158618, initialiser client.dll:0x042880 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_DynamicLight);
ENTITY_CLASS_GETTER(C_DynamicLight, C_BaseModelEntity)

extern datamap_t g_C_EnvDOFController_DataDescMap; // src: client.dll:0x1091280; guess: name (the class's m_DataMap)
// src: str "C_EnvDOFController" (no designer name); info static client.dll:0x118e3a8, schema binding client.dll:0x1090aa0, data description map client.dll:0x1091280
IMPLEMENT_ENTITY_CLASS_INFO(C_EnvDOFController, C_PointEntity, nullptr, "C_EnvDOFController",
                            &SchemaClassBindingStorage<C_EnvDOFController>::s_Binding, &g_C_EnvDOFController_DataDescMap);
// src: client.dll:0x7f43b0 (681 B): getter; cache pointer client.dll:0x11586a8, initialiser client.dll:0x042ca0 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_EnvDOFController);
ENTITY_CLASS_GETTER(C_EnvDOFController, C_BaseEntity)

extern datamap_t g_C_EnvScreenOverlay_DataDescMap; // src: client.dll:0x10910c0; guess: name (the class's m_DataMap)
// src: str "C_EnvScreenOverlay" (no designer name); info static client.dll:0x118e2c0, schema binding client.dll:0x1090a30, data description map client.dll:0x10910c0
IMPLEMENT_ENTITY_CLASS_INFO(C_EnvScreenOverlay, C_PointEntity, nullptr, "C_EnvScreenOverlay",
                            &SchemaClassBindingStorage<C_EnvScreenOverlay>::s_Binding, &g_C_EnvScreenOverlay_DataDescMap);
// src: client.dll:0x7f5a70 (681 B): getter; cache pointer client.dll:0x11587c8, initialiser client.dll:0x042ef0 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_EnvScreenOverlay);
ENTITY_CLASS_GETTER(C_EnvScreenOverlay, C_BaseEntity)

extern datamap_t g_C_EnvScreenEffect_DataDescMap; // src: client.dll:0x10910f8; guess: name (the class's m_DataMap)
// src: str "C_EnvScreenEffect" (no designer name); info static client.dll:0x118e300, schema binding client.dll:0x10909c0, data description map client.dll:0x10910f8
IMPLEMENT_ENTITY_CLASS_INFO(C_EnvScreenEffect, C_PointEntity, nullptr, "C_EnvScreenEffect",
                            &SchemaClassBindingStorage<C_EnvScreenEffect>::s_Binding, &g_C_EnvScreenEffect_DataDescMap);
// src: client.dll:0x7f6140 (681 B): getter; cache pointer client.dll:0x1158858, initialiser client.dll:0x042f40 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_EnvScreenEffect);
ENTITY_CLASS_GETTER(C_EnvScreenEffect, C_BaseEntity)

extern datamap_t g_C_FuncAreaPortalWindow_DataDescMap; // src: client.dll:0x1091030; guess: name (the class's m_DataMap)
// src: str "C_FuncAreaPortalWindow" (no designer name); info static client.dll:0x118e288, schema binding client.dll:0x1090b80, data description map client.dll:0x1091030
IMPLEMENT_ENTITY_CLASS_INFO(C_FuncAreaPortalWindow, C_BaseModelEntity, nullptr, "C_FuncAreaPortalWindow",
                            &SchemaClassBindingStorage<C_FuncAreaPortalWindow>::s_Binding, &g_C_FuncAreaPortalWindow_DataDescMap);
// src: client.dll:0x7f6960 (688 B): getter; cache pointer client.dll:0x11588e8, initialiser client.dll:0x043020 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_FuncAreaPortalWindow);
ENTITY_CLASS_GETTER(C_FuncAreaPortalWindow, C_BaseModelEntity)

extern datamap_t g_C_Func_LOD_DataDescMap; // src: client.dll:0x1090f00; guess: name (the class's m_DataMap)
// src: str "C_Func_LOD" (no designer name); info static client.dll:0x118e108, schema binding client.dll:0x1090b10, data description map client.dll:0x1090f00
IMPLEMENT_ENTITY_CLASS_INFO(C_Func_LOD, C_BaseModelEntity, nullptr, "C_Func_LOD",
                            &SchemaClassBindingStorage<C_Func_LOD>::s_Binding, &g_C_Func_LOD_DataDescMap);
// src: client.dll:0x7f82e0 (688 B): getter; cache pointer client.dll:0x1158a08, initialiser client.dll:0x0432f0 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(C_Func_LOD);
ENTITY_CLASS_GETTER(C_Func_LOD, C_BaseModelEntity)

extern datamap_t g_CHapticRelay_DataDescMap; // src: client.dll:0x1096be0; guess: name (the class's m_DataMap)
// src: str "haptic_relay" / "CHapticRelay"; info static client.dll:0x118e920, schema binding client.dll:0x1096f50, data description map client.dll:0x1096be0
IMPLEMENT_ENTITY_CLASS_INFO(CHapticRelay, CLogicalEntity, "haptic_relay", "CHapticRelay",
                            &SchemaClassBindingStorage<CHapticRelay>::s_Binding, &g_CHapticRelay_DataDescMap);
// src: client.dll:0x837fc0 (688 B): getter; cache pointer client.dll:0x115c4c8, initialiser client.dll:0x04be90 (21 B, entity_class_instances_client.cpp)
DECLARE_ENTITY_CLASS(CHapticRelay);
ENTITY_CLASS_GETTER(CHapticRelay, C_BaseEntity)

} // namespace ClientEntityClassInit
