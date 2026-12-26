// src: str (client.dll entity class registrations whose class description chain reaches the C_BaseAnimating VScript
//      description: designer / class name strings per function, description strings "Animating models" /
//      "C_BaseAnimating" at client.dll:0xd87040 / 0xd08de0);
//      disasm client.dll:0x2ff350 (700 B), 0x306ea0 (841 B), 0x307240 (828 B), 0x2fb7c0 (697 B), 0x02a330 (21 B).
// Each registration is the shared-header pair (source2/entity_class_init.h): the class info (a function-local static
// of the class, shared by every getter that names the class as itself or as its base), the getter, which builds the
// CEntityClass once and takes the script description of the nearest scripted base, and the cache pointer with its
// dynamic initialiser. For all of these the scripted base is C_BaseAnimating, whose description has no bound
// functions; its builder (BEGIN_SCRIPTDESC below) has no out-of-line copy in the shipped module: the shipped code is
// that builder expanded in 38 functions, all writing the one pointer client.dll:0x1131ff8.
// Built as one /GL source (link-time code generation, canonical game flags).
#include "source2/entity_class_init.h"
#include "source2/vscript/ivscript.h"

class C_BaseModelEntity;
class C_BaseAnimating;

// src: str "Animating models"; base description getter client.dll:0x2fb400 (C_BaseModelEntity)
BEGIN_SCRIPTDESC(C_BaseAnimating, C_BaseModelEntity, "Animating models")
END_SCRIPTDESC()

namespace ClientEntityClassInit {
using namespace EntityClassInit;

// src: client.dll:0x0742e0 (class info getter of C_BaseAnimating, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(C_BaseAnimating);

// src: client.dll:0x2fbba0 (class info getter of C_BreakableProp, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(C_BreakableProp);

extern datamap_t g_C_PointHintUIButtonHighlightModel_DataMap; // src: client.dll:0x104fef0
extern datamap_t g_C_PointHintUIButtonHighlightModel_PredMap; // src: client.dll:0x1050300
// src: str "point_hint_ui_button_highlight_model" / "C_PointHintUIButtonHighlightModel"; static at client.dll:0x1131048
IMPLEMENT_ENTITY_CLASS_INFO(C_PointHintUIButtonHighlightModel, C_BaseAnimating, "point_hint_ui_button_highlight_model", "C_PointHintUIButtonHighlightModel",
                            &g_C_PointHintUIButtonHighlightModel_DataMap, &g_C_PointHintUIButtonHighlightModel_PredMap);

// src: client.dll:0x0816a0 (700 B) str "C_PointHintUIButtonHighlightModel"; cache pointer client.dll:0x1144228, initialiser client.dll:0x002bc0 (21 B)
DECLARE_ENTITY_CLASS(C_PointHintUIButtonHighlightModel);
IMPLEMENT_ENTITY_CLASS(C_PointHintUIButtonHighlightModel, C_BaseAnimating);

extern datamap_t g_C_PointHintUIHighlightModel_DataMap; // src: client.dll:0x104ff60
extern datamap_t g_C_PointHintUIHighlightModel_PredMap; // src: client.dll:0x1050210
// src: str "point_hint_ui_highlight_model" / "C_PointHintUIHighlightModel"; static at client.dll:0x1130ee8
IMPLEMENT_ENTITY_CLASS_INFO(C_PointHintUIHighlightModel, C_BaseAnimating, "point_hint_ui_highlight_model", "C_PointHintUIHighlightModel",
                            &g_C_PointHintUIHighlightModel_DataMap, &g_C_PointHintUIHighlightModel_PredMap);

// src: client.dll:0x081980 (700 B) str "C_PointHintUIHighlightModel"; cache pointer client.dll:0x11442b8, initialiser client.dll:0x002c10 (21 B)
DECLARE_ENTITY_CLASS(C_PointHintUIHighlightModel);
IMPLEMENT_ENTITY_CLASS(C_PointHintUIHighlightModel, C_BaseAnimating);

extern datamap_t g_C_ViewmodelWeapon_DataMap; // src: client.dll:0x105fb10
extern datamap_t g_C_ViewmodelWeapon_PredMap; // src: client.dll:0x1062928
// src: str nullptr / "C_ViewmodelWeapon"; static at client.dll:0x1183c50
IMPLEMENT_ENTITY_CLASS_INFO(C_ViewmodelWeapon, C_BaseAnimating, nullptr, "C_ViewmodelWeapon",
                            &g_C_ViewmodelWeapon_DataMap, &g_C_ViewmodelWeapon_PredMap);

// src: client.dll:0x2985a0 (697 B) str "C_ViewmodelWeapon"; cache pointer client.dll:0x114be28, initialiser client.dll:0x025c60 (21 B)
DECLARE_ENTITY_CLASS(C_ViewmodelWeapon);
IMPLEMENT_ENTITY_CLASS(C_ViewmodelWeapon, C_BaseAnimating);

extern datamap_t g_C_BaseAnimatingOverlay_DataMap; // src: client.dll:0x106a150
extern datamap_t g_C_BaseAnimatingOverlay_PredMap; // src: client.dll:0x107d1d0
// src: str "baseanimating_overlay" / "C_BaseAnimatingOverlay"; static at client.dll:0x1183c88
IMPLEMENT_ENTITY_CLASS_INFO(C_BaseAnimatingOverlay, C_BaseAnimating, "baseanimating_overlay", "C_BaseAnimatingOverlay",
                            &g_C_BaseAnimatingOverlay_DataMap, &g_C_BaseAnimatingOverlay_PredMap);

extern datamap_t g_C_BaseViewModel_DataMap; // src: client.dll:0x105fa30
extern datamap_t g_C_BaseViewModel_PredMap; // src: client.dll:0x1090838
// src: str "viewmodel" / "C_BaseViewModel"; static at client.dll:0x1183aa0
IMPLEMENT_ENTITY_CLASS_INFO(C_BaseViewModel, C_BaseAnimatingOverlay, "viewmodel", "C_BaseViewModel",
                            &g_C_BaseViewModel_DataMap, &g_C_BaseViewModel_PredMap);

// src: client.dll:0x298870 (841 B) str "C_BaseViewModel"; cache pointer client.dll:0x114beb8, initialiser client.dll:0x025cb0 (21 B)
DECLARE_ENTITY_CLASS(C_BaseViewModel);
IMPLEMENT_ENTITY_CLASS(C_BaseViewModel, C_BaseAnimating);

extern datamap_t g_C_BaseCombatWeapon_DataMap; // src: client.dll:0x105faa0
extern datamap_t g_C_BaseCombatWeapon_PredMap; // src: client.dll:0x1090870
// src: str nullptr / "C_BaseCombatWeapon"; static at client.dll:0x1183af0
IMPLEMENT_ENTITY_CLASS_INFO(C_BaseCombatWeapon, C_BaseAnimating, nullptr, "C_BaseCombatWeapon",
                            &g_C_BaseCombatWeapon_DataMap, &g_C_BaseCombatWeapon_PredMap);

// src: client.dll:0x298bc0 (697 B) str "C_BaseCombatWeapon"; cache pointer client.dll:0x114bd98, initialiser client.dll:0x025c40 (21 B)
DECLARE_ENTITY_CLASS(C_BaseCombatWeapon);
IMPLEMENT_ENTITY_CLASS(C_BaseCombatWeapon, C_BaseAnimating);

extern datamap_t g_CBaseProp_DataMap; // src: client.dll:0x1065410
extern datamap_t g_CBaseProp_PredMap; // src: client.dll:0x107ce10
// src: str nullptr / "CBaseProp"; static at client.dll:0x1185588
IMPLEMENT_ENTITY_CLASS_INFO(CBaseProp, C_BaseAnimating, nullptr, "CBaseProp",
                            &g_CBaseProp_DataMap, &g_CBaseProp_PredMap);

// src: client.dll:0x2fb7c0 (697 B) str "CBaseProp"; cache pointer client.dll:0x114d728, initialiser client.dll:0x029600 (21 B)
DECLARE_ENTITY_CLASS(CBaseProp);
IMPLEMENT_ENTITY_CLASS(CBaseProp, C_BaseAnimating);

extern datamap_t g_C_ClientRagdoll_DataMap; // src: client.dll:0x1065790
extern datamap_t g_C_ClientRagdoll_PredMap; // src: client.dll:0x1092268
// src: str "client_ragdoll" / "C_ClientRagdoll"; static at client.dll:0x11845b8
IMPLEMENT_ENTITY_CLASS_INFO(C_ClientRagdoll, C_BaseAnimating, "client_ragdoll", "C_ClientRagdoll",
                            &g_C_ClientRagdoll_DataMap, &g_C_ClientRagdoll_PredMap);

// src: client.dll:0x2ff350 (700 B) str "C_ClientRagdoll"; cache pointer client.dll:0x114e338, initialiser client.dll:0x02a330 (21 B)
DECLARE_ENTITY_CLASS(C_ClientRagdoll);
IMPLEMENT_ENTITY_CLASS(C_ClientRagdoll, C_BaseAnimating);

extern datamap_t g_C_CombatWeaponClone_DataMap; // src: client.dll:0x1065870
extern datamap_t g_C_CombatWeaponClone_PredMap; // src: client.dll:0x1092230
// src: str "combat_weapon_clone" / "C_CombatWeaponClone"; static at client.dll:0x1184310
IMPLEMENT_ENTITY_CLASS_INFO(C_CombatWeaponClone, C_BaseAnimating, "combat_weapon_clone", "C_CombatWeaponClone",
                            &g_C_CombatWeaponClone_DataMap, &g_C_CombatWeaponClone_PredMap);

// src: client.dll:0x2ff850 (700 B) str "C_CombatWeaponClone"; cache pointer client.dll:0x114e588, initialiser client.dll:0x02a5d0 (21 B)
DECLARE_ENTITY_CLASS(C_CombatWeaponClone);
IMPLEMENT_ENTITY_CLASS(C_CombatWeaponClone, C_BaseAnimating);

extern datamap_t g_C_PhysicsProp_DataMap; // src: client.dll:0x106cf20
extern datamap_t g_C_PhysicsProp_PredMap; // src: client.dll:0x1092348
// src: str nullptr / "C_PhysicsProp"; static at client.dll:0x1187148
IMPLEMENT_ENTITY_CLASS_INFO(C_PhysicsProp, C_BreakableProp, nullptr, "C_PhysicsProp",
                            &g_C_PhysicsProp_DataMap, &g_C_PhysicsProp_PredMap);

// src: client.dll:0x305e10 (697 B) str "C_PhysicsProp"; cache pointer client.dll:0x114fe38, initialiser client.dll:0x02b7b0 (21 B)
DECLARE_ENTITY_CLASS(C_PhysicsProp);
IMPLEMENT_ENTITY_CLASS(C_PhysicsProp, C_BaseAnimating);

extern datamap_t g_C_DynamicProp_DataMap; // src: client.dll:0x1070620
extern datamap_t g_C_DynamicProp_PredMap; // src: client.dll:0x107fb70
// src: str "prop_dynamic" / "C_DynamicProp"; static at client.dll:0x1186d70
IMPLEMENT_ENTITY_CLASS_INFO(C_DynamicProp, C_BreakableProp, "prop_dynamic", "C_DynamicProp",
                            &g_C_DynamicProp_DataMap, &g_C_DynamicProp_PredMap);

extern datamap_t g_C_DynamicPropClientside_DataMap; // src: client.dll:0x106d0e0
extern datamap_t g_C_DynamicPropClientside_PredMap; // src: client.dll:0x1092310
// src: str "prop_dynamic_clientside" / "C_DynamicPropClientside"; static at client.dll:0x1186bd8
IMPLEMENT_ENTITY_CLASS_INFO(C_DynamicPropClientside, C_DynamicProp, "prop_dynamic_clientside", "C_DynamicPropClientside",
                            &g_C_DynamicPropClientside_DataMap, &g_C_DynamicPropClientside_PredMap);

// src: client.dll:0x306ea0 (841 B) str "C_DynamicPropClientside"; cache pointer client.dll:0x1150088, initialiser client.dll:0x02bd10 (21 B)
DECLARE_ENTITY_CLASS(C_DynamicPropClientside);
IMPLEMENT_ENTITY_CLASS(C_DynamicPropClientside, C_BaseAnimating);

extern datamap_t g_C_BasePropDoor_DataMap; // src: client.dll:0x106d070
extern datamap_t g_C_BasePropDoor_PredMap; // src: client.dll:0x106b330
// src: str nullptr / "C_BasePropDoor"; static at client.dll:0x1186c18
IMPLEMENT_ENTITY_CLASS_INFO(C_BasePropDoor, C_DynamicProp, nullptr, "C_BasePropDoor",
                            &g_C_BasePropDoor_DataMap, &g_C_BasePropDoor_PredMap);

// src: client.dll:0x307240 (828 B) str "C_BasePropDoor"; cache pointer client.dll:0x1150118, initialiser client.dll:0x02bd30 (21 B)
DECLARE_ENTITY_CLASS(C_BasePropDoor);
IMPLEMENT_ENTITY_CLASS(C_BasePropDoor, C_BaseAnimating);

// src: client.dll:0x30daa0 (700 B) str "C_DynamicProp"; cache pointer client.dll:0x1150bd8, initialiser client.dll:0x02c680 (21 B)
DECLARE_ENTITY_CLASS(C_DynamicProp);
IMPLEMENT_ENTITY_CLASS(C_DynamicProp, C_BaseAnimating);

extern datamap_t g_C_DynamicPropAlias_dynamic_prop_DataMap; // src: client.dll:0x106d4d0
extern datamap_t g_C_DynamicPropAlias_dynamic_prop_PredMap; // src: client.dll:0x106fe70
// src: str "dynamic_prop" / "C_DynamicPropAlias_dynamic_prop"; static at client.dll:0x11897a8
IMPLEMENT_ENTITY_CLASS_INFO(C_DynamicPropAlias_dynamic_prop, C_DynamicProp, "dynamic_prop", "C_DynamicPropAlias_dynamic_prop",
                            &g_C_DynamicPropAlias_dynamic_prop_DataMap, &g_C_DynamicPropAlias_dynamic_prop_PredMap);

// src: client.dll:0x30dd60 (841 B) str "C_DynamicPropAlias_dynamic_prop"; cache pointer client.dll:0x1150c68, initialiser client.dll:0x02c6a0 (21 B)
DECLARE_ENTITY_CLASS(C_DynamicPropAlias_dynamic_prop);
IMPLEMENT_ENTITY_CLASS(C_DynamicPropAlias_dynamic_prop, C_BaseAnimating);

extern datamap_t g_C_DynamicPropAlias_prop_dynamic_override_DataMap; // src: client.dll:0x106d460
extern datamap_t g_C_DynamicPropAlias_prop_dynamic_override_PredMap; // src: client.dll:0x106fea8
// src: str "prop_dynamic_override" / "C_DynamicPropAlias_prop_dynamic_override"; static at client.dll:0x11897e8
IMPLEMENT_ENTITY_CLASS_INFO(C_DynamicPropAlias_prop_dynamic_override, C_DynamicProp, "prop_dynamic_override", "C_DynamicPropAlias_prop_dynamic_override",
                            &g_C_DynamicPropAlias_prop_dynamic_override_DataMap, &g_C_DynamicPropAlias_prop_dynamic_override_PredMap);

// src: client.dll:0x30e0c0 (841 B) str "C_DynamicPropAlias_prop_dynamic_override"; cache pointer client.dll:0x1150cf8, initialiser client.dll:0x02c710 (21 B)
DECLARE_ENTITY_CLASS(C_DynamicPropAlias_prop_dynamic_override);
IMPLEMENT_ENTITY_CLASS(C_DynamicPropAlias_prop_dynamic_override, C_BaseAnimating);

extern datamap_t g_C_PhysPropClientside_DataMap; // src: client.dll:0x106d770
extern datamap_t g_C_PhysPropClientside_PredMap; // src: client.dll:0x1097730
// src: str "prop_physics" / "C_PhysPropClientside"; static at client.dll:0x1188d78
IMPLEMENT_ENTITY_CLASS_INFO(C_PhysPropClientside, C_BreakableProp, "prop_physics", "C_PhysPropClientside",
                            &g_C_PhysPropClientside_DataMap, &g_C_PhysPropClientside_PredMap);

// src: client.dll:0x3101b0 (700 B) str "C_PhysPropClientside"; cache pointer client.dll:0x1151688, initialiser client.dll:0x02cee0 (21 B)
DECLARE_ENTITY_CLASS(C_PhysPropClientside);
IMPLEMENT_ENTITY_CLASS(C_PhysPropClientside, C_BaseAnimating);

extern datamap_t g_C_ServerRagdoll_DataMap; // src: client.dll:0x106d7e0
extern datamap_t g_C_ServerRagdoll_PredMap; // src: client.dll:0x106e570
// src: str "prop_ragdoll" / "C_ServerRagdoll"; static at client.dll:0x1188c20
IMPLEMENT_ENTITY_CLASS_INFO(C_ServerRagdoll, C_BaseAnimating, "prop_ragdoll", "C_ServerRagdoll",
                            &g_C_ServerRagdoll_DataMap, &g_C_ServerRagdoll_PredMap);

// src: client.dll:0x310820 (700 B) str "C_ServerRagdoll"; cache pointer client.dll:0x1151690, initialiser client.dll:0x02cf00 (21 B)
DECLARE_ENTITY_CLASS(C_ServerRagdoll);
IMPLEMENT_ENTITY_CLASS(C_ServerRagdoll, C_BaseAnimating);

extern datamap_t g_C_LocalTempEntity_DataMap; // src: client.dll:0x106d850
extern datamap_t g_C_LocalTempEntity_PredMap; // src: client.dll:0x106d960
// src: str "local_temp_entity" / "C_LocalTempEntity"; static at client.dll:0x11889f8
IMPLEMENT_ENTITY_CLASS_INFO(C_LocalTempEntity, C_BaseAnimating, "local_temp_entity", "C_LocalTempEntity",
                            &g_C_LocalTempEntity_DataMap, &g_C_LocalTempEntity_PredMap);

// src: client.dll:0x311810 (700 B) str "C_LocalTempEntity"; cache pointer client.dll:0x1151700, initialiser client.dll:0x02d2a0 (21 B)
DECLARE_ENTITY_CLASS(C_LocalTempEntity);
IMPLEMENT_ENTITY_CLASS(C_LocalTempEntity, C_BaseAnimating);

extern datamap_t g_C_DAC_Banner_DataMap; // src: client.dll:0x107d160
extern datamap_t g_C_DAC_Banner_PredMap; // src: client.dll:0x1076c18
// src: str "dac_banner" / "C_DAC_Banner"; static at client.dll:0x118c648
IMPLEMENT_ENTITY_CLASS_INFO(C_DAC_Banner, C_DynamicProp, "dac_banner", "C_DAC_Banner",
                            &g_C_DAC_Banner_DataMap, &g_C_DAC_Banner_PredMap);

// src: client.dll:0x607eb0 (841 B) str "C_DAC_Banner"; cache pointer client.dll:0x11521d8, initialiser client.dll:0x0312b0 (21 B)
DECLARE_ENTITY_CLASS(C_DAC_Banner);
IMPLEMENT_ENTITY_CLASS(C_DAC_Banner, C_BaseAnimating);

extern datamap_t g_C_DACBoardBuddy_DataMap; // src: client.dll:0x107f310
extern datamap_t g_C_DACBoardBuddy_PredMap; // src: client.dll:0x107d278
// src: str "dac_board_Buddy" / "C_DACBoardBuddy"; static at client.dll:0x118c470
IMPLEMENT_ENTITY_CLASS_INFO(C_DACBoardBuddy, C_DynamicProp, "dac_board_Buddy", "C_DACBoardBuddy",
                            &g_C_DACBoardBuddy_DataMap, &g_C_DACBoardBuddy_PredMap);

// src: client.dll:0x60a7d0 (841 B) str "C_DACBoardBuddy"; cache pointer client.dll:0x11522f8, initialiser client.dll:0x0314d0 (21 B)
DECLARE_ENTITY_CLASS(C_DACBoardBuddy);
IMPLEMENT_ENTITY_CLASS(C_DACBoardBuddy, C_BaseAnimating);

extern datamap_t g_C_DAC_ChallengeMapChallenge_DataMap; // src: client.dll:0x107d2b0
extern datamap_t g_C_DAC_ChallengeMapChallenge_PredMap; // src: client.dll:0x107f248
// src: str "dac_challenge_map_challenge" / "C_DAC_ChallengeMapChallenge"; static at client.dll:0x118d1d0
IMPLEMENT_ENTITY_CLASS_INFO(C_DAC_ChallengeMapChallenge, C_DynamicProp, "dac_challenge_map_challenge", "C_DAC_ChallengeMapChallenge",
                            &g_C_DAC_ChallengeMapChallenge_DataMap, &g_C_DAC_ChallengeMapChallenge_PredMap);

// src: client.dll:0x61a020 (841 B) str "C_DAC_ChallengeMapChallenge"; cache pointer client.dll:0x1152418, initialiser client.dll:0x031900 (21 B)
DECLARE_ENTITY_CLASS(C_DAC_ChallengeMapChallenge);
IMPLEMENT_ENTITY_CLASS(C_DAC_ChallengeMapChallenge, C_BaseAnimating);

extern datamap_t g_C_DAC_ChallengeMapClaim_DataMap; // src: client.dll:0x107d390
extern datamap_t g_C_DAC_ChallengeMapClaim_PredMap; // src: client.dll:0x107ee40
// src: str "dac_challenge_map_claim" / "C_DAC_ChallengeMapClaim"; static at client.dll:0x118d158
IMPLEMENT_ENTITY_CLASS_INFO(C_DAC_ChallengeMapClaim, C_DynamicProp, "dac_challenge_map_claim", "C_DAC_ChallengeMapClaim",
                            &g_C_DAC_ChallengeMapClaim_DataMap, &g_C_DAC_ChallengeMapClaim_PredMap);

// src: client.dll:0x61b9e0 (841 B) str "C_DAC_ChallengeMapClaim"; cache pointer client.dll:0x1152538, initialiser client.dll:0x031ba0 (21 B)
DECLARE_ENTITY_CLASS(C_DAC_ChallengeMapClaim);
IMPLEMENT_ENTITY_CLASS(C_DAC_ChallengeMapClaim, C_BaseAnimating);

extern datamap_t g_C_DACMapProp_DataMap; // src: client.dll:0x107d320
extern datamap_t g_C_DACMapProp_PredMap; // src: client.dll:0x107eb78
// src: str "info_dac_map_prop" / "C_DACMapProp"; static at client.dll:0x118d190
IMPLEMENT_ENTITY_CLASS_INFO(C_DACMapProp, C_DynamicProp, "info_dac_map_prop", "C_DACMapProp",
                            &g_C_DACMapProp_DataMap, &g_C_DACMapProp_PredMap);

// src: client.dll:0x61bef0 (841 B) str "C_DACMapProp"; cache pointer client.dll:0x1152658, initialiser client.dll:0x032060 (21 B)
DECLARE_ENTITY_CLASS(C_DACMapProp);
IMPLEMENT_ENTITY_CLASS(C_DACMapProp, C_BaseAnimating);

extern datamap_t g_C_DAC_NPC_DataMap; // src: client.dll:0x107d470
extern datamap_t g_C_DAC_NPC_PredMap; // src: client.dll:0x107e068
// src: str "dac_npc" / "C_DAC_NPC"; static at client.dll:0x118ce18
IMPLEMENT_ENTITY_CLASS_INFO(C_DAC_NPC, C_BaseAnimatingOverlay, "dac_npc", "C_DAC_NPC",
                            &g_C_DAC_NPC_DataMap, &g_C_DAC_NPC_PredMap);

// src: client.dll:0x61c4f0 (841 B) str "C_DAC_NPC"; cache pointer client.dll:0x11526e8, initialiser client.dll:0x032300 (21 B)
DECLARE_ENTITY_CLASS(C_DAC_NPC);
IMPLEMENT_ENTITY_CLASS(C_DAC_NPC, C_BaseAnimating);

extern datamap_t g_C_DAC_Reward_Preview_DataMap; // src: client.dll:0x107d5c0
extern datamap_t g_C_DAC_Reward_Preview_PredMap; // src: client.dll:0x107dfb0
// src: str "dac_reward_preview" / "C_DAC_Reward_Preview"; static at client.dll:0x118cb78
IMPLEMENT_ENTITY_CLASS_INFO(C_DAC_Reward_Preview, C_BaseAnimating, "dac_reward_preview", "C_DAC_Reward_Preview",
                            &g_C_DAC_Reward_Preview_DataMap, &g_C_DAC_Reward_Preview_PredMap);

// src: client.dll:0x62d5e0 (700 B) str "C_DAC_Reward_Preview"; cache pointer client.dll:0x1152778, initialiser client.dll:0x032370 (21 B)
DECLARE_ENTITY_CLASS(C_DAC_Reward_Preview);
IMPLEMENT_ENTITY_CLASS(C_DAC_Reward_Preview, C_BaseAnimating);

extern datamap_t g_C_BaseVRHandAttachment_DataMap; // src: client.dll:0x1090520
extern datamap_t g_C_BaseVRHandAttachment_PredMap; // src: client.dll:0x1090428
// src: str "base_vr_hand_attachment" / "C_BaseVRHandAttachment"; static at client.dll:0x118dfa8
IMPLEMENT_ENTITY_CLASS_INFO(C_BaseVRHandAttachment, C_BaseAnimating, "base_vr_hand_attachment", "C_BaseVRHandAttachment",
                            &g_C_BaseVRHandAttachment_DataMap, &g_C_BaseVRHandAttachment_PredMap);

// src: client.dll:0x7a36f0 (700 B) str "C_BaseVRHandAttachment"; cache pointer client.dll:0x1156f28, initialiser client.dll:0x03f1d0 (21 B)
DECLARE_ENTITY_CLASS(C_BaseVRHandAttachment);
IMPLEMENT_ENTITY_CLASS(C_BaseVRHandAttachment, C_BaseAnimating);

extern datamap_t g_C_PropVRTrackedObject_DataMap; // src: client.dll:0x109a040
extern datamap_t g_C_PropVRTrackedObject_PredMap; // src: client.dll:0x109c590
// src: str "prop_vr_tracked_object" / "C_PropVRTrackedObject"; static at client.dll:0x118f098
IMPLEMENT_ENTITY_CLASS_INFO(C_PropVRTrackedObject, C_BaseAnimating, "prop_vr_tracked_object", "C_PropVRTrackedObject",
                            &g_C_PropVRTrackedObject_DataMap, &g_C_PropVRTrackedObject_PredMap);

// src: client.dll:0x885f20 (700 B) str "C_PropVRTrackedObject"; cache pointer client.dll:0x115dba8, initialiser client.dll:0x054500 (21 B)
DECLARE_ENTITY_CLASS(C_PropVRTrackedObject);
IMPLEMENT_ENTITY_CLASS(C_PropVRTrackedObject, C_BaseAnimating);

extern datamap_t g_C_PropHMDAvatar_DataMap; // src: client.dll:0x1099f60
extern datamap_t g_C_PropHMDAvatar_PredMap; // src: client.dll:0x109e5a0
// src: str "prop_hmd_avatar" / "C_PropHMDAvatar"; static at client.dll:0x118f1f8
IMPLEMENT_ENTITY_CLASS_INFO(C_PropHMDAvatar, C_PropVRTrackedObject, "prop_hmd_avatar", "C_PropHMDAvatar",
                            &g_C_PropHMDAvatar_DataMap, &g_C_PropHMDAvatar_PredMap);

// src: client.dll:0x8861f0 (841 B) str "C_PropHMDAvatar"; cache pointer client.dll:0x115da88, initialiser client.dll:0x053d10 (21 B)
DECLARE_ENTITY_CLASS(C_PropHMDAvatar);
IMPLEMENT_ENTITY_CLASS(C_PropHMDAvatar, C_BaseAnimating);

extern datamap_t g_C_PropVRHand_DataMap; // src: client.dll:0x1099fd0
extern datamap_t g_C_PropVRHand_PredMap; // src: client.dll:0x109d0f8
// src: str "prop_vr_hand" / "C_PropVRHand"; static at client.dll:0x118ef40
IMPLEMENT_ENTITY_CLASS_INFO(C_PropVRHand, C_PropVRTrackedObject, "prop_vr_hand", "C_PropVRHand",
                            &g_C_PropVRHand_DataMap, &g_C_PropVRHand_PredMap);

// src: client.dll:0x886560 (841 B) str "C_PropVRHand"; cache pointer client.dll:0x115db18, initialiser client.dll:0x054380 (21 B)
DECLARE_ENTITY_CLASS(C_PropVRHand);
IMPLEMENT_ENTITY_CLASS(C_PropVRHand, C_BaseAnimating);

extern datamap_t g_C_ServerRagdollAttached_DataMap; // src: client.dll:0x109a0b0
extern datamap_t g_C_ServerRagdollAttached_PredMap; // src: client.dll:0x109aee0
// src: str nullptr / "C_ServerRagdollAttached"; static at client.dll:0x118eef8
IMPLEMENT_ENTITY_CLASS_INFO(C_ServerRagdollAttached, C_ServerRagdoll, nullptr, "C_ServerRagdollAttached",
                            &g_C_ServerRagdollAttached_DataMap, &g_C_ServerRagdollAttached_PredMap);

// src: client.dll:0x893400 (828 B) str "C_ServerRagdollAttached"; cache pointer client.dll:0x115f0d8, initialiser client.dll:0x0551a0 (21 B)
DECLARE_ENTITY_CLASS(C_ServerRagdollAttached);
IMPLEMENT_ENTITY_CLASS(C_ServerRagdollAttached, C_BaseAnimating);

extern datamap_t g_C_VRHandModelOverride_DataMap; // src: client.dll:0x10a24c0
extern datamap_t g_C_VRHandModelOverride_PredMap; // src: client.dll:0x10a2540
// src: str "vr_hand_model_override" / "C_VRHandModelOverride"; static at client.dll:0x118f590
IMPLEMENT_ENTITY_CLASS_INFO(C_VRHandModelOverride, C_BaseVRHandAttachment, "vr_hand_model_override", "C_VRHandModelOverride",
                            &g_C_VRHandModelOverride_DataMap, &g_C_VRHandModelOverride_PredMap);

// src: client.dll:0x8ade00 (841 B) str "C_VRHandModelOverride"; cache pointer client.dll:0x115f6a8, initialiser client.dll:0x059450 (21 B)
DECLARE_ENTITY_CLASS(C_VRHandModelOverride);
IMPLEMENT_ENTITY_CLASS(C_VRHandModelOverride, C_BaseAnimating);

extern datamap_t g_C_DevtestHierarchy_DataMap; // src: client.dll:0x10a6370
extern datamap_t g_C_DevtestHierarchy_PredMap; // src: client.dll:0x10a6750
// src: str "devtest_hierarchy" / "C_DevtestHierarchy"; static at client.dll:0x1190608
IMPLEMENT_ENTITY_CLASS_INFO(C_DevtestHierarchy, C_DynamicProp, "devtest_hierarchy", "C_DevtestHierarchy",
                            &g_C_DevtestHierarchy_DataMap, &g_C_DevtestHierarchy_PredMap);

// src: client.dll:0x97e4c0 (841 B) str "C_DevtestHierarchy"; cache pointer client.dll:0x1161c18, initialiser client.dll:0x062260 (21 B)
DECLARE_ENTITY_CLASS(C_DevtestHierarchy);
IMPLEMENT_ENTITY_CLASS(C_DevtestHierarchy, C_BaseAnimating);

extern datamap_t g_C_DevtestHierarchyChild_DataMap; // src: client.dll:0x10a6300
extern datamap_t g_C_DevtestHierarchyChild_PredMap; // src: client.dll:0x10a6450
// src: str "devtest_hierarchy_child" / "C_DevtestHierarchyChild"; static at client.dll:0x1190598
IMPLEMENT_ENTITY_CLASS_INFO(C_DevtestHierarchyChild, C_DynamicProp, "devtest_hierarchy_child", "C_DevtestHierarchyChild",
                            &g_C_DevtestHierarchyChild_DataMap, &g_C_DevtestHierarchyChild_PredMap);

// src: client.dll:0x97f190 (841 B) str "C_DevtestHierarchyChild"; cache pointer client.dll:0x1161ca8, initialiser client.dll:0x062280 (21 B)
DECLARE_ENTITY_CLASS(C_DevtestHierarchyChild);
IMPLEMENT_ENTITY_CLASS(C_DevtestHierarchyChild, C_BaseAnimating);

extern datamap_t g_C_DevtestHierarchy2_DataMap; // src: client.dll:0x10a63e0
extern datamap_t g_C_DevtestHierarchy2_PredMap; // src: client.dll:0x10a64a8
// src: str "devtest_hierarchy2" / "C_DevtestHierarchy2"; static at client.dll:0x11905d0
IMPLEMENT_ENTITY_CLASS_INFO(C_DevtestHierarchy2, C_BaseAnimating, "devtest_hierarchy2", "C_DevtestHierarchy2",
                            &g_C_DevtestHierarchy2_DataMap, &g_C_DevtestHierarchy2_PredMap);

// src: client.dll:0x9815f0 (700 B) str "C_DevtestHierarchy2"; cache pointer client.dll:0x1161d38, initialiser client.dll:0x0622d0 (21 B)
DECLARE_ENTITY_CLASS(C_DevtestHierarchy2);
IMPLEMENT_ENTITY_CLASS(C_DevtestHierarchy2, C_BaseAnimating);

} // namespace ClientEntityClassInit
