// src: str (designer / class / description strings of 146 server.dll entity classes; each class info names its class);
//      disasm server.dll:0x0019d0 (587 B), 0x828dc0, 0xa6f2c0.
// Entity class registrations in the shared-header form (source2/entity_class_init.h), one block per class in
// address order: the class info (designer name, C++ name, description, schema binding, data description map; a base
// class whose info is expanded in its derived classes' getters is given first) and the getter. A getter that only
// its own cache-pointer initialiser calls is expanded there (IMPLEMENT_ENTITY_CLASS: the initialiser is the shipped
// function); the others stay out of line and their 21-byte initialisers are in entity_class_instances_server.cpp.
// This source holds the classes that have (or whose expanded base has) a recorded data description: those maps are
// the classes' own m_DataMap, so the classes come from their shared headers.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"
#include "source2/server_devtest.h"
#include "source2/server_entities.h"
#include "source2/server_filter_multiple.h"
#include "source2/server_flex_expresser.h"
#include "source2/server_item_generic.h"
#include "source2/server_path_keyframe.h"
#include "source2/server_phys_constraint.h"
#include "source2/server_point_clientui_world_panel.h"
#include "source2/server_prop_vr_tracked_object.h"
#include "source2/server_sound_opvar_obb.h"
#include "source2/server_trigger.h"
#include "source2/server_trigger_multiple.h"

class CPointHintUi;
class CTonemapTrigger;
class CFogTrigger;
class CInfoTarget;
class CInfoParticleTarget;
class CPostProcessingVolume;
class CBaseViewModel;
class CRagdollMagnet;
class CDynamicPropAlias_dynamic_prop;
class CDynamicPropAlias_prop_dynamic_override;
class CEntityBlocker;
class CEntityDissolve;
class CEnvDOFController;
class CEnvPlayerSurfaceTrigger;
class CMessage;
class CFilterProximity;
class CFilterLOS;
class CFilterClass;
class CEnvMicrophone;
class CFuncOccluder;
class CFuncRotating;
class CInfoData;
class CPhysExplosion;
class CPhysImpact;
class CInfoPlayerStart;
class CSoundEnt;
class CSpotlightEnd;
class CTriggerSndSosOpvar;
class CTriggerCallback;
class CTriggerLerpObject;
class CChangeLevel;
class CTriggerTeleport;
class CInfoGameEventProxy;
class CDecal;
class CProjectedDecal;
class CWorld;
class CFuncVehicleClip;
class CFuncIllusionary;
class CFuncVPhysicsClip;
class CFuncInteractionLayerClip;
class CPointClientCommand;
class CPointServerCommand;
class CPointBroadcastClientCommand;
class CColorCorrectionVolume;
class CTargetChangeGravity;
class CDynamicLight;
class CEnvEntityMaker;
class CEnvInstructorHint;
class CEnvInstructorVRHint;
class CInstructorEventEntity;
class CInfoInstructorHintTarget;
class CEnvScreenOverlay;
class CEnvScreenEffect;
class CTextureToggle;
class CEnvZoom;
class CCredits;
class CEnvShake;
class CEnvTilt;
class CEnvSpark;
class CShower;
class CFilterName;
class CFilterModel;
class CFilterContext;
class FilterTeam;
class CFilterMassGreater;
class FilterDamageType;
class FilterHealth;
class CFilterEnemy;
class CFunc_LOD;
class CPointGamestatsCounter;
class CInfoOverlayAccessor;
class CInfoIntermission;
class CScriptItem;
class CLightGlow;
class CPointEntityAlias_water_lod_control;
class CMessageEntity;
class CTriggerBrush;
class CBaseMoveBehavior;
class CKeepUpright;
class CPhysBallSocket;
class CPhysSlideConstraint;
class CPhysFixed;
class CPhysPulley;
class CPhysLength;
class CRagdollConstraint;
class CGenericConstraint;
class CRagdollPropAlias_physics_prop_ragdoll;
class CRagdollPropAttached;
class CSimplePhysicsBrush;
class CSimplePhysicsProp;
class CPointPush;
class CSprayCan;
class CStripWeapons;
class CMovementSpeedMod;
class CPropHMDAvatar;
class CPropVRHand;
class CPointAngularVelocitySensor;
class CPointVelocitySensor;
class COrnamentProp;
class CPhysicsPropAlias_physics_prop;
class CPhysicsPropRespawnable;
class CTriggerSoundscape;
class CBaseDMStart;
class CInfoLandmark;
class CTriggerRemove;
class CScriptTriggerOnce;
class CTriggerLook;
class CTriggerVolume;
class CInfoTeleportDestination;
class CTriggerToggleSave;
class CTriggerSave;
class CTriggerGravity;
class CTriggerProximity;
class CLogicProximity;
class CTriggerPlayerMovement;
class CServerRagdollTrigger;
class CTriggerActiveWeaponDetect;
class CTriggerPhysics;
class CTriggerDetectBulletFire;
class CTriggerDetectExplosion;
class CFuncNavObstruction;
class CInfoSpawnGroupLandmark;

template <> ScriptClassDesc_t* GetScriptDesc<CPointClientUIWorldPanel>(); // src: server.dll:0x09f420 (script description getter of CPointClientUIWorldPanel)
template <> ScriptClassDesc_t* GetScriptDesc<CBaseCombatCharacter>(); // src: server.dll:0x4275e0 (script description getter of CBaseCombatCharacter)
template <> ScriptClassDesc_t* GetScriptDesc<CBaseAnimating>(); // src: server.dll:0x424b40 (script description getter of CBaseAnimating)
template <> ScriptClassDesc_t* GetScriptDesc<CBaseEntity>(); // src: server.dll:0x427f00 (script description getter of CBaseEntity)
template <> ScriptClassDesc_t* GetScriptDesc<CBaseFlex>(); // src: server.dll:0x42e380 (script description getter of CBaseFlex)
template <> ScriptClassDesc_t* GetScriptDesc<CPhysicsProp>(); // src: server.dll:0x445e00 (script description getter of CPhysicsProp)
template <> ScriptClassDesc_t* GetScriptDesc<CBaseTrigger>(); // src: server.dll:0x449460 (script description getter of CBaseTrigger)
template <> ScriptClassDesc_t* GetScriptDesc<CBaseModelEntity>(); // src: server.dll:0x42eef0 (script description getter of CBaseModelEntity)
template <> ScriptClassDesc_t* GetScriptDesc<CInfoData>(); // src: server.dll:0x43e3c0 (script description getter of CInfoData)
template <> ScriptClassDesc_t* GetScriptDesc<CEnvEntityMaker>(); // src: server.dll:0x81f800 (script description getter of CEnvEntityMaker)
template <> ScriptClassDesc_t* GetScriptDesc<CPropHMDAvatar>(); // src: server.dll:0x916fb0 (script description getter of CPropHMDAvatar)
template <> ScriptClassDesc_t* GetScriptDesc<CPropVRHand>(); // src: server.dll:0x91da10 (script description getter of CPropVRHand)

namespace ServerEntityClassInit {
using namespace EntityClassInit;

DECLARE_ENTITY_CLASS_INFO(CBaseClientUIEntity); // src: server.dll:0x09bde0 (class info getter of CBaseClientUIEntity, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CBaseFlex); // src: server.dll:0x0c6d80 (class info getter of CBaseFlex, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CBaseAnimating); // src: server.dll:0x0c6c40 (class info getter of CBaseAnimating, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CBreakableProp); // src: server.dll:0x431070 (class info getter of CBreakableProp, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CLogicalEntity); // src: server.dll:0x3d5cb0 (class info getter of CLogicalEntity, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CBaseToggle); // src: server.dll:0x3c7190 (class info getter of CBaseToggle, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CBaseEntity); // src: server.dll:0x0a3bd0 (class info getter of CBaseEntity, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CTriggerMultiple); // src: server.dll:0x448100 (class info getter of CTriggerMultiple, out of line in the shipped module)

// src: str "point_clientui_world_panel" / "CPointClientUIWorldPanel"; info static server.dll:0x1298888, schema binding server.dll:0x11381a0, data description map server.dll:0x1139580
IMPLEMENT_ENTITY_CLASS_INFO(CPointClientUIWorldPanel, CBaseClientUIEntity, "point_clientui_world_panel", "CPointClientUIWorldPanel",
                            &SchemaClassBindingStorage<CPointClientUIWorldPanel>::s_Binding, &CPointClientUIWorldPanel::m_DataMap);
// src: server.dll:0x0019d0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1298770
DECLARE_ENTITY_CLASS(CPointClientUIWorldPanel);
IMPLEMENT_ENTITY_CLASS(CPointClientUIWorldPanel, CPointClientUIWorldPanel);

// src: str "CBaseCombatCharacter" (no designer name); info static server.dll:0x12992d8, schema binding server.dll:0x1166700, data description map server.dll:0x118d3c0
IMPLEMENT_ENTITY_CLASS_INFO(CBaseCombatCharacter, CBaseFlex, nullptr, "CBaseCombatCharacter",
                            &SchemaClassBindingStorage<CBaseCombatCharacter>::s_Binding, &CBaseCombatCharacter::m_DataMap);
// src: server.dll:0x058a00 (580 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12aaa60
DECLARE_ENTITY_CLASS(CBaseCombatCharacter);
IMPLEMENT_ENTITY_CLASS(CBaseCombatCharacter, CBaseCombatCharacter);

// src: str "CBaseProp" (no designer name); info static server.dll:0x12a9dc8, schema binding server.dll:0x1162280, data description map server.dll:0x117c7b0
IMPLEMENT_ENTITY_CLASS_INFO(CBaseProp, CBaseAnimating, nullptr, "CBaseProp",
                            &SchemaClassBindingStorage<CBaseProp>::s_Binding, &CBaseProp::m_DataMap);
// src: server.dll:0x059840 (580 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12a9cb0
DECLARE_ENTITY_CLASS(CBaseProp);
IMPLEMENT_ENTITY_CLASS(CBaseProp, CBaseAnimating);

// src: str "prop_dynamic" / "CDynamicProp"; info static server.dll:0x12aceb0, schema binding server.dll:0x1166770, data description map server.dll:0x117ca88
IMPLEMENT_ENTITY_CLASS_INFO(CDynamicProp, CBreakableProp, "prop_dynamic", "CDynamicProp",
                            &SchemaClassBindingStorage<CDynamicProp>::s_Binding, &CDynamicProp::m_DataMap);
// src: server.dll:0x05a080 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12acc40
DECLARE_ENTITY_CLASS(CDynamicProp);
IMPLEMENT_ENTITY_CLASS(CDynamicProp, CBaseAnimating);

// src: str "filter_base" / "CBaseFilter"; info static server.dll:0x12ac120, schema binding server.dll:0x1166b60, data description map server.dll:0x11a00a0
IMPLEMENT_ENTITY_CLASS_INFO(CBaseFilter, CLogicalEntity, "filter_base", "CBaseFilter",
                            &SchemaClassBindingStorage<CBaseFilter>::s_Binding, &CBaseFilter::m_DataMap);
// src: server.dll:0x05a6f0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12abeb0
DECLARE_ENTITY_CLASS(CBaseFilter);
IMPLEMENT_ENTITY_CLASS(CBaseFilter, CBaseEntity);

// src: str "CFlexCycler" (no designer name); info static server.dll:0x12ab908, schema binding server.dll:0x1166e00, data description map server.dll:0x119f4e8
IMPLEMENT_ENTITY_CLASS_INFO(CFlexCycler, CBaseFlex, nullptr, "CFlexCycler",
                            &SchemaClassBindingStorage<CFlexCycler>::s_Binding, &CFlexCycler::m_DataMap);
// src: server.dll:0x05a9c0 (580 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ab7f0
DECLARE_ENTITY_CLASS(CFlexCycler);
IMPLEMENT_ENTITY_CLASS(CFlexCycler, CBaseFlex);

// src: str "CItem" (no designer name); info static server.dll:0x12aef08, schema binding server.dll:0x1169230, data description map server.dll:0x11a7058
IMPLEMENT_ENTITY_CLASS_INFO(CItem, CBaseAnimating, nullptr, "CItem",
                            &SchemaClassBindingStorage<CItem>::s_Binding, &CItem::m_DataMap);
// src: server.dll:0x05b470 (580 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12aedb0
DECLARE_ENTITY_CLASS(CItem);
IMPLEMENT_ENTITY_CLASS(CItem, CBaseAnimating);

// src: str "prop_ragdoll" / "CRagdollProp"; info static server.dll:0x12add68, schema binding server.dll:0x11697e0, data description map server.dll:0x11bf8e0
IMPLEMENT_ENTITY_CLASS_INFO(CRagdollProp, CBaseAnimating, "prop_ragdoll", "CRagdollProp",
                            &SchemaClassBindingStorage<CRagdollProp>::s_Binding, &CRagdollProp::m_DataMap);
// src: server.dll:0x05c9b0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12adc50
DECLARE_ENTITY_CLASS(CRagdollProp);
IMPLEMENT_ENTITY_CLASS(CRagdollProp, CBaseAnimating);

// src: str "prop_physics" / "CPhysicsProp"; info static server.dll:0x12b0ab8, schema binding server.dll:0x116dc70, data description map server.dll:0x11d6130
IMPLEMENT_ENTITY_CLASS_INFO(CPhysicsProp, CBreakableProp, "prop_physics", "Physics Prop",
                            &SchemaClassBindingStorage<CPhysicsProp>::s_Binding, &CPhysicsProp::m_DataMap);
// src: server.dll:0x05d680 (594 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12b09a0
DECLARE_ENTITY_CLASS(CPhysicsProp);
IMPLEMENT_ENTITY_CLASS(CPhysicsProp, CPhysicsProp);

// src: str "trigger" / "CBaseTrigger"; info static server.dll:0x12a7dd0, schema binding server.dll:0x116db90, data description map server.dll:0x11e1430
IMPLEMENT_ENTITY_CLASS_INFO(CBaseTrigger, CBaseToggle, "trigger", "CBaseTrigger",
                            &SchemaClassBindingStorage<CBaseTrigger>::s_Binding, &CBaseTrigger::m_DataMap);
// src: server.dll:0x05e630 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12afa70
DECLARE_ENTITY_CLASS(CBaseTrigger);
IMPLEMENT_ENTITY_CLASS(CBaseTrigger, CBaseTrigger);

// src: str "keyframe_track" / "CPathKeyFrame"; info static server.dll:0x12b8a68, schema binding server.dll:0x11bfb50, data description map server.dll:0x11be768
IMPLEMENT_ENTITY_CLASS_INFO(CPathKeyFrame, CLogicalEntity, "keyframe_track", "CPathKeyFrame",
                            &SchemaClassBindingStorage<CPathKeyFrame>::s_Binding, &CPathKeyFrame::m_DataMap);
// src: server.dll:0x076510 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x13003d0
DECLARE_ENTITY_CLASS(CPathKeyFrame);
IMPLEMENT_ENTITY_CLASS(CPathKeyFrame, CBaseEntity);

// src: str "CPhysConstraint" (no designer name); info static server.dll:0x12b88d8, schema binding server.dll:0x11bfed0, data description map server.dll:0x11bb478
IMPLEMENT_ENTITY_CLASS_INFO(CPhysConstraint, CLogicalEntity, nullptr, "CPhysConstraint",
                            &SchemaClassBindingStorage<CPhysConstraint>::s_Binding, &CPhysConstraint::m_DataMap);
// src: server.dll:0x079260 (580 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1300cf0
DECLARE_ENTITY_CLASS(CPhysConstraint);
IMPLEMENT_ENTITY_CLASS(CPhysConstraint, CBaseEntity);

// src: str "prop_vr_tracked_object" / "CPropVRTrackedObject"; info static server.dll:0x12ba260, schema binding server.dll:0x11d2110, data description map server.dll:0x11d6050
IMPLEMENT_ENTITY_CLASS_INFO(CPropVRTrackedObject, CBaseAnimating, "prop_vr_tracked_object", "CPropVRTrackedObject",
                            &SchemaClassBindingStorage<CPropVRTrackedObject>::s_Binding, &CPropVRTrackedObject::m_DataMap);
// src: server.dll:0x07e9d0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12b9cd0
DECLARE_ENTITY_CLASS(CPropVRTrackedObject);
IMPLEMENT_ENTITY_CLASS(CPropVRTrackedObject, CBaseAnimating);

// src: str "snd_opvar_set_point" / "CSoundOpvarSetPointEntity"; info static server.dll:0x12baf28, schema binding server.dll:0x11d6640, data description map server.dll:0x11da680
IMPLEMENT_ENTITY_CLASS_INFO(CSoundOpvarSetPointEntity, CBaseEntity, "snd_opvar_set_point", "CSoundOpvarSetPointEntity",
                            &SchemaClassBindingStorage<CSoundOpvarSetPointEntity>::s_Binding, &CSoundOpvarSetPointEntity::m_DataMap);
// src: server.dll:0x0821a0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x13044f0
DECLARE_ENTITY_CLASS(CSoundOpvarSetPointEntity);
IMPLEMENT_ENTITY_CLASS(CSoundOpvarSetPointEntity, CBaseEntity);

// src: str "trigger_once" / "CTriggerOnce"; info static server.dll:0x12bc948, schema binding server.dll:0x11e17b0, data description map server.dll:0x11e6bf8
IMPLEMENT_ENTITY_CLASS_INFO(CTriggerOnce, CTriggerMultiple, "trigger_once", "CTriggerOnce",
                            &SchemaClassBindingStorage<CTriggerOnce>::s_Binding, &CTriggerOnce::m_DataMap);
// src: server.dll:0x086b70 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1305d60
DECLARE_ENTITY_CLASS(CTriggerOnce);
IMPLEMENT_ENTITY_CLASS(CTriggerOnce, CBaseTrigger);

extern datamap_t g_CPointHintUi_DataDescMap; // src: server.dll:0x1138488; guess: name (the class's m_DataMap)
// src: str "point_hint_ui" / "CPointHintUi"; info static server.dll:0x125e570, schema binding server.dll:0x1138280, data description map server.dll:0x1138488
IMPLEMENT_ENTITY_CLASS_INFO(CPointHintUi, CPointClientUIWorldPanel, "point_hint_ui", "CPointHintUi",
                            &SchemaClassBindingStorage<CPointHintUi>::s_Binding, &g_CPointHintUi_DataDescMap);
// src: server.dll:0x09fe60 (695 B): getter; cache pointer server.dll:0x126f208, initialiser server.dll:0x002050 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CPointHintUi);
ENTITY_CLASS_GETTER(CPointHintUi, CPointClientUIWorldPanel)

extern datamap_t g_CTonemapTrigger_DataDescMap; // src: server.dll:0x1151b88; guess: name (the class's m_DataMap)
// src: str "trigger_tonemap" / "CTonemapTrigger"; info static server.dll:0x12a7660, schema binding server.dll:0x1151910, data description map server.dll:0x1151b88
IMPLEMENT_ENTITY_CLASS_INFO(CTonemapTrigger, CBaseTrigger, "trigger_tonemap", "CTonemapTrigger",
                            &SchemaClassBindingStorage<CTonemapTrigger>::s_Binding, &g_CTonemapTrigger_DataDescMap);
// src: server.dll:0x3bf140 (695 B): getter; cache pointer server.dll:0x1277b68, initialiser server.dll:0x053120 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CTonemapTrigger);
ENTITY_CLASS_GETTER(CTonemapTrigger, CBaseTrigger)

extern datamap_t g_CFogTrigger_DataDescMap; // src: server.dll:0x115a4e0; guess: name (the class's m_DataMap)
// src: str "trigger_fog" / "CFogTrigger"; info static server.dll:0x12a8468, schema binding server.dll:0x1156d00, data description map server.dll:0x115a4e0
IMPLEMENT_ENTITY_CLASS_INFO(CFogTrigger, CBaseTrigger, "trigger_fog", "CFogTrigger",
                            &SchemaClassBindingStorage<CFogTrigger>::s_Binding, &g_CFogTrigger_DataDescMap);
// src: server.dll:0x3cb610 (695 B): getter; cache pointer server.dll:0x1277b88, initialiser server.dll:0x053a10 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CFogTrigger);
ENTITY_CLASS_GETTER(CFogTrigger, CBaseTrigger)

// src: str "CPointEntity" (no designer name); info static server.dll:0x12a7d58, schema binding server.dll:0x1156290, data description map server.dll:0x1156be0
IMPLEMENT_ENTITY_CLASS_INFO(CPointEntity, CBaseEntity, nullptr, "CPointEntity",
                            &SchemaClassBindingStorage<CPointEntity>::s_Binding, &CPointEntity::m_DataMap);
extern datamap_t g_CInfoTarget_DataDescMap; // src: server.dll:0x1159f70; guess: name (the class's m_DataMap)
// src: str "info_target" / "CInfoTarget"; info static server.dll:0x12a8430, schema binding server.dll:0x1156d70, data description map server.dll:0x1159f70
IMPLEMENT_ENTITY_CLASS_INFO(CInfoTarget, CPointEntity, "info_target", "CInfoTarget",
                            &SchemaClassBindingStorage<CInfoTarget>::s_Binding, &g_CInfoTarget_DataDescMap);
// src: server.dll:0x3cc330 (688 B): getter; cache pointer server.dll:0x1277b98, initialiser server.dll:0x053a50 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CInfoTarget);
ENTITY_CLASS_GETTER(CInfoTarget, CBaseEntity)

extern datamap_t g_CInfoParticleTarget_DataDescMap; // src: server.dll:0x1159f38; guess: name (the class's m_DataMap)
// src: str "info_particle_target" / "CInfoParticleTarget"; info static server.dll:0x12a83f8, schema binding server.dll:0x1156de0, data description map server.dll:0x1159f38
IMPLEMENT_ENTITY_CLASS_INFO(CInfoParticleTarget, CPointEntity, "info_particle_target", "CInfoParticleTarget",
                            &SchemaClassBindingStorage<CInfoParticleTarget>::s_Binding, &g_CInfoParticleTarget_DataDescMap);
// src: server.dll:0x3cc710 (688 B): getter; cache pointer server.dll:0x1277ba0, initialiser server.dll:0x053aa0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CInfoParticleTarget);
ENTITY_CLASS_GETTER(CInfoParticleTarget, CBaseEntity)

extern datamap_t g_CPostProcessingVolume_DataDescMap; // src: server.dll:0x1157910; guess: name (the class's m_DataMap)
// src: str "post_processing_volume" / "CPostProcessingVolume"; info static server.dll:0x12a7e10, schema binding server.dll:0x1157240, data description map server.dll:0x1157910
IMPLEMENT_ENTITY_CLASS_INFO(CPostProcessingVolume, CBaseTrigger, "post_processing_volume", "CPostProcessingVolume",
                            &SchemaClassBindingStorage<CPostProcessingVolume>::s_Binding, &g_CPostProcessingVolume_DataDescMap);
// src: server.dll:0x3d3190 (695 B): getter; cache pointer server.dll:0x1277c00, initialiser server.dll:0x0550b0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CPostProcessingVolume);
ENTITY_CLASS_GETTER(CPostProcessingVolume, CBaseTrigger)

// src: str "baseanimating_overlay" / "CBaseAnimatingOverlay"; info static server.dll:0x1299258, schema binding server.dll:0x1166620, data description map server.dll:0x117cba0
IMPLEMENT_ENTITY_CLASS_INFO(CBaseAnimatingOverlay, CBaseAnimating, "baseanimating_overlay", "CBaseAnimatingOverlay",
                            &SchemaClassBindingStorage<CBaseAnimatingOverlay>::s_Binding, &CBaseAnimatingOverlay::m_DataMap);
extern datamap_t g_CBaseViewModel_DataDescMap; // src: server.dll:0x118d4a0; guess: name (the class's m_DataMap)
// src: str "viewmodel" / "CBaseViewModel"; info static server.dll:0x12a8f08, schema binding server.dll:0x115e7f0, data description map server.dll:0x118d4a0
IMPLEMENT_ENTITY_CLASS_INFO(CBaseViewModel, CBaseAnimatingOverlay, "viewmodel", "CBaseViewModel",
                            &SchemaClassBindingStorage<CBaseViewModel>::s_Binding, &g_CBaseViewModel_DataDescMap);
// src: server.dll:0x3dfe30 (695 B): getter; cache pointer server.dll:0x1277c80, initialiser server.dll:0x055770 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CBaseViewModel);
ENTITY_CLASS_GETTER(CBaseViewModel, CBaseAnimating)

extern datamap_t g_CAmbientGeneric_DataDescMap; // src: server.dll:0x118d270; guess: name (the class's m_DataMap)
// src: str "ambient_generic" / "CAmbientGeneric"; info static server.dll:0x12aaf08, schema binding server.dll:0x11621a0, data description map server.dll:0x118d270
IMPLEMENT_ENTITY_CLASS_INFO(CAmbientGeneric, CPointEntity, "ambient_generic", "CAmbientGeneric",
                            &SchemaClassBindingStorage<CAmbientGeneric>::s_Binding, &g_CAmbientGeneric_DataDescMap);
// src: server.dll:0x423ae0 (688 B): getter; cache pointer server.dll:0x1278df8, initialiser server.dll:0x0589a0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CAmbientGeneric);
ENTITY_CLASS_GETTER(CAmbientGeneric, CBaseEntity)

extern datamap_t g_CRagdollMagnet_DataDescMap; // src: server.dll:0x1194c98; guess: name (the class's m_DataMap)
// src: str "phys_ragdollmagnet" / "CRagdollMagnet"; info static server.dll:0x12a9898, schema binding server.dll:0x1162360, data description map server.dll:0x1194c98
IMPLEMENT_ENTITY_CLASS_INFO(CRagdollMagnet, CPointEntity, "phys_ragdollmagnet", "CRagdollMagnet",
                            &SchemaClassBindingStorage<CRagdollMagnet>::s_Binding, &g_CRagdollMagnet_DataDescMap);
// src: server.dll:0x4312c0 (688 B): getter; cache pointer server.dll:0x1279c08, initialiser server.dll:0x05a060 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CRagdollMagnet);
ENTITY_CLASS_GETTER(CRagdollMagnet, CBaseEntity)

// src: str "CServerOnlyEntity" (no designer name); info static server.dll:0x12a85f8, schema binding server.dll:0x1166460, data description map server.dll:0x118d318
IMPLEMENT_ENTITY_CLASS_INFO(CServerOnlyEntity, CBaseEntity, nullptr, "CServerOnlyEntity",
                            &SchemaClassBindingStorage<CServerOnlyEntity>::s_Binding, &CServerOnlyEntity::m_DataMap);
// src: server.dll:0x435910 (553 B): getter; cache pointer server.dll:0x12790c8, initialiser server.dll:0x058c70 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CServerOnlyEntity);
ENTITY_CLASS_GETTER(CServerOnlyEntity, CBaseEntity)

extern datamap_t g_CDynamicPropAlias_dynamic_prop_DataDescMap; // src: server.dll:0x1168da8; guess: name (the class's m_DataMap)
// src: str "dynamic_prop" / "CDynamicPropAlias_dynamic_prop"; info static server.dll:0x12ace78, schema binding server.dll:0x11667e0, data description map server.dll:0x1168da8
IMPLEMENT_ENTITY_CLASS_INFO(CDynamicPropAlias_dynamic_prop, CDynamicProp, "dynamic_prop", "CDynamicPropAlias_dynamic_prop",
                            &SchemaClassBindingStorage<CDynamicPropAlias_dynamic_prop>::s_Binding, &g_CDynamicPropAlias_dynamic_prop_DataDescMap);
// src: server.dll:0x437fd0 (695 B): getter; cache pointer server.dll:0x1279d28, initialiser server.dll:0x05a2d0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDynamicPropAlias_dynamic_prop);
ENTITY_CLASS_GETTER(CDynamicPropAlias_dynamic_prop, CBaseAnimating)

extern datamap_t g_CDynamicPropAlias_prop_dynamic_override_DataDescMap; // src: server.dll:0x1168d70; guess: name (the class's m_DataMap)
// src: str "prop_dynamic_override" / "CDynamicPropAlias_prop_dynamic_override"; info static server.dll:0x12acbf8, schema binding server.dll:0x1166850, data description map server.dll:0x1168d70
IMPLEMENT_ENTITY_CLASS_INFO(CDynamicPropAlias_prop_dynamic_override, CDynamicProp, "prop_dynamic_override", "CDynamicPropAlias_prop_dynamic_override",
                            &SchemaClassBindingStorage<CDynamicPropAlias_prop_dynamic_override>::s_Binding, &g_CDynamicPropAlias_prop_dynamic_override_DataDescMap);
// src: server.dll:0x4382a0 (695 B): getter; cache pointer server.dll:0x1279db8, initialiser server.dll:0x05a340 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDynamicPropAlias_prop_dynamic_override);
ENTITY_CLASS_GETTER(CDynamicPropAlias_prop_dynamic_override, CBaseAnimating)

// src: str "basemodelentity" / "CBaseModelEntity"; info static server.dll:0x1298aa8, schema binding server.dll:0x11664d0, data description map server.dll:0x117cac0
IMPLEMENT_ENTITY_CLASS_INFO(CBaseModelEntity, CBaseEntity, "basemodelentity", "CBaseModelEntity",
                            &SchemaClassBindingStorage<CBaseModelEntity>::s_Binding, &CBaseModelEntity::m_DataMap);
extern datamap_t g_CEntityBlocker_DataDescMap; // src: server.dll:0x1168d18; guess: name (the class's m_DataMap)
// src: str "entity_blocker" / "CEntityBlocker"; info static server.dll:0x12ac898, schema binding server.dll:0x1166930, data description map server.dll:0x1168d18
IMPLEMENT_ENTITY_CLASS_INFO(CEntityBlocker, CBaseModelEntity, "entity_blocker", "CEntityBlocker",
                            &SchemaClassBindingStorage<CEntityBlocker>::s_Binding, &g_CEntityBlocker_DataDescMap);
// src: server.dll:0x438810 (695 B): getter; cache pointer server.dll:0x127a660, initialiser server.dll:0x05a3b0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CEntityBlocker);
ENTITY_CLASS_GETTER(CEntityBlocker, CBaseModelEntity)

extern datamap_t g_CEntityDissolve_DataDescMap; // src: server.dll:0x119b5d8; guess: name (the class's m_DataMap)
// src: str "env_entity_dissolver" / "CEntityDissolve"; info static server.dll:0x12ac7e8, schema binding server.dll:0x11668c0, data description map server.dll:0x119b5d8
IMPLEMENT_ENTITY_CLASS_INFO(CEntityDissolve, CBaseModelEntity, "env_entity_dissolver", "CEntityDissolve",
                            &SchemaClassBindingStorage<CEntityDissolve>::s_Binding, &g_CEntityDissolve_DataDescMap);
// src: server.dll:0x438bb0 (695 B): getter; cache pointer server.dll:0x127a668, initialiser server.dll:0x05a400 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CEntityDissolve);
ENTITY_CLASS_GETTER(CEntityDissolve, CBaseModelEntity)

extern datamap_t g_CEnvDOFController_DataDescMap; // src: server.dll:0x119b5a0; guess: name (the class's m_DataMap)
// src: str "env_dof_controller" / "CEnvDOFController"; info static server.dll:0x12ac688, schema binding server.dll:0x11669a0, data description map server.dll:0x119b5a0
IMPLEMENT_ENTITY_CLASS_INFO(CEnvDOFController, CPointEntity, "env_dof_controller", "CEnvDOFController",
                            &SchemaClassBindingStorage<CEnvDOFController>::s_Binding, &g_CEnvDOFController_DataDescMap);
// src: server.dll:0x438f60 (688 B): getter; cache pointer server.dll:0x127a670, initialiser server.dll:0x05a420 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CEnvDOFController);
ENTITY_CLASS_GETTER(CEnvDOFController, CBaseEntity)

extern datamap_t g_CEnvPlayerSurfaceTrigger_DataDescMap; // src: server.dll:0x119b568; guess: name (the class's m_DataMap)
// src: str "env_player_surface_trigger" / "CEnvPlayerSurfaceTrigger"; info static server.dll:0x12ac418, schema binding server.dll:0x1166a10, data description map server.dll:0x119b568
IMPLEMENT_ENTITY_CLASS_INFO(CEnvPlayerSurfaceTrigger, CPointEntity, "env_player_surface_trigger", "CEnvPlayerSurfaceTrigger",
                            &SchemaClassBindingStorage<CEnvPlayerSurfaceTrigger>::s_Binding, &g_CEnvPlayerSurfaceTrigger_DataDescMap);
// src: server.dll:0x439300 (688 B): getter; cache pointer server.dll:0x127a678, initialiser server.dll:0x05a440 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CEnvPlayerSurfaceTrigger);
ENTITY_CLASS_GETTER(CEnvPlayerSurfaceTrigger, CBaseEntity)

extern datamap_t g_CMessage_DataDescMap; // src: server.dll:0x11a0148; guess: name (the class's m_DataMap)
// src: str "env_message" / "CMessage"; info static server.dll:0x12ac160, schema binding server.dll:0x1166af0, data description map server.dll:0x11a0148
IMPLEMENT_ENTITY_CLASS_INFO(CMessage, CPointEntity, "env_message", "CMessage",
                            &SchemaClassBindingStorage<CMessage>::s_Binding, &g_CMessage_DataDescMap);
// src: server.dll:0x439f80 (688 B): getter; cache pointer server.dll:0x127a688, initialiser server.dll:0x05a6b0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CMessage);
ENTITY_CLASS_GETTER(CMessage, CBaseEntity)

extern datamap_t g_CFilterMultiple_DataDescMap; // src: server.dll:0x119f9b0; guess: name (the class's m_DataMap)
// src: str "filter_multi" / "CFilterMultiple"; info static server.dll:0x12ac0e8, schema binding server.dll:0x1166cb0, data description map server.dll:0x119f9b0
IMPLEMENT_ENTITY_CLASS_INFO(CFilterMultiple, CBaseFilter, "filter_multi", "CFilterMultiple",
                            &SchemaClassBindingStorage<CFilterMultiple>::s_Binding, &g_CFilterMultiple_DataDescMap);
// src: server.dll:0x43a3b0 (695 B): getter; cache pointer server.dll:0x127a6a0, initialiser server.dll:0x05a940 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CFilterMultiple);
ENTITY_CLASS_GETTER(CFilterMultiple, CBaseEntity)

extern datamap_t g_CFilterProximity_DataDescMap; // src: server.dll:0x119f9e8; guess: name (the class's m_DataMap)
// src: str "filter_proximity" / "CFilterProximity"; info static server.dll:0x12abe28, schema binding server.dll:0x1166d20, data description map server.dll:0x119f9e8
IMPLEMENT_ENTITY_CLASS_INFO(CFilterProximity, CBaseFilter, "filter_proximity", "CFilterProximity",
                            &SchemaClassBindingStorage<CFilterProximity>::s_Binding, &g_CFilterProximity_DataDescMap);
// src: server.dll:0x43a670 (695 B): getter; cache pointer server.dll:0x127a6a8, initialiser server.dll:0x05a960 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CFilterProximity);
ENTITY_CLASS_GETTER(CFilterProximity, CBaseEntity)

extern datamap_t g_CFilterLOS_DataDescMap; // src: server.dll:0x119f930; guess: name (the class's m_DataMap)
// src: str "filter_los" / "CFilterLOS"; info static server.dll:0x12abe68, schema binding server.dll:0x1166bd0, data description map server.dll:0x119f930
IMPLEMENT_ENTITY_CLASS_INFO(CFilterLOS, CBaseFilter, "filter_los", "CFilterLOS",
                            &SchemaClassBindingStorage<CFilterLOS>::s_Binding, &g_CFilterLOS_DataDescMap);
// src: server.dll:0x43a930 (695 B): getter; cache pointer server.dll:0x127a6b0, initialiser server.dll:0x05a980 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CFilterLOS);
ENTITY_CLASS_GETTER(CFilterLOS, CBaseEntity)

extern datamap_t g_CFilterClass_DataDescMap; // src: server.dll:0x119f978; guess: name (the class's m_DataMap)
// src: str "filter_activator_class" / "CFilterClass"; info static server.dll:0x12abaa0, schema binding server.dll:0x1166c40, data description map server.dll:0x119f978
IMPLEMENT_ENTITY_CLASS_INFO(CFilterClass, CBaseFilter, "filter_activator_class", "CFilterClass",
                            &SchemaClassBindingStorage<CFilterClass>::s_Binding, &g_CFilterClass_DataDescMap);
// src: server.dll:0x43ac00 (695 B): getter; cache pointer server.dll:0x127a6b8, initialiser server.dll:0x05a9a0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CFilterClass);
ENTITY_CLASS_GETTER(CFilterClass, CBaseEntity)

extern datamap_t g_CEnvMicrophone_DataDescMap; // src: server.dll:0x11a0110; guess: name (the class's m_DataMap)
// src: str "env_microphone" / "CEnvMicrophone"; info static server.dll:0x12aba68, schema binding server.dll:0x1166d90, data description map server.dll:0x11a0110
IMPLEMENT_ENTITY_CLASS_INFO(CEnvMicrophone, CPointEntity, "env_microphone", "CEnvMicrophone",
                            &SchemaClassBindingStorage<CEnvMicrophone>::s_Binding, &g_CEnvMicrophone_DataDescMap);
// src: server.dll:0x43aef0 (688 B): getter; cache pointer server.dll:0x127a690, initialiser server.dll:0x05a6d0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CEnvMicrophone);
ENTITY_CLASS_GETTER(CEnvMicrophone, CBaseEntity)

extern datamap_t g_CFuncOccluder_DataDescMap; // src: server.dll:0x11a4590; guess: name (the class's m_DataMap)
// src: str "func_occluder" / "CFuncOccluder"; info static server.dll:0x12ab258, schema binding server.dll:0x11670a0, data description map server.dll:0x11a4590
IMPLEMENT_ENTITY_CLASS_INFO(CFuncOccluder, CBaseModelEntity, "func_occluder", "CFuncOccluder",
                            &SchemaClassBindingStorage<CFuncOccluder>::s_Binding, &g_CFuncOccluder_DataDescMap);
// src: server.dll:0x43c620 (695 B): getter; cache pointer server.dll:0x127a6e8, initialiser server.dll:0x05b3a0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CFuncOccluder);
ENTITY_CLASS_GETTER(CFuncOccluder, CBaseModelEntity)

extern datamap_t g_CFuncRotating_DataDescMap; // src: server.dll:0x1194d08; guess: name (the class's m_DataMap)
// src: str "func_rotating" / "CFuncRotating"; info static server.dll:0x12ab0f8, schema binding server.dll:0x1167030, data description map server.dll:0x1194d08
IMPLEMENT_ENTITY_CLASS_INFO(CFuncRotating, CBaseModelEntity, "func_rotating", "CFuncRotating",
                            &SchemaClassBindingStorage<CFuncRotating>::s_Binding, &g_CFuncRotating_DataDescMap);
// src: server.dll:0x43c9a0 (695 B): getter; cache pointer server.dll:0x127a6f0, initialiser server.dll:0x05b3c0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CFuncRotating);
ENTITY_CLASS_GETTER(CFuncRotating, CBaseModelEntity)

extern datamap_t g_CInfoData_DataDescMap; // src: server.dll:0x1167190; guess: name (the class's m_DataMap)
// src: str "info_data" / "CInfoData"; info static server.dll:0x12aafa8, schema binding server.dll:0x1167110, data description map server.dll:0x1167190
IMPLEMENT_ENTITY_CLASS_INFO(CInfoData, CServerOnlyEntity, "info_data", "CInfoData",
                            &SchemaClassBindingStorage<CInfoData>::s_Binding, &g_CInfoData_DataDescMap);
// src: server.dll:0x43cff0 (688 B): getter; cache pointer server.dll:0x127a6f8, initialiser server.dll:0x05b3e0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CInfoData);
ENTITY_CLASS_GETTER(CInfoData, CInfoData)

extern datamap_t g_CItemGenericTriggerHelper_DataDescMap; // src: server.dll:0x11a70c8; guess: name (the class's m_DataMap)
// src: str "item_generic_trigger_helper" / "CItemGenericTriggerHelper"; info static server.dll:0x12aeec8, schema binding server.dll:0x11692a0, data description map server.dll:0x11a70c8
IMPLEMENT_ENTITY_CLASS_INFO(CItemGenericTriggerHelper, CBaseModelEntity, "item_generic_trigger_helper", "CItemGenericTriggerHelper",
                            &SchemaClassBindingStorage<CItemGenericTriggerHelper>::s_Binding, &g_CItemGenericTriggerHelper_DataDescMap);
// src: server.dll:0x43edf0 (695 B): getter; cache pointer server.dll:0x127a700, initialiser server.dll:0x05b430 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CItemGenericTriggerHelper);
ENTITY_CLASS_GETTER(CItemGenericTriggerHelper, CBaseModelEntity)

extern datamap_t g_CItemGeneric_DataDescMap; // src: server.dll:0x11a7090; guess: name (the class's m_DataMap)
// src: str "item_generic" / "CItemGeneric"; info static server.dll:0x12aeb38, schema binding server.dll:0x1169310, data description map server.dll:0x11a7090
IMPLEMENT_ENTITY_CLASS_INFO(CItemGeneric, CItem, "item_generic", "CItemGeneric",
                            &SchemaClassBindingStorage<CItemGeneric>::s_Binding, &g_CItemGeneric_DataDescMap);
// src: server.dll:0x43f0b0 (688 B): getter; cache pointer server.dll:0x127a708, initialiser server.dll:0x05b450 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CItemGeneric);
ENTITY_CLASS_GETTER(CItemGeneric, CBaseAnimating)

extern datamap_t g_CPhysExplosion_DataDescMap; // src: server.dll:0x11cc2a8; guess: name (the class's m_DataMap)
// src: str "env_physexplosion" / "CPhysExplosion"; info static server.dll:0x12ad958, schema binding server.dll:0x1169930, data description map server.dll:0x11cc2a8
IMPLEMENT_ENTITY_CLASS_INFO(CPhysExplosion, CPointEntity, "env_physexplosion", "CPhysExplosion",
                            &SchemaClassBindingStorage<CPhysExplosion>::s_Binding, &g_CPhysExplosion_DataDescMap);
// src: server.dll:0x441a40 (688 B): getter; cache pointer server.dll:0x127a780, initialiser server.dll:0x05ce50 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CPhysExplosion);
ENTITY_CLASS_GETTER(CPhysExplosion, CBaseEntity)

extern datamap_t g_CPhysImpact_DataDescMap; // src: server.dll:0x11cc270; guess: name (the class's m_DataMap)
// src: str "env_physimpact" / "CPhysImpact"; info static server.dll:0x12adaa8, schema binding server.dll:0x11698c0, data description map server.dll:0x11cc270
IMPLEMENT_ENTITY_CLASS_INFO(CPhysImpact, CPointEntity, "env_physimpact", "CPhysImpact",
                            &SchemaClassBindingStorage<CPhysImpact>::s_Binding, &g_CPhysImpact_DataDescMap);
// src: server.dll:0x441d00 (688 B): getter; cache pointer server.dll:0x127a788, initialiser server.dll:0x05ce70 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CPhysImpact);
ENTITY_CLASS_GETTER(CPhysImpact, CBaseEntity)

extern datamap_t g_CInfoPlayerStart_DataDescMap; // src: server.dll:0x11cc1c8; guess: name (the class's m_DataMap)
// src: str "info_player_start" / "CInfoPlayerStart"; info static server.dll:0x12ad590, schema binding server.dll:0x116bd20, data description map server.dll:0x11cc1c8
IMPLEMENT_ENTITY_CLASS_INFO(CInfoPlayerStart, CPointEntity, "info_player_start", "CInfoPlayerStart",
                            &SchemaClassBindingStorage<CInfoPlayerStart>::s_Binding, &g_CInfoPlayerStart_DataDescMap);
// src: server.dll:0x445aa0 (688 B): getter; cache pointer server.dll:0x127a798, initialiser server.dll:0x05d0e0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CInfoPlayerStart);
ENTITY_CLASS_GETTER(CInfoPlayerStart, CBaseEntity)

extern datamap_t g_CSoundEnt_DataDescMap; // src: server.dll:0x11e12e0; guess: name (the class's m_DataMap)
// src: str "soundent" / "CSoundEnt"; info static server.dll:0x12b0418, schema binding server.dll:0x116de30, data description map server.dll:0x11e12e0
IMPLEMENT_ENTITY_CLASS_INFO(CSoundEnt, CPointEntity, "soundent", "CSoundEnt",
                            &SchemaClassBindingStorage<CSoundEnt>::s_Binding, &g_CSoundEnt_DataDescMap);
// src: server.dll:0x446c10 (688 B): getter; cache pointer server.dll:0x127a7f0, initialiser server.dll:0x05df40 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CSoundEnt);
ENTITY_CLASS_GETTER(CSoundEnt, CBaseEntity)

extern datamap_t g_CSpotlightEnd_DataDescMap; // src: server.dll:0x11ea340; guess: name (the class's m_DataMap)
// src: str "spotlight_end" / "CSpotlightEnd"; info static server.dll:0x12affd8, schema binding server.dll:0x116dff0, data description map server.dll:0x11ea340
IMPLEMENT_ENTITY_CLASS_INFO(CSpotlightEnd, CBaseModelEntity, "spotlight_end", "CSpotlightEnd",
                            &SchemaClassBindingStorage<CSpotlightEnd>::s_Binding, &g_CSpotlightEnd_DataDescMap);
// src: server.dll:0x4477c0 (695 B): getter; cache pointer server.dll:0x127a810, initialiser server.dll:0x05e5c0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CSpotlightEnd);
ENTITY_CLASS_GETTER(CSpotlightEnd, CBaseModelEntity)

extern datamap_t g_CTriggerSndSosOpvar_DataDescMap; // src: server.dll:0x11ea2d0; guess: name (the class's m_DataMap)
// src: str "trigger_snd_sos_opvar" / "CTriggerSndSosOpvar"; info static server.dll:0x12af918, schema binding server.dll:0x116e0d0, data description map server.dll:0x11ea2d0
IMPLEMENT_ENTITY_CLASS_INFO(CTriggerSndSosOpvar, CBaseTrigger, "trigger_snd_sos_opvar", "CTriggerSndSosOpvar",
                            &SchemaClassBindingStorage<CTriggerSndSosOpvar>::s_Binding, &g_CTriggerSndSosOpvar_DataDescMap);
// src: server.dll:0x448240 (695 B): getter; cache pointer server.dll:0x127a830, initialiser server.dll:0x05ea40 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CTriggerSndSosOpvar);
ENTITY_CLASS_GETTER(CTriggerSndSosOpvar, CBaseTrigger)

extern datamap_t g_CTriggerCallback_DataDescMap; // src: server.dll:0x11ea260; guess: name (the class's m_DataMap)
// src: str "trigger_callback" / "CTriggerCallback"; info static server.dll:0x12af748, schema binding server.dll:0x116e1b0, data description map server.dll:0x11ea260
IMPLEMENT_ENTITY_CLASS_INFO(CTriggerCallback, CBaseTrigger, "trigger_callback", "CTriggerCallback",
                            &SchemaClassBindingStorage<CTriggerCallback>::s_Binding, &g_CTriggerCallback_DataDescMap);
// src: server.dll:0x448880 (695 B): getter; cache pointer server.dll:0x127a848, initialiser server.dll:0x05eea0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CTriggerCallback);
ENTITY_CLASS_GETTER(CTriggerCallback, CBaseTrigger)

extern datamap_t g_CTriggerLerpObject_DataDescMap; // src: server.dll:0x11ea180; guess: name (the class's m_DataMap)
// src: str "trigger_lerp_object" / "CTriggerLerpObject"; info static server.dll:0x12af228, schema binding server.dll:0x116e300, data description map server.dll:0x11ea180
IMPLEMENT_ENTITY_CLASS_INFO(CTriggerLerpObject, CBaseTrigger, "trigger_lerp_object", "CTriggerLerpObject",
                            &SchemaClassBindingStorage<CTriggerLerpObject>::s_Binding, &g_CTriggerLerpObject_DataDescMap);
// src: server.dll:0x448b50 (695 B): getter; cache pointer server.dll:0x127a858, initialiser server.dll:0x05f110 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CTriggerLerpObject);
ENTITY_CLASS_GETTER(CTriggerLerpObject, CBaseTrigger)

extern datamap_t g_CChangeLevel_DataDescMap; // src: server.dll:0x11ea1b8; guess: name (the class's m_DataMap)
// src: str "trigger_changelevel" / "CChangeLevel"; info static server.dll:0x12af378, schema binding server.dll:0x116e3e0, data description map server.dll:0x11ea1b8
IMPLEMENT_ENTITY_CLASS_INFO(CChangeLevel, CBaseTrigger, "trigger_changelevel", "CChangeLevel",
                            &SchemaClassBindingStorage<CChangeLevel>::s_Binding, &g_CChangeLevel_DataDescMap);
// src: server.dll:0x448e20 (695 B): getter; cache pointer server.dll:0x127a860, initialiser server.dll:0x05f130 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CChangeLevel);
ENTITY_CLASS_GETTER(CChangeLevel, CBaseTrigger)

extern datamap_t g_CTriggerTeleport_DataDescMap; // src: server.dll:0x11ea148; guess: name (the class's m_DataMap)
// src: str "trigger_teleport" / "CTriggerTeleport"; info static server.dll:0x12aefc0, schema binding server.dll:0x116e450, data description map server.dll:0x11ea148
IMPLEMENT_ENTITY_CLASS_INFO(CTriggerTeleport, CBaseTrigger, "trigger_teleport", "CTriggerTeleport",
                            &SchemaClassBindingStorage<CTriggerTeleport>::s_Binding, &g_CTriggerTeleport_DataDescMap);
// src: server.dll:0x4490f0 (695 B): getter; cache pointer server.dll:0x127a868, initialiser server.dll:0x05f150 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CTriggerTeleport);
ENTITY_CLASS_GETTER(CTriggerTeleport, CBaseTrigger)

extern datamap_t g_CInfoGameEventProxy_DataDescMap; // src: server.dll:0x1182340; guess: name (the class's m_DataMap)
// src: str "info_game_event_proxy" / "CInfoGameEventProxy"; info static server.dll:0x12b3c40, schema binding server.dll:0x1181660, data description map server.dll:0x1182340
IMPLEMENT_ENTITY_CLASS_INFO(CInfoGameEventProxy, CPointEntity, "info_game_event_proxy", "CInfoGameEventProxy",
                            &SchemaClassBindingStorage<CInfoGameEventProxy>::s_Binding, &g_CInfoGameEventProxy_DataDescMap);
// src: server.dll:0x793df0 (688 B): getter; cache pointer server.dll:0x127bb98, initialiser server.dll:0x065010 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CInfoGameEventProxy);
ENTITY_CLASS_GETTER(CInfoGameEventProxy, CBaseEntity)

extern datamap_t g_CDecal_DataDescMap; // src: server.dll:0x1182160; guess: name (the class's m_DataMap)
// src: str "infodecal" / "CDecal"; info static server.dll:0x12b3c78, schema binding server.dll:0x11815f0, data description map server.dll:0x1182160
IMPLEMENT_ENTITY_CLASS_INFO(CDecal, CPointEntity, "infodecal", "CDecal",
                            &SchemaClassBindingStorage<CDecal>::s_Binding, &g_CDecal_DataDescMap);
// src: server.dll:0x7943a0 (688 B): getter; cache pointer server.dll:0x127bc28, initialiser server.dll:0x065030 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDecal);
ENTITY_CLASS_GETTER(CDecal, CBaseEntity)

extern datamap_t g_CProjectedDecal_DataDescMap; // src: server.dll:0x1181de8; guess: name (the class's m_DataMap)
// src: str "info_projecteddecal" / "CProjectedDecal"; info static server.dll:0x12b3c08, schema binding server.dll:0x11816d0, data description map server.dll:0x1181de8
IMPLEMENT_ENTITY_CLASS_INFO(CProjectedDecal, CPointEntity, "info_projecteddecal", "CProjectedDecal",
                            &SchemaClassBindingStorage<CProjectedDecal>::s_Binding, &g_CProjectedDecal_DataDescMap);
// src: server.dll:0x7955e0 (688 B): getter; cache pointer server.dll:0x127bcb8, initialiser server.dll:0x065050 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CProjectedDecal);
ENTITY_CLASS_GETTER(CProjectedDecal, CBaseEntity)

extern datamap_t g_CWorld_DataDescMap; // src: server.dll:0x11819b8; guess: name (the class's m_DataMap)
// src: str "worldent" / "CWorld"; info static server.dll:0x12b3bd0, schema binding server.dll:0x1181740, data description map server.dll:0x11819b8
IMPLEMENT_ENTITY_CLASS_INFO(CWorld, CBaseModelEntity, "worldent", "CWorld",
                            &SchemaClassBindingStorage<CWorld>::s_Binding, &g_CWorld_DataDescMap);
// src: server.dll:0x7960e0 (695 B): getter; cache pointer server.dll:0x127bd48, initialiser server.dll:0x065070 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CWorld);
ENTITY_CLASS_GETTER(CWorld, CBaseModelEntity)

extern datamap_t g_CFuncVehicleClip_DataDescMap; // src: server.dll:0x11926b8; guess: name (the class's m_DataMap)
// src: str "func_vehicleclip" / "CFuncVehicleClip"; info static server.dll:0x12b5540, schema binding server.dll:0x118d6a0, data description map server.dll:0x11926b8
IMPLEMENT_ENTITY_CLASS_INFO(CFuncVehicleClip, CBaseModelEntity, "func_vehicleclip", "CFuncVehicleClip",
                            &SchemaClassBindingStorage<CFuncVehicleClip>::s_Binding, &g_CFuncVehicleClip_DataDescMap);
// src: server.dll:0x7f6270 (695 B): getter; cache pointer server.dll:0x127c768, initialiser server.dll:0x068220 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CFuncVehicleClip);
ENTITY_CLASS_GETTER(CFuncVehicleClip, CBaseModelEntity)

extern datamap_t g_CFuncIllusionary_DataDescMap; // src: server.dll:0x1191160; guess: name (the class's m_DataMap)
// src: str "func_illusionary" / "CFuncIllusionary"; info static server.dll:0x12b5498, schema binding server.dll:0x118d630, data description map server.dll:0x1191160
IMPLEMENT_ENTITY_CLASS_INFO(CFuncIllusionary, CBaseModelEntity, "func_illusionary", "CFuncIllusionary",
                            &SchemaClassBindingStorage<CFuncIllusionary>::s_Binding, &g_CFuncIllusionary_DataDescMap);
// src: server.dll:0x7f6ac0 (695 B): getter; cache pointer server.dll:0x127c888, initialiser server.dll:0x068490 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CFuncIllusionary);
ENTITY_CLASS_GETTER(CFuncIllusionary, CBaseModelEntity)

extern datamap_t g_CFuncVPhysicsClip_DataDescMap; // src: server.dll:0x11917a0; guess: name (the class's m_DataMap)
// src: str "func_clip_vphysics" / "CFuncVPhysicsClip"; info static server.dll:0x12b5428, schema binding server.dll:0x118d780, data description map server.dll:0x11917a0
IMPLEMENT_ENTITY_CLASS_INFO(CFuncVPhysicsClip, CBaseModelEntity, "func_clip_vphysics", "CFuncVPhysicsClip",
                            &SchemaClassBindingStorage<CFuncVPhysicsClip>::s_Binding, &g_CFuncVPhysicsClip_DataDescMap);
// src: server.dll:0x7f9a40 (695 B): getter; cache pointer server.dll:0x127c918, initialiser server.dll:0x0684e0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CFuncVPhysicsClip);
ENTITY_CLASS_GETTER(CFuncVPhysicsClip, CBaseModelEntity)

extern datamap_t g_CFuncInteractionLayerClip_DataDescMap; // src: server.dll:0x11917d8; guess: name (the class's m_DataMap)
// src: str "func_clip_interaction_layer" / "CFuncInteractionLayerClip"; info static server.dll:0x12b5460, schema binding server.dll:0x118d7f0, data description map server.dll:0x11917d8
IMPLEMENT_ENTITY_CLASS_INFO(CFuncInteractionLayerClip, CBaseModelEntity, "func_clip_interaction_layer", "CFuncInteractionLayerClip",
                            &SchemaClassBindingStorage<CFuncInteractionLayerClip>::s_Binding, &g_CFuncInteractionLayerClip_DataDescMap);
// src: server.dll:0x7fa5d0 (695 B): getter; cache pointer server.dll:0x127c9a8, initialiser server.dll:0x068500 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CFuncInteractionLayerClip);
ENTITY_CLASS_GETTER(CFuncInteractionLayerClip, CBaseModelEntity)

extern datamap_t g_CPointClientCommand_DataDescMap; // src: server.dll:0x1190f80; guess: name (the class's m_DataMap)
// src: str "point_clientcommand" / "CPointClientCommand"; info static server.dll:0x12b5378, schema binding server.dll:0x118d860, data description map server.dll:0x1190f80
IMPLEMENT_ENTITY_CLASS_INFO(CPointClientCommand, CPointEntity, "point_clientcommand", "CPointClientCommand",
                            &SchemaClassBindingStorage<CPointClientCommand>::s_Binding, &g_CPointClientCommand_DataDescMap);
// src: server.dll:0x7fd830 (688 B): getter; cache pointer server.dll:0x127cbb8, initialiser server.dll:0x069060 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CPointClientCommand);
ENTITY_CLASS_GETTER(CPointClientCommand, CBaseEntity)

extern datamap_t g_CPointServerCommand_DataDescMap; // src: server.dll:0x1191090; guess: name (the class's m_DataMap)
// src: str "point_servercommand" / "CPointServerCommand"; info static server.dll:0x12b5308, schema binding server.dll:0x118d8d0, data description map server.dll:0x1191090
IMPLEMENT_ENTITY_CLASS_INFO(CPointServerCommand, CPointEntity, "point_servercommand", "CPointServerCommand",
                            &SchemaClassBindingStorage<CPointServerCommand>::s_Binding, &g_CPointServerCommand_DataDescMap);
// src: server.dll:0x7fdc40 (688 B): getter; cache pointer server.dll:0x127cc48, initialiser server.dll:0x069080 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CPointServerCommand);
ENTITY_CLASS_GETTER(CPointServerCommand, CBaseEntity)

extern datamap_t g_CPointBroadcastClientCommand_DataDescMap; // src: server.dll:0x1190e70; guess: name (the class's m_DataMap)
// src: str "point_broadcastclientcommand" / "CPointBroadcastClientCommand"; info static server.dll:0x12b5340, schema binding server.dll:0x118d940, data description map server.dll:0x1190e70
IMPLEMENT_ENTITY_CLASS_INFO(CPointBroadcastClientCommand, CPointEntity, "point_broadcastclientcommand", "CPointBroadcastClientCommand",
                            &SchemaClassBindingStorage<CPointBroadcastClientCommand>::s_Binding, &g_CPointBroadcastClientCommand_DataDescMap);
// src: server.dll:0x7fdfe0 (688 B): getter; cache pointer server.dll:0x127cd98, initialiser server.dll:0x0690a0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CPointBroadcastClientCommand);
ENTITY_CLASS_GETTER(CPointBroadcastClientCommand, CBaseEntity)

extern datamap_t g_CColorCorrectionVolume_DataDescMap; // src: server.dll:0x11902a0; guess: name (the class's m_DataMap)
// src: str "color_correction_volume" / "CColorCorrectionVolume"; info static server.dll:0x12b4900, schema binding server.dll:0x118d9b0, data description map server.dll:0x11902a0
IMPLEMENT_ENTITY_CLASS_INFO(CColorCorrectionVolume, CBaseTrigger, "color_correction_volume", "CColorCorrectionVolume",
                            &SchemaClassBindingStorage<CColorCorrectionVolume>::s_Binding, &g_CColorCorrectionVolume_DataDescMap);
// src: server.dll:0x808420 (695 B): getter; cache pointer server.dll:0x127d128, initialiser server.dll:0x0692e0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CColorCorrectionVolume);
ENTITY_CLASS_GETTER(CColorCorrectionVolume, CBaseTrigger)

extern datamap_t g_CTargetChangeGravity_DataDescMap; // src: server.dll:0x118e438; guess: name (the class's m_DataMap)
// src: str "target_changegravity" / "CTargetChangeGravity"; info static server.dll:0x12b41f0, schema binding server.dll:0x118db70, data description map server.dll:0x118e438
IMPLEMENT_ENTITY_CLASS_INFO(CTargetChangeGravity, CPointEntity, "target_changegravity", "CTargetChangeGravity",
                            &SchemaClassBindingStorage<CTargetChangeGravity>::s_Binding, &g_CTargetChangeGravity_DataDescMap);
// src: server.dll:0x811040 (688 B): getter; cache pointer server.dll:0x127d488, initialiser server.dll:0x06a1c0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CTargetChangeGravity);
ENTITY_CLASS_GETTER(CTargetChangeGravity, CBaseEntity)

extern datamap_t g_CDynamicLight_DataDescMap; // src: server.dll:0x119b4f8; guess: name (the class's m_DataMap)
// src: str "light_dynamic" / "CDynamicLight"; info static server.dll:0x12b5850, schema binding server.dll:0x1194e60, data description map server.dll:0x119b4f8
IMPLEMENT_ENTITY_CLASS_INFO(CDynamicLight, CBaseModelEntity, "light_dynamic", "CDynamicLight",
                            &SchemaClassBindingStorage<CDynamicLight>::s_Binding, &g_CDynamicLight_DataDescMap);
// src: server.dll:0x8172e0 (695 B): getter; cache pointer server.dll:0x127d6c8, initialiser server.dll:0x06aa50 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDynamicLight);
ENTITY_CLASS_GETTER(CDynamicLight, CBaseModelEntity)

extern datamap_t g_CEnvEntityMaker_DataDescMap; // src: server.dll:0x11990d0; guess: name (the class's m_DataMap)
// src: str "env_entity_maker" / "CEnvEntityMaker"; info static server.dll:0x12b57d0, schema binding server.dll:0x1194f40, data description map server.dll:0x11990d0
IMPLEMENT_ENTITY_CLASS_INFO(CEnvEntityMaker, CPointEntity, "env_entity_maker", "CEnvEntityMaker",
                            &SchemaClassBindingStorage<CEnvEntityMaker>::s_Binding, &g_CEnvEntityMaker_DataDescMap);
// src: server.dll:0x81d6a0 (688 B): getter; cache pointer server.dll:0x127d8c8, initialiser server.dll:0x06b3c0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CEnvEntityMaker);
ENTITY_CLASS_GETTER(CEnvEntityMaker, CEnvEntityMaker)

extern datamap_t g_CEnvInstructorHint_DataDescMap; // src: server.dll:0x1198028; guess: name (the class's m_DataMap)
// src: str "env_instructor_hint" / "CEnvInstructorHint"; info static server.dll:0x12b5728, schema binding server.dll:0x1194fb0, data description map server.dll:0x1198028
IMPLEMENT_ENTITY_CLASS_INFO(CEnvInstructorHint, CPointEntity, "env_instructor_hint", "CEnvInstructorHint",
                            &SchemaClassBindingStorage<CEnvInstructorHint>::s_Binding, &g_CEnvInstructorHint_DataDescMap);
// src: server.dll:0x81fe60 (688 B): getter; cache pointer server.dll:0x127daa8, initialiser server.dll:0x06b460 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CEnvInstructorHint);
ENTITY_CLASS_GETTER(CEnvInstructorHint, CBaseEntity)

extern datamap_t g_CEnvInstructorVRHint_DataDescMap; // src: server.dll:0x1198060; guess: name (the class's m_DataMap)
// src: str "env_instructor_vr_hint" / "CEnvInstructorVRHint"; info static server.dll:0x12b5798, schema binding server.dll:0x1195020, data description map server.dll:0x1198060
IMPLEMENT_ENTITY_CLASS_INFO(CEnvInstructorVRHint, CPointEntity, "env_instructor_vr_hint", "CEnvInstructorVRHint",
                            &SchemaClassBindingStorage<CEnvInstructorVRHint>::s_Binding, &g_CEnvInstructorVRHint_DataDescMap);
// src: server.dll:0x820120 (688 B): getter; cache pointer server.dll:0x127db38, initialiser server.dll:0x06b480 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CEnvInstructorVRHint);
ENTITY_CLASS_GETTER(CEnvInstructorVRHint, CBaseEntity)

extern datamap_t g_CInstructorEventEntity_DataDescMap; // src: server.dll:0x1196d38; guess: name (the class's m_DataMap)
// src: str "point_instructor_event" / "CInstructorEventEntity"; info static server.dll:0x12b5760, schema binding server.dll:0x1195090, data description map server.dll:0x1196d38
IMPLEMENT_ENTITY_CLASS_INFO(CInstructorEventEntity, CPointEntity, "point_instructor_event", "CInstructorEventEntity",
                            &SchemaClassBindingStorage<CInstructorEventEntity>::s_Binding, &g_CInstructorEventEntity_DataDescMap);
// src: server.dll:0x8203e0 (688 B): getter; cache pointer server.dll:0x127dbc8, initialiser server.dll:0x06b4a0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CInstructorEventEntity);
ENTITY_CLASS_GETTER(CInstructorEventEntity, CBaseEntity)

extern datamap_t g_CInfoInstructorHintTarget_DataDescMap; // src: server.dll:0x1196cb0; guess: name (the class's m_DataMap)
// src: str "info_target_instructor_hint" / "CInfoInstructorHintTarget"; info static server.dll:0x12b56e0, schema binding server.dll:0x1195100, data description map server.dll:0x1196cb0
IMPLEMENT_ENTITY_CLASS_INFO(CInfoInstructorHintTarget, CPointEntity, "info_target_instructor_hint", "CInfoInstructorHintTarget",
                            &SchemaClassBindingStorage<CInfoInstructorHintTarget>::s_Binding, &g_CInfoInstructorHintTarget_DataDescMap);
// src: server.dll:0x822e40 (688 B): getter; cache pointer server.dll:0x127d958, initialiser server.dll:0x06b440 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CInfoInstructorHintTarget);
ENTITY_CLASS_GETTER(CInfoInstructorHintTarget, CBaseEntity)

extern datamap_t g_CEnvScreenOverlay_DataDescMap; // src: server.dll:0x11a4168; guess: name (the class's m_DataMap)
// src: str "env_screenoverlay" / "CEnvScreenOverlay"; info static server.dll:0x12b5f58, schema binding server.dll:0x119b650, data description map server.dll:0x11a4168
IMPLEMENT_ENTITY_CLASS_INFO(CEnvScreenOverlay, CPointEntity, "env_screenoverlay", "CEnvScreenOverlay",
                            &SchemaClassBindingStorage<CEnvScreenOverlay>::s_Binding, &g_CEnvScreenOverlay_DataDescMap);
// src: server.dll:0x827c40 (688 B): getter; cache pointer server.dll:0x127dd58, initialiser server.dll:0x06b920 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CEnvScreenOverlay);
ENTITY_CLASS_GETTER(CEnvScreenOverlay, CBaseEntity)

extern datamap_t g_CEnvScreenEffect_DataDescMap; // src: server.dll:0x11a3f20; guess: name (the class's m_DataMap)
// src: str "env_screeneffect" / "CEnvScreenEffect"; info static server.dll:0x12b5f20, schema binding server.dll:0x119b6c0, data description map server.dll:0x11a3f20
IMPLEMENT_ENTITY_CLASS_INFO(CEnvScreenEffect, CPointEntity, "env_screeneffect", "CEnvScreenEffect",
                            &SchemaClassBindingStorage<CEnvScreenEffect>::s_Binding, &g_CEnvScreenEffect_DataDescMap);
// src: server.dll:0x828730 (688 B): getter; cache pointer server.dll:0x127dde8, initialiser server.dll:0x06b940 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CEnvScreenEffect);
ENTITY_CLASS_GETTER(CEnvScreenEffect, CBaseEntity)

extern datamap_t g_CTextureToggle_DataDescMap; // src: server.dll:0x11a3e28; guess: name (the class's m_DataMap)
// src: str "env_texturetoggle" / "CTextureToggle"; info static server.dll:0x12b5ee8, schema binding server.dll:0x119b730, data description map server.dll:0x11a3e28
IMPLEMENT_ENTITY_CLASS_INFO(CTextureToggle, CPointEntity, "env_texturetoggle", "CTextureToggle",
                            &SchemaClassBindingStorage<CTextureToggle>::s_Binding, &g_CTextureToggle_DataDescMap);
// src: server.dll:0x828dc0 (688 B): getter; cache pointer server.dll:0x127de78, initialiser server.dll:0x06b990 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CTextureToggle);
ENTITY_CLASS_GETTER(CTextureToggle, CBaseEntity)

extern datamap_t g_CEnvZoom_DataDescMap; // src: server.dll:0x11a3510; guess: name (the class's m_DataMap)
// src: str "env_zoom" / "CEnvZoom"; info static server.dll:0x12b5eb0, schema binding server.dll:0x119b810, data description map server.dll:0x11a3510
IMPLEMENT_ENTITY_CLASS_INFO(CEnvZoom, CPointEntity, "env_zoom", "CEnvZoom",
                            &SchemaClassBindingStorage<CEnvZoom>::s_Binding, &g_CEnvZoom_DataDescMap);
// src: server.dll:0x829940 (688 B): getter; cache pointer server.dll:0x127df58, initialiser server.dll:0x06bc10 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CEnvZoom);
ENTITY_CLASS_GETTER(CEnvZoom, CBaseEntity)

extern datamap_t g_CCredits_DataDescMap; // src: server.dll:0x11a2060; guess: name (the class's m_DataMap)
// src: str "env_credits" / "CCredits"; info static server.dll:0x12b5e08, schema binding server.dll:0x119b8f0, data description map server.dll:0x11a2060
IMPLEMENT_ENTITY_CLASS_INFO(CCredits, CPointEntity, "env_credits", "CCredits",
                            &SchemaClassBindingStorage<CCredits>::s_Binding, &g_CCredits_DataDescMap);
// src: server.dll:0x82efa0 (688 B): getter; cache pointer server.dll:0x127e1e8, initialiser server.dll:0x06c3a0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CCredits);
ENTITY_CLASS_GETTER(CCredits, CBaseEntity)

extern datamap_t g_CEnvShake_DataDescMap; // src: server.dll:0x11a13b0; guess: name (the class's m_DataMap)
// src: str "env_shake" / "CEnvShake"; info static server.dll:0x12b5dc8, schema binding server.dll:0x119b960, data description map server.dll:0x11a13b0
IMPLEMENT_ENTITY_CLASS_INFO(CEnvShake, CPointEntity, "env_shake", "CEnvShake",
                            &SchemaClassBindingStorage<CEnvShake>::s_Binding, &g_CEnvShake_DataDescMap);
// src: server.dll:0x831530 (688 B): getter; cache pointer server.dll:0x127e378, initialiser server.dll:0x06c4f0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CEnvShake);
ENTITY_CLASS_GETTER(CEnvShake, CBaseEntity)

extern datamap_t g_CEnvTilt_DataDescMap; // src: server.dll:0x11a0c28; guess: name (the class's m_DataMap)
// src: str "env_tilt" / "CEnvTilt"; info static server.dll:0x12b5d90, schema binding server.dll:0x119b9d0, data description map server.dll:0x11a0c28
IMPLEMENT_ENTITY_CLASS_INFO(CEnvTilt, CPointEntity, "env_tilt", "CEnvTilt",
                            &SchemaClassBindingStorage<CEnvTilt>::s_Binding, &g_CEnvTilt_DataDescMap);
// src: server.dll:0x833800 (688 B): getter; cache pointer server.dll:0x127e408, initialiser server.dll:0x06c510 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CEnvTilt);
ENTITY_CLASS_GETTER(CEnvTilt, CBaseEntity)

extern datamap_t g_CEnvSpark_DataDescMap; // src: server.dll:0x11a06a8; guess: name (the class's m_DataMap)
// src: str "env_spark" / "CEnvSpark"; info static server.dll:0x12b5d58, schema binding server.dll:0x119ba40, data description map server.dll:0x11a06a8
IMPLEMENT_ENTITY_CLASS_INFO(CEnvSpark, CPointEntity, "env_spark", "CEnvSpark",
                            &SchemaClassBindingStorage<CEnvSpark>::s_Binding, &g_CEnvSpark_DataDescMap);
// src: server.dll:0x834740 (688 B): getter; cache pointer server.dll:0x127e498, initialiser server.dll:0x06c540 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CEnvSpark);
ENTITY_CLASS_GETTER(CEnvSpark, CBaseEntity)

extern datamap_t g_CShower_DataDescMap; // src: server.dll:0x119f770; guess: name (the class's m_DataMap)
// src: str "spark_shower" / "CShower"; info static server.dll:0x12b5d20, schema binding server.dll:0x119bab0, data description map server.dll:0x119f770
IMPLEMENT_ENTITY_CLASS_INFO(CShower, CPointEntity, "spark_shower", "CShower",
                            &SchemaClassBindingStorage<CShower>::s_Binding, &g_CShower_DataDescMap);
// src: server.dll:0x835760 (688 B): getter; cache pointer server.dll:0x127e528, initialiser server.dll:0x06c570 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CShower);
ENTITY_CLASS_GETTER(CShower, CBaseEntity)

extern datamap_t g_CFilterName_DataDescMap; // src: server.dll:0x119f728; guess: name (the class's m_DataMap)
// src: str "filter_activator_name" / "CFilterName"; info static server.dll:0x12b5c40, schema binding server.dll:0x119bc70, data description map server.dll:0x119f728
IMPLEMENT_ENTITY_CLASS_INFO(CFilterName, CBaseFilter, "filter_activator_name", "CFilterName",
                            &SchemaClassBindingStorage<CFilterName>::s_Binding, &g_CFilterName_DataDescMap);
// src: server.dll:0x8380c0 (695 B): getter; cache pointer server.dll:0x127e648, initialiser server.dll:0x06d520 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CFilterName);
ENTITY_CLASS_GETTER(CFilterName, CBaseEntity)

extern datamap_t g_CFilterModel_DataDescMap; // src: server.dll:0x119f0c0; guess: name (the class's m_DataMap)
// src: str "filter_activator_model" / "CFilterModel"; info static server.dll:0x12b5bd0, schema binding server.dll:0x119bce0, data description map server.dll:0x119f0c0
IMPLEMENT_ENTITY_CLASS_INFO(CFilterModel, CBaseFilter, "filter_activator_model", "CFilterModel",
                            &SchemaClassBindingStorage<CFilterModel>::s_Binding, &g_CFilterModel_DataDescMap);
// src: server.dll:0x838410 (695 B): getter; cache pointer server.dll:0x127e6d8, initialiser server.dll:0x06d540 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CFilterModel);
ENTITY_CLASS_GETTER(CFilterModel, CBaseEntity)

extern datamap_t g_CFilterContext_DataDescMap; // src: server.dll:0x119eea0; guess: name (the class's m_DataMap)
// src: str "filter_activator_context" / "CFilterContext"; info static server.dll:0x12b5c08, schema binding server.dll:0x119bb90, data description map server.dll:0x119eea0
IMPLEMENT_ENTITY_CLASS_INFO(CFilterContext, CBaseFilter, "filter_activator_context", "CFilterContext",
                            &SchemaClassBindingStorage<CFilterContext>::s_Binding, &g_CFilterContext_DataDescMap);
// src: server.dll:0x838790 (695 B): getter; cache pointer server.dll:0x127e768, initialiser server.dll:0x06d560 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CFilterContext);
ENTITY_CLASS_GETTER(CFilterContext, CBaseEntity)

extern datamap_t g_FilterTeam_DataDescMap; // src: server.dll:0x119efb0; guess: name (the class's m_DataMap)
// src: str "filter_activator_team" / "FilterTeam"; info static server.dll:0x12b5b98, schema binding server.dll:0x119bc00, data description map server.dll:0x119efb0
IMPLEMENT_ENTITY_CLASS_INFO(FilterTeam, CBaseFilter, "filter_activator_team", "FilterTeam",
                            &SchemaClassBindingStorage<FilterTeam>::s_Binding, &g_FilterTeam_DataDescMap);
// src: server.dll:0x838b80 (695 B): getter; cache pointer server.dll:0x127e7f8, initialiser server.dll:0x06d580 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(FilterTeam);
ENTITY_CLASS_GETTER(FilterTeam, CBaseEntity)

extern datamap_t g_CFilterMassGreater_DataDescMap; // src: server.dll:0x119ec50; guess: name (the class's m_DataMap)
// src: str "filter_activator_mass_greater" / "CFilterMassGreater"; info static server.dll:0x12b5b28, schema binding server.dll:0x119be30, data description map server.dll:0x119ec50
IMPLEMENT_ENTITY_CLASS_INFO(CFilterMassGreater, CBaseFilter, "filter_activator_mass_greater", "CFilterMassGreater",
                            &SchemaClassBindingStorage<CFilterMassGreater>::s_Binding, &g_CFilterMassGreater_DataDescMap);
// src: server.dll:0x838e80 (695 B): getter; cache pointer server.dll:0x127e888, initialiser server.dll:0x06d5a0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CFilterMassGreater);
ENTITY_CLASS_GETTER(CFilterMassGreater, CBaseEntity)

extern datamap_t g_FilterDamageType_DataDescMap; // src: server.dll:0x119ec88; guess: name (the class's m_DataMap)
// src: str "filter_damage_type" / "FilterDamageType"; info static server.dll:0x12b5b60, schema binding server.dll:0x119bd50, data description map server.dll:0x119ec88
IMPLEMENT_ENTITY_CLASS_INFO(FilterDamageType, CBaseFilter, "filter_damage_type", "FilterDamageType",
                            &SchemaClassBindingStorage<FilterDamageType>::s_Binding, &g_FilterDamageType_DataDescMap);
// src: server.dll:0x839240 (695 B): getter; cache pointer server.dll:0x127e918, initialiser server.dll:0x06d5c0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(FilterDamageType);
ENTITY_CLASS_GETTER(FilterDamageType, CBaseEntity)

extern datamap_t g_FilterHealth_DataDescMap; // src: server.dll:0x119e960; guess: name (the class's m_DataMap)
// src: str "filter_health" / "FilterHealth"; info static server.dll:0x12b5ab8, schema binding server.dll:0x119bdc0, data description map server.dll:0x119e960
IMPLEMENT_ENTITY_CLASS_INFO(FilterHealth, CBaseFilter, "filter_health", "FilterHealth",
                            &SchemaClassBindingStorage<FilterHealth>::s_Binding, &g_FilterHealth_DataDescMap);
// src: server.dll:0x839540 (695 B): getter; cache pointer server.dll:0x127e9a8, initialiser server.dll:0x06d5e0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(FilterHealth);
ENTITY_CLASS_GETTER(FilterHealth, CBaseEntity)

extern datamap_t g_CFilterEnemy_DataDescMap; // src: server.dll:0x119e680; guess: name (the class's m_DataMap)
// src: str "filter_enemy" / "CFilterEnemy"; info static server.dll:0x12b5af0, schema binding server.dll:0x119bea0, data description map server.dll:0x119e680
IMPLEMENT_ENTITY_CLASS_INFO(CFilterEnemy, CBaseFilter, "filter_enemy", "CFilterEnemy",
                            &SchemaClassBindingStorage<CFilterEnemy>::s_Binding, &g_CFilterEnemy_DataDescMap);
// src: server.dll:0x839820 (695 B): getter; cache pointer server.dll:0x127ea38, initialiser server.dll:0x06d600 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CFilterEnemy);
ENTITY_CLASS_GETTER(CFilterEnemy, CBaseEntity)

extern datamap_t g_CFunc_LOD_DataDescMap; // src: server.dll:0x119c120; guess: name (the class's m_DataMap)
// src: str "func_lod" / "CFunc_LOD"; info static server.dll:0x12b58d0, schema binding server.dll:0x119bff0, data description map server.dll:0x119c120
IMPLEMENT_ENTITY_CLASS_INFO(CFunc_LOD, CBaseModelEntity, "func_lod", "CFunc_LOD",
                            &SchemaClassBindingStorage<CFunc_LOD>::s_Binding, &g_CFunc_LOD_DataDescMap);
// src: server.dll:0x844a30 (695 B): getter; cache pointer server.dll:0x127ed08, initialiser server.dll:0x06e580 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CFunc_LOD);
ENTITY_CLASS_GETTER(CFunc_LOD, CBaseModelEntity)

extern datamap_t g_CPointGamestatsCounter_DataDescMap; // src: server.dll:0x11a5858; guess: name (the class's m_DataMap)
// src: str "point_gamestats_counter" / "CPointGamestatsCounter"; info static server.dll:0x12b6058, schema binding server.dll:0x11a46b0, data description map server.dll:0x11a5858
IMPLEMENT_ENTITY_CLASS_INFO(CPointGamestatsCounter, CPointEntity, "point_gamestats_counter", "CPointGamestatsCounter",
                            &SchemaClassBindingStorage<CPointGamestatsCounter>::s_Binding, &g_CPointGamestatsCounter_DataDescMap);
// src: server.dll:0x861fe0 (688 B): getter; cache pointer server.dll:0x127f128, initialiser server.dll:0x06fa50 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CPointGamestatsCounter);
ENTITY_CLASS_GETTER(CPointGamestatsCounter, CBaseEntity)

extern datamap_t g_CInfoOverlayAccessor_DataDescMap; // src: server.dll:0x11b4710; guess: name (the class's m_DataMap)
// src: str "info_overlay_accessor" / "CInfoOverlayAccessor"; info static server.dll:0x12b84d0, schema binding server.dll:0x11a7100, data description map server.dll:0x11b4710
IMPLEMENT_ENTITY_CLASS_INFO(CInfoOverlayAccessor, CPointEntity, "info_overlay_accessor", "CInfoOverlayAccessor",
                            &SchemaClassBindingStorage<CInfoOverlayAccessor>::s_Binding, &g_CInfoOverlayAccessor_DataDescMap);
// src: server.dll:0x86e4a0 (688 B): getter; cache pointer server.dll:0x127f438, initialiser server.dll:0x070500 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CInfoOverlayAccessor);
ENTITY_CLASS_GETTER(CInfoOverlayAccessor, CBaseEntity)

extern datamap_t g_CInfoIntermission_DataDescMap; // src: server.dll:0x11b45c0; guess: name (the class's m_DataMap)
// src: str "info_intermission" / "CInfoIntermission"; info static server.dll:0x12b8498, schema binding server.dll:0x11a7170, data description map server.dll:0x11b45c0
IMPLEMENT_ENTITY_CLASS_INFO(CInfoIntermission, CPointEntity, "info_intermission", "CInfoIntermission",
                            &SchemaClassBindingStorage<CInfoIntermission>::s_Binding, &g_CInfoIntermission_DataDescMap);
// src: server.dll:0x86e830 (688 B): getter; cache pointer server.dll:0x127f4c8, initialiser server.dll:0x070520 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CInfoIntermission);
ENTITY_CLASS_GETTER(CInfoIntermission, CBaseEntity)

extern datamap_t g_CScriptItem_DataDescMap; // src: server.dll:0x11b3f28; guess: name (the class's m_DataMap)
// src: str "scripted_item_drop" / "CScriptItem"; info static server.dll:0x12b71d8, schema binding server.dll:0x11a71e0, data description map server.dll:0x11b3f28
IMPLEMENT_ENTITY_CLASS_INFO(CScriptItem, CItem, "scripted_item_drop", "CScriptItem",
                            &SchemaClassBindingStorage<CScriptItem>::s_Binding, &g_CScriptItem_DataDescMap);
// src: server.dll:0x873fb0 (688 B): getter; cache pointer server.dll:0x127f5e8, initialiser server.dll:0x070ba0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CScriptItem);
ENTITY_CLASS_GETTER(CScriptItem, CBaseAnimating)

extern datamap_t g_CLightGlow_DataDescMap; // src: server.dll:0x11b3db8; guess: name (the class's m_DataMap)
// src: str "env_lightglow" / "CLightGlow"; info static server.dll:0x12b71a0, schema binding server.dll:0x11a72c0, data description map server.dll:0x11b3db8
IMPLEMENT_ENTITY_CLASS_INFO(CLightGlow, CBaseModelEntity, "env_lightglow", "CLightGlow",
                            &SchemaClassBindingStorage<CLightGlow>::s_Binding, &g_CLightGlow_DataDescMap);
// src: server.dll:0x8748c0 (695 B): getter; cache pointer server.dll:0x127fac8, initialiser server.dll:0x070c60 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CLightGlow);
ENTITY_CLASS_GETTER(CLightGlow, CBaseModelEntity)

extern datamap_t g_CPointEntityAlias_water_lod_control_DataDescMap; // src: server.dll:0x11b32e0; guess: name (the class's m_DataMap)
// src: str "water_lod_control" / "CPointEntityAlias_water_lod_control"; info static server.dll:0x12b7160, schema binding server.dll:0x11a73a0, data description map server.dll:0x11b32e0
IMPLEMENT_ENTITY_CLASS_INFO(CPointEntityAlias_water_lod_control, CPointEntity, "water_lod_control", "CPointEntityAlias_water_lod_control",
                            &SchemaClassBindingStorage<CPointEntityAlias_water_lod_control>::s_Binding, &g_CPointEntityAlias_water_lod_control_DataDescMap);
// src: server.dll:0x875290 (688 B): getter; cache pointer server.dll:0x127fb58, initialiser server.dll:0x070c90 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CPointEntityAlias_water_lod_control);
ENTITY_CLASS_GETTER(CPointEntityAlias_water_lod_control, CBaseEntity)

extern datamap_t g_CMessageEntity_DataDescMap; // src: server.dll:0x11a8708; guess: name (the class's m_DataMap)
// src: str "point_message" / "CMessageEntity"; info static server.dll:0x12b6390, schema binding server.dll:0x11a82f0, data description map server.dll:0x11a8708
IMPLEMENT_ENTITY_CLASS_INFO(CMessageEntity, CPointEntity, "point_message", "CMessageEntity",
                            &SchemaClassBindingStorage<CMessageEntity>::s_Binding, &g_CMessageEntity_DataDescMap);
// src: server.dll:0x890150 (688 B): getter; cache pointer server.dll:0x1281b98, initialiser server.dll:0x075dc0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CMessageEntity);
ENTITY_CLASS_GETTER(CMessageEntity, CBaseEntity)

extern datamap_t g_CTriggerBrush_DataDescMap; // src: server.dll:0x11bef60; guess: name (the class's m_DataMap)
// src: str "trigger_brush" / "CTriggerBrush"; info static server.dll:0x12b8aa0, schema binding server.dll:0x11bfa70, data description map server.dll:0x11bef60
IMPLEMENT_ENTITY_CLASS_INFO(CTriggerBrush, CBaseModelEntity, "trigger_brush", "CTriggerBrush",
                            &SchemaClassBindingStorage<CTriggerBrush>::s_Binding, &g_CTriggerBrush_DataDescMap);
// src: server.dll:0x895cf0 (695 B): getter; cache pointer server.dll:0x1282048, initialiser server.dll:0x076470 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CTriggerBrush);
ENTITY_CLASS_GETTER(CTriggerBrush, CBaseModelEntity)

extern datamap_t g_CBaseMoveBehavior_DataDescMap; // src: server.dll:0x11be730; guess: name (the class's m_DataMap)
// src: str "move_keyframed" / "CBaseMoveBehavior"; info static server.dll:0x12b8a30, schema binding server.dll:0x11bfbc0, data description map server.dll:0x11be730
IMPLEMENT_ENTITY_CLASS_INFO(CBaseMoveBehavior, CPathKeyFrame, "move_keyframed", "CBaseMoveBehavior",
                            &SchemaClassBindingStorage<CBaseMoveBehavior>::s_Binding, &g_CBaseMoveBehavior_DataDescMap);
// src: server.dll:0x898130 (695 B): getter; cache pointer server.dll:0x1282168, initialiser server.dll:0x076760 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CBaseMoveBehavior);
ENTITY_CLASS_GETTER(CBaseMoveBehavior, CBaseEntity)

extern datamap_t g_CKeepUpright_DataDescMap; // src: server.dll:0x11bc880; guess: name (the class's m_DataMap)
// src: str "phys_keepupright" / "CKeepUpright"; info static server.dll:0x12b8910, schema binding server.dll:0x11bfdf0, data description map server.dll:0x11bc880
IMPLEMENT_ENTITY_CLASS_INFO(CKeepUpright, CPointEntity, "phys_keepupright", "CKeepUpright",
                            &SchemaClassBindingStorage<CKeepUpright>::s_Binding, &g_CKeepUpright_DataDescMap);
// src: server.dll:0x8a1020 (688 B): getter; cache pointer server.dll:0x12824d8, initialiser server.dll:0x078750 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CKeepUpright);
ENTITY_CLASS_GETTER(CKeepUpright, CBaseEntity)

extern datamap_t g_CPhysBallSocket_DataDescMap; // src: server.dll:0x11ba838; guess: name (the class's m_DataMap)
// src: str "phys_ballsocket" / "CPhysBallSocket"; info static server.dll:0x12b87f8, schema binding server.dll:0x11c0020, data description map server.dll:0x11ba838
IMPLEMENT_ENTITY_CLASS_INFO(CPhysBallSocket, CPhysConstraint, "phys_ballsocket", "CPhysBallSocket",
                            &SchemaClassBindingStorage<CPhysBallSocket>::s_Binding, &g_CPhysBallSocket_DataDescMap);
// src: server.dll:0x8a8390 (688 B): getter; cache pointer server.dll:0x12827a8, initialiser server.dll:0x0796e0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CPhysBallSocket);
ENTITY_CLASS_GETTER(CPhysBallSocket, CBaseEntity)

extern datamap_t g_CPhysSlideConstraint_DataDescMap; // src: server.dll:0x11ba1e8; guess: name (the class's m_DataMap)
// src: str "phys_slideconstraint" / "CPhysSlideConstraint"; info static server.dll:0x12b87c0, schema binding server.dll:0x11c0090, data description map server.dll:0x11ba1e8
IMPLEMENT_ENTITY_CLASS_INFO(CPhysSlideConstraint, CPhysConstraint, "phys_slideconstraint", "CPhysSlideConstraint",
                            &SchemaClassBindingStorage<CPhysSlideConstraint>::s_Binding, &g_CPhysSlideConstraint_DataDescMap);
// src: server.dll:0x8a89c0 (688 B): getter; cache pointer server.dll:0x1282838, initialiser server.dll:0x079700 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CPhysSlideConstraint);
ENTITY_CLASS_GETTER(CPhysSlideConstraint, CBaseEntity)

extern datamap_t g_CPhysFixed_DataDescMap; // src: server.dll:0x11b9d38; guess: name (the class's m_DataMap)
// src: str "phys_constraint" / "CPhysFixed"; info static server.dll:0x12b8788, schema binding server.dll:0x11c0100, data description map server.dll:0x11b9d38
IMPLEMENT_ENTITY_CLASS_INFO(CPhysFixed, CPhysConstraint, "phys_constraint", "CPhysFixed",
                            &SchemaClassBindingStorage<CPhysFixed>::s_Binding, &g_CPhysFixed_DataDescMap);
// src: server.dll:0x8aa440 (688 B): getter; cache pointer server.dll:0x12828c8, initialiser server.dll:0x079720 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CPhysFixed);
ENTITY_CLASS_GETTER(CPhysFixed, CBaseEntity)

extern datamap_t g_CPhysPulley_DataDescMap; // src: server.dll:0x11b9af0; guess: name (the class's m_DataMap)
// src: str "phys_pulleyconstraint" / "CPhysPulley"; info static server.dll:0x12b8718, schema binding server.dll:0x11c01e0, data description map server.dll:0x11b9af0
IMPLEMENT_ENTITY_CLASS_INFO(CPhysPulley, CPhysConstraint, "phys_pulleyconstraint", "CPhysPulley",
                            &SchemaClassBindingStorage<CPhysPulley>::s_Binding, &g_CPhysPulley_DataDescMap);
// src: server.dll:0x8ab1b0 (688 B): getter; cache pointer server.dll:0x1282958, initialiser server.dll:0x079740 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CPhysPulley);
ENTITY_CLASS_GETTER(CPhysPulley, CBaseEntity)

extern datamap_t g_CPhysLength_DataDescMap; // src: server.dll:0x11b9a80; guess: name (the class's m_DataMap)
// src: str "phys_lengthconstraint" / "CPhysLength"; info static server.dll:0x12b8750, schema binding server.dll:0x11c0170, data description map server.dll:0x11b9a80
IMPLEMENT_ENTITY_CLASS_INFO(CPhysLength, CPhysConstraint, "phys_lengthconstraint", "CPhysLength",
                            &SchemaClassBindingStorage<CPhysLength>::s_Binding, &g_CPhysLength_DataDescMap);
// src: server.dll:0x8ab720 (688 B): getter; cache pointer server.dll:0x12829e8, initialiser server.dll:0x079760 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CPhysLength);
ENTITY_CLASS_GETTER(CPhysLength, CBaseEntity)

extern datamap_t g_CRagdollConstraint_DataDescMap; // src: server.dll:0x11b9ab8; guess: name (the class's m_DataMap)
// src: str "phys_ragdollconstraint" / "CRagdollConstraint"; info static server.dll:0x12b86e0, schema binding server.dll:0x11c0250, data description map server.dll:0x11b9ab8
IMPLEMENT_ENTITY_CLASS_INFO(CRagdollConstraint, CPhysConstraint, "phys_ragdollconstraint", "CRagdollConstraint",
                            &SchemaClassBindingStorage<CRagdollConstraint>::s_Binding, &g_CRagdollConstraint_DataDescMap);
// src: server.dll:0x8abc40 (688 B): getter; cache pointer server.dll:0x1282a78, initialiser server.dll:0x079780 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CRagdollConstraint);
ENTITY_CLASS_GETTER(CRagdollConstraint, CBaseEntity)

extern datamap_t g_CGenericConstraint_DataDescMap; // src: server.dll:0x11b97d0; guess: name (the class's m_DataMap)
// src: str "phys_genericconstraint" / "CGenericConstraint"; info static server.dll:0x12b86a8, schema binding server.dll:0x11c02c0, data description map server.dll:0x11b97d0
IMPLEMENT_ENTITY_CLASS_INFO(CGenericConstraint, CPhysConstraint, "phys_genericconstraint", "CGenericConstraint",
                            &SchemaClassBindingStorage<CGenericConstraint>::s_Binding, &g_CGenericConstraint_DataDescMap);
// src: server.dll:0x8ac670 (688 B): getter; cache pointer server.dll:0x1282b08, initialiser server.dll:0x0797a0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CGenericConstraint);
ENTITY_CLASS_GETTER(CGenericConstraint, CBaseEntity)

extern datamap_t g_CRagdollPropAlias_physics_prop_ragdoll_DataDescMap; // src: server.dll:0x11b4e80; guess: name (the class's m_DataMap)
// src: str "physics_prop_ragdoll" / "CRagdollPropAlias_physics_prop_ragdoll"; info static server.dll:0x12b85b8, schema binding server.dll:0x11c03a0, data description map server.dll:0x11b4e80
IMPLEMENT_ENTITY_CLASS_INFO(CRagdollPropAlias_physics_prop_ragdoll, CRagdollProp, "physics_prop_ragdoll", "CRagdollPropAlias_physics_prop_ragdoll",
                            &SchemaClassBindingStorage<CRagdollPropAlias_physics_prop_ragdoll>::s_Binding, &g_CRagdollPropAlias_physics_prop_ragdoll_DataDescMap);
// src: server.dll:0x8bd360 (695 B): getter; cache pointer server.dll:0x1282d78, initialiser server.dll:0x07a2f0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CRagdollPropAlias_physics_prop_ragdoll);
ENTITY_CLASS_GETTER(CRagdollPropAlias_physics_prop_ragdoll, CBaseAnimating)

extern datamap_t g_CRagdollPropAttached_DataDescMap; // src: server.dll:0x11b4eb8; guess: name (the class's m_DataMap)
// src: str "prop_ragdoll_attached" / "CRagdollPropAttached"; info static server.dll:0x12b8578, schema binding server.dll:0x11c0410, data description map server.dll:0x11b4eb8
IMPLEMENT_ENTITY_CLASS_INFO(CRagdollPropAttached, CRagdollProp, "prop_ragdoll_attached", "CRagdollPropAttached",
                            &SchemaClassBindingStorage<CRagdollPropAttached>::s_Binding, &g_CRagdollPropAttached_DataDescMap);
// src: server.dll:0x8c40b0 (695 B): getter; cache pointer server.dll:0x1282e08, initialiser server.dll:0x07a360 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CRagdollPropAttached);
ENTITY_CLASS_GETTER(CRagdollPropAttached, CBaseAnimating)

extern datamap_t g_CSimplePhysicsBrush_DataDescMap; // src: server.dll:0x11ca080; guess: name (the class's m_DataMap)
// src: str "simple_physics_brush" / "CSimplePhysicsBrush"; info static server.dll:0x12b9578, schema binding server.dll:0x11c04f0, data description map server.dll:0x11ca080
IMPLEMENT_ENTITY_CLASS_INFO(CSimplePhysicsBrush, CBaseModelEntity, "simple_physics_brush", "CSimplePhysicsBrush",
                            &SchemaClassBindingStorage<CSimplePhysicsBrush>::s_Binding, &g_CSimplePhysicsBrush_DataDescMap);
// src: server.dll:0x8d4110 (695 B): getter; cache pointer server.dll:0x12830c8, initialiser server.dll:0x07ace0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CSimplePhysicsBrush);
ENTITY_CLASS_GETTER(CSimplePhysicsBrush, CBaseModelEntity)

extern datamap_t g_CSimplePhysicsProp_DataDescMap; // src: server.dll:0x11c9e20; guess: name (the class's m_DataMap)
// src: str "simple_physics_prop" / "CSimplePhysicsProp"; info static server.dll:0x12b9508, schema binding server.dll:0x11c0560, data description map server.dll:0x11c9e20
IMPLEMENT_ENTITY_CLASS_INFO(CSimplePhysicsProp, CBaseProp, "simple_physics_prop", "CSimplePhysicsProp",
                            &SchemaClassBindingStorage<CSimplePhysicsProp>::s_Binding, &g_CSimplePhysicsProp_DataDescMap);
// src: server.dll:0x8d4570 (688 B): getter; cache pointer server.dll:0x1283158, initialiser server.dll:0x07ad30 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CSimplePhysicsProp);
ENTITY_CLASS_GETTER(CSimplePhysicsProp, CBaseAnimating)

extern datamap_t g_CPointPush_DataDescMap; // src: server.dll:0x11ca0b8; guess: name (the class's m_DataMap)
// src: str "point_push" / "CPointPush"; info static server.dll:0x12b9058, schema binding server.dll:0x11c0640, data description map server.dll:0x11ca0b8
IMPLEMENT_ENTITY_CLASS_INFO(CPointPush, CPointEntity, "point_push", "CPointPush",
                            &SchemaClassBindingStorage<CPointPush>::s_Binding, &g_CPointPush_DataDescMap);
// src: server.dll:0x8d6bf0 (688 B): getter; cache pointer server.dll:0x1283278, initialiser server.dll:0x07afd0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CPointPush);
ENTITY_CLASS_GETTER(CPointPush, CBaseEntity)

extern datamap_t g_CSprayCan_DataDescMap; // src: server.dll:0x11c4530; guess: name (the class's m_DataMap)
// src: str "spraycan" / "CSprayCan"; info static server.dll:0x12b8f38, schema binding server.dll:0x11c06b0, data description map server.dll:0x11c4530
IMPLEMENT_ENTITY_CLASS_INFO(CSprayCan, CPointEntity, "spraycan", "CSprayCan",
                            &SchemaClassBindingStorage<CSprayCan>::s_Binding, &g_CSprayCan_DataDescMap);
// src: server.dll:0x8ebc50 (688 B): getter; cache pointer server.dll:0x1283358, initialiser server.dll:0x07bc50 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CSprayCan);
ENTITY_CLASS_GETTER(CSprayCan, CBaseEntity)

extern datamap_t g_CStripWeapons_DataDescMap; // src: server.dll:0x11c4920; guess: name (the class's m_DataMap)
// src: str "player_weaponstrip" / "CStripWeapons"; info static server.dll:0x12b8ec8, schema binding server.dll:0x11c0790, data description map server.dll:0x11c4920
IMPLEMENT_ENTITY_CLASS_INFO(CStripWeapons, CPointEntity, "player_weaponstrip", "CStripWeapons",
                            &SchemaClassBindingStorage<CStripWeapons>::s_Binding, &g_CStripWeapons_DataDescMap);
// src: server.dll:0x8f0b70 (688 B): getter; cache pointer server.dll:0x12833e8, initialiser server.dll:0x07bca0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CStripWeapons);
ENTITY_CLASS_GETTER(CStripWeapons, CBaseEntity)

extern datamap_t g_CMovementSpeedMod_DataDescMap; // src: server.dll:0x11c4818; guess: name (the class's m_DataMap)
// src: str "player_speedmod" / "CMovementSpeedMod"; info static server.dll:0x12b8e90, schema binding server.dll:0x11c0800, data description map server.dll:0x11c4818
IMPLEMENT_ENTITY_CLASS_INFO(CMovementSpeedMod, CPointEntity, "player_speedmod", "CMovementSpeedMod",
                            &SchemaClassBindingStorage<CMovementSpeedMod>::s_Binding, &g_CMovementSpeedMod_DataDescMap);
// src: server.dll:0x8f1730 (688 B): getter; cache pointer server.dll:0x1283508, initialiser server.dll:0x07bf10 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CMovementSpeedMod);
ENTITY_CLASS_GETTER(CMovementSpeedMod, CBaseEntity)

extern datamap_t g_CPropHMDAvatar_DataDescMap; // src: server.dll:0x11d2210; guess: name (the class's m_DataMap)
// src: str "prop_hmd_avatar" / "CPropHMDAvatar"; info static server.dll:0x12ba2a0, schema binding server.dll:0x11cc3c0, data description map server.dll:0x11d2210
IMPLEMENT_ENTITY_CLASS_INFO(CPropHMDAvatar, CPropVRTrackedObject, "prop_hmd_avatar", "CPropHMDAvatar",
                            &SchemaClassBindingStorage<CPropHMDAvatar>::s_Binding, &g_CPropHMDAvatar_DataDescMap);
// src: server.dll:0x90a920 (695 B): getter; cache pointer server.dll:0x1285598, initialiser server.dll:0x07e0a0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CPropHMDAvatar);
ENTITY_CLASS_GETTER(CPropHMDAvatar, CPropHMDAvatar)

extern datamap_t g_CPropVRHand_DataDescMap; // src: server.dll:0x11d0e88; guess: name (the class's m_DataMap)
// src: str "prop_vr_hand" / "CPropVRHand"; info static server.dll:0x12b9fa8, schema binding server.dll:0x11cc430, data description map server.dll:0x11d0e88
IMPLEMENT_ENTITY_CLASS_INFO(CPropVRHand, CPropVRTrackedObject, "prop_vr_hand", "CPropVRHand",
                            &SchemaClassBindingStorage<CPropVRHand>::s_Binding, &g_CPropVRHand_DataDescMap);
// src: server.dll:0x90acb0 (695 B): getter; cache pointer server.dll:0x1285628, initialiser server.dll:0x07e850 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CPropVRHand);
ENTITY_CLASS_GETTER(CPropVRHand, CPropVRHand)

extern datamap_t g_CPointAngularVelocitySensor_DataDescMap; // src: server.dll:0x11d3420; guess: name (the class's m_DataMap)
// src: str "point_angularvelocitysensor" / "CPointAngularVelocitySensor"; info static server.dll:0x12b9de8, schema binding server.dll:0x11cc580, data description map server.dll:0x11d3420
IMPLEMENT_ENTITY_CLASS_INFO(CPointAngularVelocitySensor, CPointEntity, "point_angularvelocitysensor", "CPointAngularVelocitySensor",
                            &SchemaClassBindingStorage<CPointAngularVelocitySensor>::s_Binding, &g_CPointAngularVelocitySensor_DataDescMap);
// src: server.dll:0x911b50 (688 B): getter; cache pointer server.dll:0x1283c68, initialiser server.dll:0x07d880 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CPointAngularVelocitySensor);
ENTITY_CLASS_GETTER(CPointAngularVelocitySensor, CBaseEntity)

extern datamap_t g_CPointVelocitySensor_DataDescMap; // src: server.dll:0x11d31e8; guess: name (the class's m_DataMap)
// src: str "point_velocitysensor" / "CPointVelocitySensor"; info static server.dll:0x12b9e20, schema binding server.dll:0x11cc5f0, data description map server.dll:0x11d31e8
IMPLEMENT_ENTITY_CLASS_INFO(CPointVelocitySensor, CPointEntity, "point_velocitysensor", "CPointVelocitySensor",
                            &SchemaClassBindingStorage<CPointVelocitySensor>::s_Binding, &g_CPointVelocitySensor_DataDescMap);
// src: server.dll:0x913a50 (688 B): getter; cache pointer server.dll:0x1283cf8, initialiser server.dll:0x07d8a0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CPointVelocitySensor);
ENTITY_CLASS_GETTER(CPointVelocitySensor, CBaseEntity)

extern datamap_t g_COrnamentProp_DataDescMap; // src: server.dll:0x11cf6c0; guess: name (the class's m_DataMap)
// src: str "prop_dynamic_ornament" / "COrnamentProp"; info static server.dll:0x12b9c50, schema binding server.dll:0x11cc660, data description map server.dll:0x11cf6c0
IMPLEMENT_ENTITY_CLASS_INFO(COrnamentProp, CDynamicProp, "prop_dynamic_ornament", "COrnamentProp",
                            &SchemaClassBindingStorage<COrnamentProp>::s_Binding, &g_COrnamentProp_DataDescMap);
// src: server.dll:0x922570 (695 B): getter; cache pointer server.dll:0x12858a8, initialiser server.dll:0x07f380 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(COrnamentProp);
ENTITY_CLASS_GETTER(COrnamentProp, CBaseAnimating)

extern datamap_t g_CPhysicsPropAlias_physics_prop_DataDescMap; // src: server.dll:0x11cdf10; guess: name (the class's m_DataMap)
// src: str "physics_prop" / "CPhysicsPropAlias_physics_prop"; info static server.dll:0x12b9be0, schema binding server.dll:0x11cc7b0, data description map server.dll:0x11cdf10
IMPLEMENT_ENTITY_CLASS_INFO(CPhysicsPropAlias_physics_prop, CPhysicsProp, "physics_prop", "CPhysicsPropAlias_physics_prop",
                            &SchemaClassBindingStorage<CPhysicsPropAlias_physics_prop>::s_Binding, &g_CPhysicsPropAlias_physics_prop_DataDescMap);
// src: server.dll:0x922c10 (702 B): getter; cache pointer server.dll:0x1285938, initialiser server.dll:0x07f3a0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CPhysicsPropAlias_physics_prop);
ENTITY_CLASS_GETTER(CPhysicsPropAlias_physics_prop, CPhysicsProp)

extern datamap_t g_CPhysicsPropOverride_DataDescMap; // src: server.dll:0x11cddb8; guess: name (the class's m_DataMap)
// src: str "prop_physics_override" / "CPhysicsPropOverride"; info static server.dll:0x12b9c18, schema binding server.dll:0x11cc740, data description map server.dll:0x11cddb8
IMPLEMENT_ENTITY_CLASS_INFO(CPhysicsPropOverride, CPhysicsProp, "prop_physics_override", "CPhysicsPropOverride",
                            &SchemaClassBindingStorage<CPhysicsPropOverride>::s_Binding, &g_CPhysicsPropOverride_DataDescMap);
// src: server.dll:0x922ee0 (702 B): getter; cache pointer server.dll:0x1285a58, initialiser server.dll:0x07f410 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CPhysicsPropOverride);
ENTITY_CLASS_GETTER(CPhysicsPropOverride, CPhysicsProp)

extern datamap_t g_CPhysicsPropRespawnable_DataDescMap; // src: server.dll:0x11cdfc0; guess: name (the class's m_DataMap)
// src: str "prop_physics_respawnable" / "CPhysicsPropRespawnable"; info static server.dll:0x12b9ba8, schema binding server.dll:0x11cc820, data description map server.dll:0x11cdfc0
IMPLEMENT_ENTITY_CLASS_INFO(CPhysicsPropRespawnable, CPhysicsProp, "prop_physics_respawnable", "CPhysicsPropRespawnable",
                            &SchemaClassBindingStorage<CPhysicsPropRespawnable>::s_Binding, &g_CPhysicsPropRespawnable_DataDescMap);
// src: server.dll:0x9299b0 (702 B): getter; cache pointer server.dll:0x1285b48, initialiser server.dll:0x07f460 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CPhysicsPropRespawnable);
ENTITY_CLASS_GETTER(CPhysicsPropRespawnable, CPhysicsProp)

extern datamap_t g_CAISound_DataDescMap; // src: server.dll:0x11d9560; guess: name (the class's m_DataMap)
// src: str "ai_sound" / "CAISound"; info static server.dll:0x12ba928, schema binding server.dll:0x11d6790, data description map server.dll:0x11d9560
IMPLEMENT_ENTITY_CLASS_INFO(CAISound, CPointEntity, "ai_sound", "CAISound",
                            &SchemaClassBindingStorage<CAISound>::s_Binding, &g_CAISound_DataDescMap);
// src: server.dll:0x955ba0 (688 B): getter; cache pointer server.dll:0x12868b8, initialiser server.dll:0x082c90 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CAISound);
ENTITY_CLASS_GETTER(CAISound, CBaseEntity)

extern datamap_t g_CTriggerSoundscape_DataDescMap; // src: server.dll:0x11d6d60; guess: name (the class's m_DataMap)
// src: str "trigger_soundscape" / "CTriggerSoundscape"; info static server.dll:0x12ba6f0, schema binding server.dll:0x11d6b10, data description map server.dll:0x11d6d60
IMPLEMENT_ENTITY_CLASS_INFO(CTriggerSoundscape, CBaseTrigger, "trigger_soundscape", "CTriggerSoundscape",
                            &SchemaClassBindingStorage<CTriggerSoundscape>::s_Binding, &g_CTriggerSoundscape_DataDescMap);
// src: server.dll:0x95f370 (695 B): getter; cache pointer server.dll:0x1286f48, initialiser server.dll:0x0841a0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CTriggerSoundscape);
ENTITY_CLASS_GETTER(CTriggerSoundscape, CBaseTrigger)

extern datamap_t g_CBaseDMStart_DataDescMap; // src: server.dll:0x11e8990; guess: name (the class's m_DataMap)
// src: str "info_player_deathmatch" / "CBaseDMStart"; info static server.dll:0x12bd4b0, schema binding server.dll:0x11e1580, data description map server.dll:0x11e8990
IMPLEMENT_ENTITY_CLASS_INFO(CBaseDMStart, CPointEntity, "info_player_deathmatch", "CBaseDMStart",
                            &SchemaClassBindingStorage<CBaseDMStart>::s_Binding, &g_CBaseDMStart_DataDescMap);
// src: server.dll:0x968ac0 (688 B): getter; cache pointer server.dll:0x1287188, initialiser server.dll:0x084aa0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CBaseDMStart);
ENTITY_CLASS_GETTER(CBaseDMStart, CBaseEntity)

extern datamap_t g_CInfoLandmark_DataDescMap; // src: server.dll:0x11e7ea0; guess: name (the class's m_DataMap)
// src: str "info_landmark" / "CInfoLandmark"; info static server.dll:0x12bd478, schema binding server.dll:0x11e1510, data description map server.dll:0x11e7ea0
IMPLEMENT_ENTITY_CLASS_INFO(CInfoLandmark, CPointEntity, "info_landmark", "CInfoLandmark",
                            &SchemaClassBindingStorage<CInfoLandmark>::s_Binding, &g_CInfoLandmark_DataDescMap);
// src: server.dll:0x968d90 (688 B): getter; cache pointer server.dll:0x1287218, initialiser server.dll:0x084ac0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CInfoLandmark);
ENTITY_CLASS_GETTER(CInfoLandmark, CBaseEntity)

extern datamap_t g_CTriggerRemove_DataDescMap; // src: server.dll:0x11e7428; guess: name (the class's m_DataMap)
// src: str "trigger_remove" / "CTriggerRemove"; info static server.dll:0x12bcb58, schema binding server.dll:0x11e1660, data description map server.dll:0x11e7428
IMPLEMENT_ENTITY_CLASS_INFO(CTriggerRemove, CBaseTrigger, "trigger_remove", "CTriggerRemove",
                            &SchemaClassBindingStorage<CTriggerRemove>::s_Binding, &g_CTriggerRemove_DataDescMap);
// src: server.dll:0x970710 (695 B): getter; cache pointer server.dll:0x1287598, initialiser server.dll:0x0866b0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CTriggerRemove);
ENTITY_CLASS_GETTER(CTriggerRemove, CBaseTrigger)

extern datamap_t g_CScriptTriggerOnce_DataDescMap; // src: server.dll:0x11e69a8; guess: name (the class's m_DataMap)
// src: str "script_trigger_once" / "CScriptTriggerOnce"; info static server.dll:0x12bc868, schema binding server.dll:0x11e1740, data description map server.dll:0x11e69a8
IMPLEMENT_ENTITY_CLASS_INFO(CScriptTriggerOnce, CTriggerOnce, "script_trigger_once", "CScriptTriggerOnce",
                            &SchemaClassBindingStorage<CScriptTriggerOnce>::s_Binding, &g_CScriptTriggerOnce_DataDescMap);
// src: server.dll:0x974320 (695 B): getter; cache pointer server.dll:0x12877d8, initialiser server.dll:0x086dc0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CScriptTriggerOnce);
ENTITY_CLASS_GETTER(CScriptTriggerOnce, CBaseTrigger)

extern datamap_t g_CTriggerLook_DataDescMap; // src: server.dll:0x11e69e0; guess: name (the class's m_DataMap)
// src: str "trigger_look" / "CTriggerLook"; info static server.dll:0x12bc8a0, schema binding server.dll:0x11e1820, data description map server.dll:0x11e69e0
IMPLEMENT_ENTITY_CLASS_INFO(CTriggerLook, CTriggerOnce, "trigger_look", "CTriggerLook",
                            &SchemaClassBindingStorage<CTriggerLook>::s_Binding, &g_CTriggerLook_DataDescMap);
// src: server.dll:0x9746c0 (695 B): getter; cache pointer server.dll:0x1287868, initialiser server.dll:0x086de0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CTriggerLook);
ENTITY_CLASS_GETTER(CTriggerLook, CBaseTrigger)

extern datamap_t g_CTriggerVolume_DataDescMap; // src: server.dll:0x11e6140; guess: name (the class's m_DataMap)
// src: str "trigger_transition" / "CTriggerVolume"; info static server.dll:0x12bc828, schema binding server.dll:0x11e1900, data description map server.dll:0x11e6140
IMPLEMENT_ENTITY_CLASS_INFO(CTriggerVolume, CBaseModelEntity, "trigger_transition", "CTriggerVolume",
                            &SchemaClassBindingStorage<CTriggerVolume>::s_Binding, &g_CTriggerVolume_DataDescMap);
// src: server.dll:0x9761b0 (695 B): getter; cache pointer server.dll:0x12878f8, initialiser server.dll:0x086e00 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CTriggerVolume);
ENTITY_CLASS_GETTER(CTriggerVolume, CBaseModelEntity)

extern datamap_t g_CInfoTeleportDestination_DataDescMap; // src: server.dll:0x11e2730; guess: name (the class's m_DataMap)
// src: str "info_teleport_destination" / "CInfoTeleportDestination"; info static server.dll:0x12bc778, schema binding server.dll:0x11e1a50, data description map server.dll:0x11e2730
IMPLEMENT_ENTITY_CLASS_INFO(CInfoTeleportDestination, CPointEntity, "info_teleport_destination", "CInfoTeleportDestination",
                            &SchemaClassBindingStorage<CInfoTeleportDestination>::s_Binding, &g_CInfoTeleportDestination_DataDescMap);
// src: server.dll:0x97bf00 (688 B): getter; cache pointer server.dll:0x1287aa8, initialiser server.dll:0x087230 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CInfoTeleportDestination);
ENTITY_CLASS_GETTER(CInfoTeleportDestination, CBaseEntity)

extern datamap_t g_CTriggerToggleSave_DataDescMap; // src: server.dll:0x11e54e0; guess: name (the class's m_DataMap)
// src: str "trigger_togglesave" / "CTriggerToggleSave"; info static server.dll:0x12bc740, schema binding server.dll:0x11e19e0, data description map server.dll:0x11e54e0
IMPLEMENT_ENTITY_CLASS_INFO(CTriggerToggleSave, CBaseTrigger, "trigger_togglesave", "CTriggerToggleSave",
                            &SchemaClassBindingStorage<CTriggerToggleSave>::s_Binding, &g_CTriggerToggleSave_DataDescMap);
// src: server.dll:0x97c1c0 (695 B): getter; cache pointer server.dll:0x1287b38, initialiser server.dll:0x087280 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CTriggerToggleSave);
ENTITY_CLASS_GETTER(CTriggerToggleSave, CBaseTrigger)

extern datamap_t g_CTriggerSave_DataDescMap; // src: server.dll:0x11e5518; guess: name (the class's m_DataMap)
// src: str "trigger_autosave" / "CTriggerSave"; info static server.dll:0x12bc708, schema binding server.dll:0x11e1ac0, data description map server.dll:0x11e5518
IMPLEMENT_ENTITY_CLASS_INFO(CTriggerSave, CBaseTrigger, "trigger_autosave", "CTriggerSave",
                            &SchemaClassBindingStorage<CTriggerSave>::s_Binding, &g_CTriggerSave_DataDescMap);
// src: server.dll:0x97c570 (695 B): getter; cache pointer server.dll:0x1287bc8, initialiser server.dll:0x0872a0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CTriggerSave);
ENTITY_CLASS_GETTER(CTriggerSave, CBaseTrigger)

extern datamap_t g_CTriggerGravity_DataDescMap; // src: server.dll:0x11e52c8; guess: name (the class's m_DataMap)
// src: str "trigger_gravity" / "CTriggerGravity"; info static server.dll:0x12bc5c0, schema binding server.dll:0x11e1c10, data description map server.dll:0x11e52c8
IMPLEMENT_ENTITY_CLASS_INFO(CTriggerGravity, CBaseTrigger, "trigger_gravity", "CTriggerGravity",
                            &SchemaClassBindingStorage<CTriggerGravity>::s_Binding, &g_CTriggerGravity_DataDescMap);
// src: server.dll:0x97cbf0 (695 B): getter; cache pointer server.dll:0x1287c58, initialiser server.dll:0x0872c0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CTriggerGravity);
ENTITY_CLASS_GETTER(CTriggerGravity, CBaseTrigger)

extern datamap_t g_CTriggerProximity_DataDescMap; // src: server.dll:0x11e43a0; guess: name (the class's m_DataMap)
// src: str "trigger_proximity" / "CTriggerProximity"; info static server.dll:0x12bc240, schema binding server.dll:0x11e1dd0, data description map server.dll:0x11e43a0
IMPLEMENT_ENTITY_CLASS_INFO(CTriggerProximity, CBaseTrigger, "trigger_proximity", "CTriggerProximity",
                            &SchemaClassBindingStorage<CTriggerProximity>::s_Binding, &g_CTriggerProximity_DataDescMap);
// src: server.dll:0x980050 (695 B): getter; cache pointer server.dll:0x1287e08, initialiser server.dll:0x087780 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CTriggerProximity);
ENTITY_CLASS_GETTER(CTriggerProximity, CBaseTrigger)

extern datamap_t g_CLogicProximity_DataDescMap; // src: server.dll:0x11e2480; guess: name (the class's m_DataMap)
// src: str "logic_proximity" / "CLogicProximity"; info static server.dll:0x12bc278, schema binding server.dll:0x11e1cf0, data description map server.dll:0x11e2480
IMPLEMENT_ENTITY_CLASS_INFO(CLogicProximity, CPointEntity, "logic_proximity", "CLogicProximity",
                            &SchemaClassBindingStorage<CLogicProximity>::s_Binding, &g_CLogicProximity_DataDescMap);
// src: server.dll:0x980680 (688 B): getter; cache pointer server.dll:0x1287f58, initialiser server.dll:0x0877a0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CLogicProximity);
ENTITY_CLASS_GETTER(CLogicProximity, CBaseEntity)

extern datamap_t g_CTriggerPlayerMovement_DataDescMap; // src: server.dll:0x11e3ff0; guess: name (the class's m_DataMap)
// src: str "trigger_playermovement" / "CTriggerPlayerMovement"; info static server.dll:0x12bc208, schema binding server.dll:0x11e1e40, data description map server.dll:0x11e3ff0
IMPLEMENT_ENTITY_CLASS_INFO(CTriggerPlayerMovement, CBaseTrigger, "trigger_playermovement", "CTriggerPlayerMovement",
                            &SchemaClassBindingStorage<CTriggerPlayerMovement>::s_Binding, &g_CTriggerPlayerMovement_DataDescMap);
// src: server.dll:0x9818c0 (695 B): getter; cache pointer server.dll:0x1288078, initialiser server.dll:0x087a40 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CTriggerPlayerMovement);
ENTITY_CLASS_GETTER(CTriggerPlayerMovement, CBaseTrigger)

extern datamap_t g_CServerRagdollTrigger_DataDescMap; // src: server.dll:0x11e23e0; guess: name (the class's m_DataMap)
// src: str "trigger_serverragdoll" / "CServerRagdollTrigger"; info static server.dll:0x12bc0f8, schema binding server.dll:0x11e1eb0, data description map server.dll:0x11e23e0
IMPLEMENT_ENTITY_CLASS_INFO(CServerRagdollTrigger, CBaseTrigger, "trigger_serverragdoll", "CServerRagdollTrigger",
                            &SchemaClassBindingStorage<CServerRagdollTrigger>::s_Binding, &g_CServerRagdollTrigger_DataDescMap);
// src: server.dll:0x981e10 (695 B): getter; cache pointer server.dll:0x1288108, initialiser server.dll:0x087a60 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CServerRagdollTrigger);
ENTITY_CLASS_GETTER(CServerRagdollTrigger, CBaseTrigger)

extern datamap_t g_CTriggerActiveWeaponDetect_DataDescMap; // src: server.dll:0x11e3f80; guess: name (the class's m_DataMap)
// src: str "trigger_active_weapon_detect" / "CTriggerActiveWeaponDetect"; info static server.dll:0x12bc198, schema binding server.dll:0x11e1f90, data description map server.dll:0x11e3f80
IMPLEMENT_ENTITY_CLASS_INFO(CTriggerActiveWeaponDetect, CBaseTrigger, "trigger_active_weapon_detect", "CTriggerActiveWeaponDetect",
                            &SchemaClassBindingStorage<CTriggerActiveWeaponDetect>::s_Binding, &g_CTriggerActiveWeaponDetect_DataDescMap);
// src: server.dll:0x982440 (695 B): getter; cache pointer server.dll:0x1288198, initialiser server.dll:0x087ab0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CTriggerActiveWeaponDetect);
ENTITY_CLASS_GETTER(CTriggerActiveWeaponDetect, CBaseTrigger)

extern datamap_t g_CTriggerPhysics_DataDescMap; // src: server.dll:0x11e3fb8; guess: name (the class's m_DataMap)
// src: str "trigger_physics" / "CTriggerPhysics"; info static server.dll:0x12bc058, schema binding server.dll:0x11e1f20, data description map server.dll:0x11e3fb8
IMPLEMENT_ENTITY_CLASS_INFO(CTriggerPhysics, CBaseTrigger, "trigger_physics", "CTriggerPhysics",
                            &SchemaClassBindingStorage<CTriggerPhysics>::s_Binding, &g_CTriggerPhysics_DataDescMap);
// src: server.dll:0x982f90 (695 B): getter; cache pointer server.dll:0x1288228, initialiser server.dll:0x087ad0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CTriggerPhysics);
ENTITY_CLASS_GETTER(CTriggerPhysics, CBaseTrigger)

extern datamap_t g_CTriggerDetectBulletFire_DataDescMap; // src: server.dll:0x11e3178; guess: name (the class's m_DataMap)
// src: str "trigger_detect_bullet_fire" / "CTriggerDetectBulletFire"; info static server.dll:0x12bbfe8, schema binding server.dll:0x11e2000, data description map server.dll:0x11e3178
IMPLEMENT_ENTITY_CLASS_INFO(CTriggerDetectBulletFire, CBaseTrigger, "trigger_detect_bullet_fire", "CTriggerDetectBulletFire",
                            &SchemaClassBindingStorage<CTriggerDetectBulletFire>::s_Binding, &g_CTriggerDetectBulletFire_DataDescMap);
// src: server.dll:0x986630 (695 B): getter; cache pointer server.dll:0x12882b8, initialiser server.dll:0x087af0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CTriggerDetectBulletFire);
ENTITY_CLASS_GETTER(CTriggerDetectBulletFire, CBaseTrigger)

extern datamap_t g_CTriggerDetectExplosion_DataDescMap; // src: server.dll:0x11e2c60; guess: name (the class's m_DataMap)
// src: str "trigger_detect_explosion" / "CTriggerDetectExplosion"; info static server.dll:0x12bc020, schema binding server.dll:0x11e2070, data description map server.dll:0x11e2c60
IMPLEMENT_ENTITY_CLASS_INFO(CTriggerDetectExplosion, CBaseTrigger, "trigger_detect_explosion", "CTriggerDetectExplosion",
                            &SchemaClassBindingStorage<CTriggerDetectExplosion>::s_Binding, &g_CTriggerDetectExplosion_DataDescMap);
// src: server.dll:0x986a30 (695 B): getter; cache pointer server.dll:0x1288348, initialiser server.dll:0x087b10 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CTriggerDetectExplosion);
ENTITY_CLASS_GETTER(CTriggerDetectExplosion, CBaseTrigger)

extern datamap_t g_CFuncNavObstruction_DataDescMap; // src: server.dll:0x11ec2a8; guess: name (the class's m_DataMap)
// src: str "func_nav_avoidance_obstacle" / "CFuncNavObstruction"; info static server.dll:0x12bdf48, schema binding server.dll:0x11ec0c0, data description map server.dll:0x11ec2a8
IMPLEMENT_ENTITY_CLASS_INFO(CFuncNavObstruction, CBaseModelEntity, "func_nav_avoidance_obstacle", "CFuncNavObstruction",
                            &SchemaClassBindingStorage<CFuncNavObstruction>::s_Binding, &g_CFuncNavObstruction_DataDescMap);
// src: server.dll:0xa021f0 (695 B): getter; cache pointer server.dll:0x12890f8, initialiser server.dll:0x08de40 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CFuncNavObstruction);
ENTITY_CLASS_GETTER(CFuncNavObstruction, CBaseModelEntity)

extern datamap_t g_CInfoSpawnGroupLandmark_DataDescMap; // src: server.dll:0x11ec930; guess: name (the class's m_DataMap)
// src: str "info_spawngroup_landmark" / "CInfoSpawnGroupLandmark"; info static server.dll:0x12be1f0, schema binding server.dll:0x11ec850, data description map server.dll:0x11ec930
IMPLEMENT_ENTITY_CLASS_INFO(CInfoSpawnGroupLandmark, CPointEntity, "info_spawngroup_landmark", "CInfoSpawnGroupLandmark",
                            &SchemaClassBindingStorage<CInfoSpawnGroupLandmark>::s_Binding, &g_CInfoSpawnGroupLandmark_DataDescMap);
// src: server.dll:0xa6a820 (688 B): getter; cache pointer server.dll:0x1289678, initialiser server.dll:0x091b60 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CInfoSpawnGroupLandmark);
ENTITY_CLASS_GETTER(CInfoSpawnGroupLandmark, CBaseEntity)

extern datamap_t g_CDevtestHierarchy_DataDescMap; // src: server.dll:0x11ee3e0; guess: name (the class's m_DataMap)
// src: str "devtest_hierarchy" / "CDevtestHierarchy"; info static server.dll:0x12be378, schema binding server.dll:0x11ed690, data description map server.dll:0x11ee3e0
IMPLEMENT_ENTITY_CLASS_INFO(CDevtestHierarchy, CDynamicProp, "devtest_hierarchy", "CDevtestHierarchy",
                            &SchemaClassBindingStorage<CDevtestHierarchy>::s_Binding, &g_CDevtestHierarchy_DataDescMap);
// src: server.dll:0xa6e680 (695 B): getter; cache pointer server.dll:0x1289798, initialiser server.dll:0x091ea0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDevtestHierarchy);
ENTITY_CLASS_GETTER(CDevtestHierarchy, CBaseAnimating)

extern datamap_t g_CDevtestHierarchyChild_DataDescMap; // src: server.dll:0x11edab0; guess: name (the class's m_DataMap)
// src: str "devtest_hierarchy_child" / "CDevtestHierarchyChild"; info static server.dll:0x12be340, schema binding server.dll:0x11ed700, data description map server.dll:0x11edab0
IMPLEMENT_ENTITY_CLASS_INFO(CDevtestHierarchyChild, CDynamicProp, "devtest_hierarchy_child", "CDevtestHierarchyChild",
                            &SchemaClassBindingStorage<CDevtestHierarchyChild>::s_Binding, &g_CDevtestHierarchyChild_DataDescMap);
// src: server.dll:0xa6f2c0 (695 B): getter; cache pointer server.dll:0x1289828, initialiser server.dll:0x091ec0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDevtestHierarchyChild);
ENTITY_CLASS_GETTER(CDevtestHierarchyChild, CBaseAnimating)

} // namespace ServerEntityClassInit
