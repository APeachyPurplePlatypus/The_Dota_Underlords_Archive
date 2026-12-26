// src: str (class name strings of the class info getters that these server.dll initialisers call; each comment names both).
// Entity class registrations (source2/entity_class_init.h) whose class info getter is out of line in the shipped module: the
// getter of the class is expanded in its cache pointer's initialiser.
// Recipe: game area, 14.29.30148 valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/entity_class_init.h"

class CBaseEntity;
class CBaseFlex;
class CBaseModelEntity;
class CBaseTrigger;
class CBaseAnimating;
class CMarkupVolumeTagged;
class CSceneEntity;

namespace ServerEntityClassInit {

using namespace EntityClassInit;

DECLARE_ENTITY_CLASS_INFO(CBaseClientUIEntity); // server.dll:0x9bde0
DECLARE_ENTITY_CLASS(CBaseClientUIEntity);
IMPLEMENT_ENTITY_CLASS(CBaseClientUIEntity, CBaseModelEntity); // server.dll:0x1360

DECLARE_ENTITY_CLASS_INFO(CDAC_Ability_Underlord); // server.dll:0xb4ea0
DECLARE_ENTITY_CLASS(CDAC_Ability_Underlord);
IMPLEMENT_ENTITY_CLASS(CDAC_Ability_Underlord, CBaseEntity); // server.dll:0x2a20

DECLARE_ENTITY_CLASS_INFO(CDAC_Item); // server.dll:0xb66c0
DECLARE_ENTITY_CLASS(CDAC_Item);
IMPLEMENT_ENTITY_CLASS(CDAC_Item, CBaseEntity); // server.dll:0x2c60

DECLARE_ENTITY_CLASS_INFO(CDAC_Ability_NaturesProphet_WrathOfNature); // server.dll:0xfd4c0
DECLARE_ENTITY_CLASS(CDAC_Ability_NaturesProphet_WrathOfNature);
IMPLEMENT_ENTITY_CLASS(CDAC_Ability_NaturesProphet_WrathOfNature, CBaseEntity); // server.dll:0x11470

DECLARE_ENTITY_CLASS_INFO(CDAC_Ability_Lich_ChainFrost); // server.dll:0xfeac0
DECLARE_ENTITY_CLASS(CDAC_Ability_Lich_ChainFrost);
IMPLEMENT_ENTITY_CLASS(CDAC_Ability_Lich_ChainFrost, CBaseEntity); // server.dll:0x11660

DECLARE_ENTITY_CLASS_INFO(CBeam); // server.dll:0x3dbec0
DECLARE_ENTITY_CLASS(CBeam);
IMPLEMENT_ENTITY_CLASS(CBeam, CBaseModelEntity); // server.dll:0x55790

DECLARE_ENTITY_CLASS_INFO(CSprite); // server.dll:0x3e0f90
DECLARE_ENTITY_CLASS(CSprite);
IMPLEMENT_ENTITY_CLASS(CSprite, CBaseModelEntity); // server.dll:0x55ea0

DECLARE_ENTITY_CLASS_INFO(CServerOnlyPointEntity); // server.dll:0x4357d0
DECLARE_ENTITY_CLASS(CServerOnlyPointEntity);
IMPLEMENT_ENTITY_CLASS(CServerOnlyPointEntity, CBaseEntity); // server.dll:0x58c90

DECLARE_ENTITY_CLASS_INFO(CLogicalEntity); // server.dll:0x3d5cb0
DECLARE_ENTITY_CLASS(CLogicalEntity);
IMPLEMENT_ENTITY_CLASS(CLogicalEntity, CBaseEntity); // server.dll:0x58e50

DECLARE_ENTITY_CLASS_INFO(CBaseFlex); // server.dll:0xc6d80
DECLARE_ENTITY_CLASS(CBaseFlex);
IMPLEMENT_ENTITY_CLASS(CBaseFlex, CBaseFlex); // server.dll:0x59010

DECLARE_ENTITY_CLASS_INFO(CServerOnlyModelEntity); // server.dll:0x434d30
DECLARE_ENTITY_CLASS(CServerOnlyModelEntity);
IMPLEMENT_ENTITY_CLASS(CServerOnlyModelEntity, CBaseModelEntity); // server.dll:0x591f0

DECLARE_ENTITY_CLASS_INFO(CBaseToggle); // server.dll:0x3c7190
DECLARE_ENTITY_CLASS(CBaseToggle);
IMPLEMENT_ENTITY_CLASS(CBaseToggle, CBaseModelEntity); // server.dll:0x59a90

DECLARE_ENTITY_CLASS_INFO(CBreakableProp); // server.dll:0x431070
DECLARE_ENTITY_CLASS(CBreakableProp);
IMPLEMENT_ENTITY_CLASS(CBreakableProp, CBaseAnimating); // server.dll:0x59c50

DECLARE_ENTITY_CLASS_INFO(CGenericFlexCycler); // server.dll:0x43bb00
DECLARE_ENTITY_CLASS(CGenericFlexCycler);
IMPLEMENT_ENTITY_CLASS(CGenericFlexCycler, CBaseFlex); // server.dll:0x5ac10

DECLARE_ENTITY_CLASS_INFO(CFuncAreaPortalBase); // server.dll:0x43be60
DECLARE_ENTITY_CLASS(CFuncAreaPortalBase);
IMPLEMENT_ENTITY_CLASS(CFuncAreaPortalBase, CBaseModelEntity); // server.dll:0x5add0

DECLARE_ENTITY_CLASS_INFO(CBreakable); // server.dll:0x43c100
DECLARE_ENTITY_CLASS(CBreakable);
IMPLEMENT_ENTITY_CLASS(CBreakable, CBaseModelEntity); // server.dll:0x5b1e0

DECLARE_ENTITY_CLASS_INFO(CLight); // server.dll:0x43f720
DECLARE_ENTITY_CLASS(CLight);
IMPLEMENT_ENTITY_CLASS(CLight, CBaseEntity); // server.dll:0x5b6c0

DECLARE_ENTITY_CLASS_INFO(CMarkupVolume); // server.dll:0x43fd90
DECLARE_ENTITY_CLASS(CMarkupVolume);
IMPLEMENT_ENTITY_CLASS(CMarkupVolume, CBaseModelEntity); // server.dll:0x5bd20

DECLARE_ENTITY_CLASS_INFO(CMarkupVolumeWithRef); // server.dll:0x43fee0
DECLARE_ENTITY_CLASS(CMarkupVolumeWithRef);
IMPLEMENT_ENTITY_CLASS(CMarkupVolumeWithRef, CMarkupVolumeTagged); // server.dll:0x5c130

DECLARE_ENTITY_CLASS_INFO(CFuncBrush); // server.dll:0x4407a0
DECLARE_ENTITY_CLASS(CFuncBrush);
IMPLEMENT_ENTITY_CLASS(CFuncBrush, CBaseModelEntity); // server.dll:0x5c2f0

DECLARE_ENTITY_CLASS_INFO(CRopeKeyframe); // server.dll:0x4462e0
DECLARE_ENTITY_CLASS(CRopeKeyframe);
IMPLEMENT_ENTITY_CLASS(CRopeKeyframe, CBaseModelEntity); // server.dll:0x5d8e0

DECLARE_ENTITY_CLASS_INFO(CEnvSoundscape); // server.dll:0x447190
DECLARE_ENTITY_CLASS(CEnvSoundscape);
IMPLEMENT_ENTITY_CLASS(CEnvSoundscape, CBaseEntity); // server.dll:0x5df60

DECLARE_ENTITY_CLASS_INFO(CTriggerMultiple); // server.dll:0x448100
DECLARE_ENTITY_CLASS(CTriggerMultiple);
IMPLEMENT_ENTITY_CLASS(CTriggerMultiple, CBaseTrigger); // server.dll:0x5e880

DECLARE_ENTITY_CLASS_INFO(CTriggerHurt); // server.dll:0x4485d0
DECLARE_ENTITY_CLASS(CTriggerHurt);
IMPLEMENT_ENTITY_CLASS(CTriggerHurt, CBaseTrigger); // server.dll:0x5ea60

DECLARE_ENTITY_CLASS_INFO(CInfoDynamicShadowHint); // server.dll:0x44bc80
DECLARE_ENTITY_CLASS(CInfoDynamicShadowHint);
IMPLEMENT_ENTITY_CLASS(CInfoDynamicShadowHint, CBaseEntity); // server.dll:0x5f170

DECLARE_ENTITY_CLASS_INFO(CFuncNavBlocker); // server.dll:0x44ce50
DECLARE_ENTITY_CLASS(CFuncNavBlocker);
IMPLEMENT_ENTITY_CLASS(CFuncNavBlocker, CBaseModelEntity); // server.dll:0x5f5b0

DECLARE_ENTITY_CLASS_INFO(CFlexExpresserShim); // server.dll:0x44dcf0
DECLARE_ENTITY_CLASS(CFlexExpresserShim);
IMPLEMENT_ENTITY_CLASS(CFlexExpresserShim, CBaseFlex); // server.dll:0x5f890

DECLARE_ENTITY_CLASS_INFO(CFuncWall); // server.dll:0x7f5c20
DECLARE_ENTITY_CLASS(CFuncWall);
IMPLEMENT_ENTITY_CLASS(CFuncWall, CBaseModelEntity); // server.dll:0x67e10

DECLARE_ENTITY_CLASS_INFO(CLogicNPCCounterAABB); // server.dll:0x87c140
DECLARE_ENTITY_CLASS(CLogicNPCCounterAABB);
IMPLEMENT_ENTITY_CLASS(CLogicNPCCounterAABB, CBaseEntity); // server.dll:0x72100

DECLARE_ENTITY_CLASS_INFO(CPhysForce); // server.dll:0x89e7c0
DECLARE_ENTITY_CLASS(CPhysForce);
IMPLEMENT_ENTITY_CLASS(CPhysForce, CBaseEntity); // server.dll:0x77ea0

DECLARE_ENTITY_CLASS_INFO(CPhysHinge); // server.dll:0x8a5440
DECLARE_ENTITY_CLASS(CPhysHinge);
IMPLEMENT_ENTITY_CLASS(CPhysHinge, CBaseEntity); // server.dll:0x794b0

DECLARE_ENTITY_CLASS_INFO(CSceneEntity); // server.dll:0x936800
DECLARE_ENTITY_CLASS(CSceneEntity);
IMPLEMENT_ENTITY_CLASS(CSceneEntity, CSceneEntity); // server.dll:0x80c60

DECLARE_ENTITY_CLASS_INFO(CSoundOpvarSetAABBEntity); // server.dll:0x950450
DECLARE_ENTITY_CLASS(CSoundOpvarSetAABBEntity);
IMPLEMENT_ENTITY_CLASS(CSoundOpvarSetAABBEntity, CBaseEntity); // server.dll:0x823f0

DECLARE_ENTITY_CLASS_INFO(CTriggerPush); // server.dll:0x9795e0
DECLARE_ENTITY_CLASS(CTriggerPush);
IMPLEMENT_ENTITY_CLASS(CTriggerPush, CBaseTrigger); // server.dll:0x86e20

DECLARE_ENTITY_CLASS_INFO(CEconWearable); // server.dll:0x9dcd20
DECLARE_ENTITY_CLASS(CEconWearable);
IMPLEMENT_ENTITY_CLASS(CEconWearable, CBaseFlex); // server.dll:0x8a340

} // namespace ServerEntityClassInit
