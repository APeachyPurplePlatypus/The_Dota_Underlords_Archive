// src: RTTI (all 29 shipped CEntitySpawnerBase<T>::~CEntitySpawnerBase across client.dll [15] + server.dll [14]);
//      disasm server.dll:0x3a2e60..0x3a2f4b (235 B, 3 CHAININFO chunks).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include; standalone entity_spawner_dtor.h).

#include "source2/entity_spawner_dtor.h"

class CPointOffScreenIndicatorUi;
class C_PointHintUIButtonHighlightModel;
class C_ParticleSystem;
class C_DAC_Reward_Preview;
class C_DAC_Underlord;
class C_BaseAnimating;
class C_DynamicPropClientside;
class C_SceneEntity;
class C_CombatWeaponClone;
class C_PhysPropClientside;
class C_EntityDissolve;
class C_EntityFlame;
class CViewAngleAnimation;
class C_LocalTempEntity;
class C_DevtestHierarchyChild;
class CDAC_Underlord_Thinker;
class CBaseEntity;
class CBaseAnimating;
class CWorld;
class CBeam;
class CEntityDissolve;
class CDebugHistory;
class CEnvExplosion;
class CItemGenericTriggerHelper;
class CRagdollProp;
class CVRHandModelOverride;
class CDynamicProp;
class CPhysicsProp;
class CDevtestHierarchyChild;

template CEntitySpawnerBase<CPointOffScreenIndicatorUi>::~CEntitySpawnerBase(); // src: RTTI (client.dll:0x087d60)
template CEntitySpawnerBase<C_PointHintUIButtonHighlightModel>::~CEntitySpawnerBase(); // src: RTTI (client.dll:0x088150)
template CEntitySpawnerBase<C_ParticleSystem>::~CEntitySpawnerBase(); // src: RTTI (client.dll:0x1b65b0)
template CEntitySpawnerBase<C_DAC_Reward_Preview>::~CEntitySpawnerBase(); // src: RTTI (client.dll:0x1ffd00)
template CEntitySpawnerBase<C_DAC_Underlord>::~CEntitySpawnerBase(); // src: RTTI (client.dll:0x247a20)
template CEntitySpawnerBase<C_BaseAnimating>::~CEntitySpawnerBase(); // src: RTTI (client.dll:0x5dd6a0)
template CEntitySpawnerBase<C_DynamicPropClientside>::~CEntitySpawnerBase(); // src: RTTI (client.dll:0x60d600)
template CEntitySpawnerBase<C_SceneEntity>::~CEntitySpawnerBase(); // src: RTTI (client.dll:0x634900)
template CEntitySpawnerBase<C_CombatWeaponClone>::~CEntitySpawnerBase(); // src: RTTI (client.dll:0x7e21e0)
template CEntitySpawnerBase<C_PhysPropClientside>::~CEntitySpawnerBase(); // src: RTTI (client.dll:0x884280)
template CEntitySpawnerBase<C_EntityDissolve>::~CEntitySpawnerBase(); // src: RTTI (client.dll:0x894e50)
template CEntitySpawnerBase<C_EntityFlame>::~CEntitySpawnerBase(); // src: RTTI (client.dll:0x895190)
template CEntitySpawnerBase<CViewAngleAnimation>::~CEntitySpawnerBase(); // src: RTTI (client.dll:0x8ac480)
template CEntitySpawnerBase<C_LocalTempEntity>::~CEntitySpawnerBase(); // src: RTTI (client.dll:0x8c9610)
template CEntitySpawnerBase<C_DevtestHierarchyChild>::~CEntitySpawnerBase(); // src: RTTI (client.dll:0x982160)
template CEntitySpawnerBase<CDAC_Underlord_Thinker>::~CEntitySpawnerBase(); // src: RTTI (server.dll:0x3a2e60)
template CEntitySpawnerBase<CBaseEntity>::~CEntitySpawnerBase(); // src: RTTI (server.dll:0x412a50)
template CEntitySpawnerBase<CBaseAnimating>::~CEntitySpawnerBase(); // src: RTTI (server.dll:0x6e9f50)
template CEntitySpawnerBase<CWorld>::~CEntitySpawnerBase(); // src: RTTI (server.dll:0x799840)
template CEntitySpawnerBase<CBeam>::~CEntitySpawnerBase(); // src: RTTI (server.dll:0x814090)
template CEntitySpawnerBase<CEntityDissolve>::~CEntitySpawnerBase(); // src: RTTI (server.dll:0x826900)
template CEntitySpawnerBase<CDebugHistory>::~CEntitySpawnerBase(); // src: RTTI (server.dll:0x8270d0)
template CEntitySpawnerBase<CEnvExplosion>::~CEntitySpawnerBase(); // src: RTTI (server.dll:0x845500)
template CEntitySpawnerBase<CItemGenericTriggerHelper>::~CEntitySpawnerBase(); // src: RTTI (server.dll:0x8913b0)
template CEntitySpawnerBase<CRagdollProp>::~CEntitySpawnerBase(); // src: RTTI (server.dll:0x8cacd0)
template CEntitySpawnerBase<CVRHandModelOverride>::~CEntitySpawnerBase(); // src: RTTI (server.dll:0x933b70)
template CEntitySpawnerBase<CDynamicProp>::~CEntitySpawnerBase(); // src: RTTI (server.dll:0x933fb0)
template CEntitySpawnerBase<CPhysicsProp>::~CEntitySpawnerBase(); // src: RTTI (server.dll:0x935630)
template CEntitySpawnerBase<CDevtestHierarchyChild>::~CEntitySpawnerBase(); // src: RTTI (server.dll:0xa71c50)
