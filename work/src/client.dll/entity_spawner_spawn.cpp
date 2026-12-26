// src: str "CEntitySpawner<class T>::Spawn" of every instance (client.dll); one member template, source2/entity_spawner_spawn.h
#define CLIENT_DLL
#include "source2/entity_spawner_spawn.h"

class CPointOffScreenIndicatorUi;
class C_PointHintUIButtonHighlightModel;
class C_DAC_Banner;
class C_PointClientUIWorldPanel;
class C_ParticleSystem;
class C_DAC_Underlord;
class C_BaseEntity;
class C_EnvSky;
class C_EnvWindClientside;
class C_BaseAnimating;
class C_DynamicPropClientside;
class C_DAC_NPC;
class C_SceneEntity;
class C_CombatWeaponClone;
class C_RopeKeyframe;
class C_PhysPropClientside;
class C_EntityDissolve;
class C_EntityFlame;
class CViewAngleAnimation;
class C_LocalTempEntity;
class C_DevtestHierarchyChild;

template CHandle<CPointOffScreenIndicatorUi> CEntitySpawner<CPointOffScreenIndicatorUi>::Spawn(); // client.dll:0x87b10
template CHandle<C_PointHintUIButtonHighlightModel> CEntitySpawner<C_PointHintUIButtonHighlightModel>::Spawn(); // client.dll:0x87f00
template CHandle<C_DAC_Banner> CEntitySpawner<C_DAC_Banner>::Spawn(); // client.dll:0xe9610
template CHandle<C_PointClientUIWorldPanel> CEntitySpawner<C_PointClientUIWorldPanel>::Spawn(); // client.dll:0x1906f0
template CHandle<C_ParticleSystem> CEntitySpawner<C_ParticleSystem>::Spawn(); // client.dll:0x1b6360
template CHandle<C_DAC_Underlord> CEntitySpawner<C_DAC_Underlord>::Spawn(); // client.dll:0x2477d0
template CHandle<C_BaseEntity> CEntitySpawner<C_BaseEntity>::Spawn(); // client.dll:0x2d3aa0
template CHandle<C_EnvSky> CEntitySpawner<C_EnvSky>::Spawn(); // client.dll:0x5d55e0
template CHandle<C_EnvWindClientside> CEntitySpawner<C_EnvWindClientside>::Spawn(); // client.dll:0x5d5830
template CHandle<C_BaseAnimating> CEntitySpawner<C_BaseAnimating>::Spawn(); // client.dll:0x5dd790
template CHandle<C_DynamicPropClientside> CEntitySpawner<C_DynamicPropClientside>::Spawn(); // client.dll:0x610120
template CHandle<C_DAC_NPC> CEntitySpawner<C_DAC_NPC>::Spawn(); // client.dll:0x633f00
template CHandle<C_SceneEntity> CEntitySpawner<C_SceneEntity>::Spawn(); // client.dll:0x6346b0
template CHandle<C_CombatWeaponClone> CEntitySpawner<C_CombatWeaponClone>::Spawn(); // client.dll:0x7e1f90
template CHandle<C_RopeKeyframe> CEntitySpawner<C_RopeKeyframe>::Spawn(); // client.dll:0x812a70
template CHandle<C_PhysPropClientside> CEntitySpawner<C_PhysPropClientside>::Spawn(); // client.dll:0x884030
template CHandle<C_EntityDissolve> CEntitySpawner<C_EntityDissolve>::Spawn(); // client.dll:0x894c00
template CHandle<C_EntityFlame> CEntitySpawner<C_EntityFlame>::Spawn(); // client.dll:0x894f40
template CHandle<CViewAngleAnimation> CEntitySpawner<CViewAngleAnimation>::Spawn(); // client.dll:0x8ac230
template CHandle<C_LocalTempEntity> CEntitySpawner<C_LocalTempEntity>::Spawn(); // client.dll:0x8c93c0
template CHandle<C_DevtestHierarchyChild> CEntitySpawner<C_DevtestHierarchyChild>::Spawn(); // client.dll:0x981f10

// The 22 base classes share this body. src: slot 0 of their vtables, among them .?AV?$CEntitySpawnerBase@VC_BaseEntity@@@@
template void CEntitySpawnerBase<C_BaseEntity>::CreateKeyValues(); // client.dll:0x086790
