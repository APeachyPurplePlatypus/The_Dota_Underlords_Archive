// src: str "CEntitySpawner<class T>::Spawn" of every instance (server.dll); one member template, source2/entity_spawner_spawn.h
#include "source2/entity_spawner_spawn.h"

class CBaseEntity;
class CDAC_Ability;
class CDAC_Item;
class CDAC_NPC;
class CDAC_Underlord_Thinker;
class CBaseAnimating;
class CWorld;
class CBeam;
class CEntityDissolve;
class CDebugHistory;
class CEnvExplosion;
class CItemGenericTriggerHelper;
class CRagdollProp;
class CSimplePhysicsProp;
class CDynamicProp;
class CPropVRHand;
class CVRHandModelOverride;
class CPhysicsProp;
class CDevtestHierarchyChild;

template CHandle<CBaseEntity> CEntitySpawner<CBaseEntity>::Spawn(); // server.dll:0x1f7910
template CHandle<CDAC_Ability> CEntitySpawner<CDAC_Ability>::Spawn(); // server.dll:0x1fb7e0
template CHandle<CDAC_Item> CEntitySpawner<CDAC_Item>::Spawn(); // server.dll:0x22e560
template CHandle<CDAC_NPC> CEntitySpawner<CDAC_NPC>::Spawn(); // server.dll:0x2d9c40
template CHandle<CDAC_Underlord_Thinker> CEntitySpawner<CDAC_Underlord_Thinker>::Spawn(); // server.dll:0x3a2c10
template CHandle<CBaseAnimating> CEntitySpawner<CBaseAnimating>::Spawn(); // server.dll:0x6ea040
template CHandle<CWorld> CEntitySpawner<CWorld>::Spawn(); // server.dll:0x7995f0
template CHandle<CBeam> CEntitySpawner<CBeam>::Spawn(); // server.dll:0x813e40
template CHandle<CEntityDissolve> CEntitySpawner<CEntityDissolve>::Spawn(); // server.dll:0x8266b0
template CHandle<CDebugHistory> CEntitySpawner<CDebugHistory>::Spawn(); // server.dll:0x827790
template CHandle<CEnvExplosion> CEntitySpawner<CEnvExplosion>::Spawn(); // server.dll:0x8455f0
template CHandle<CItemGenericTriggerHelper> CEntitySpawner<CItemGenericTriggerHelper>::Spawn(); // server.dll:0x891160
template CHandle<CRagdollProp> CEntitySpawner<CRagdollProp>::Spawn(); // server.dll:0x8caa80
template CHandle<CSimplePhysicsProp> CEntitySpawner<CSimplePhysicsProp>::Spawn(); // server.dll:0x906da0
template CHandle<CDynamicProp> CEntitySpawner<CDynamicProp>::Spawn(); // server.dll:0x933d60
template CHandle<CPropVRHand> CEntitySpawner<CPropVRHand>::Spawn(); // server.dll:0x935190
template CHandle<CVRHandModelOverride> CEntitySpawner<CVRHandModelOverride>::Spawn(); // server.dll:0x9353e0
template CHandle<CPhysicsProp> CEntitySpawner<CPhysicsProp>::Spawn(); // server.dll:0x9357f0
template CHandle<CDevtestHierarchyChild> CEntitySpawner<CDevtestHierarchyChild>::Spawn(); // server.dll:0xa71a00

// The 19 base classes share this body. src: slot 0 of their vtables, here .?AV?$CEntitySpawnerBase@VCBaseEntity@@@@ (0xcc9150)
template void CEntitySpawnerBase<CBaseEntity>::CreateKeyValues(); // server.dll:0x1efe90
