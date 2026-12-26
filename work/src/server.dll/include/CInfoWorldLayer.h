#pragma once
// src: RTTI CInfoWorldLayer; schema CInfoWorldLayer (server.dll.json: sizeof 0x480, base CBaseEntity 0x440);
//      str "ShowWorldLayer", "HideWorldLayer", "ShowWorldLayerAndSpawnEntities" (datadesc input table @0x1159690)
// Real server-side layout on the shared CBaseEntity; m_bWorldLayerVisible is a networked variable (networkvar.h).
#define SOURCE2_NO_GLOBAL_NEW
#include "../../../include/source2/server_entities.h"
#include "networkvar.h"

bool FUN_00b19590(CBaseEntity* pEnt); // src: server.dll:0xb19590 (entity-state gate every layer input checks first; name unknown)

class CInfoWorldLayer : public CBaseEntity {
public:
    typedef CInfoWorldLayer ThisClass;

    void UpdateOnRemove();                    // src: guess - server.dll:0x3cda80 calls base removal then unloads its group
    void Spawn(CEntityKeyValues* pKV);         // vtable slot 7 (same slot as CMultiLightProxy::Spawn)
    void ShowWorldLayer();                     // src: str "ShowWorldLayer"
    void HideWorldLayer();                     // src: str "HideWorldLayer"
    void ShowWorldLayerAndSpawnEntities();     // src: str "ShowWorldLayerAndSpawnEntities"
    void FUN_003cdb70();                       // src: server.dll:0x3cdb70 (creates the layer spawn group; the "SpawnEntities" input jumps to it)

    CEntityOutput m_pOutputOnEntitiesSpawned;  // src: schema +0x440
    CUtlSymbolLarge m_worldName;               // src: schema +0x468
    CUtlSymbolLarge m_layerName;               // src: schema +0x470
    CNetworkVar(bool, m_bWorldLayerVisible);   // src: schema +0x478
    bool m_bEntitiesSpawned;                   // src: schema +0x479
    bool m_bCreateAsChildSpawnGroup;           // src: schema +0x47a
    uint32_t m_hLayerSpawnGroup;               // src: schema +0x47c (SpawnGroupHandle_t)
};
static_assert(offsetof(CInfoWorldLayer, m_pOutputOnEntitiesSpawned) == 0x440, "m_pOutputOnEntitiesSpawned");
static_assert(offsetof(CInfoWorldLayer, m_bWorldLayerVisible) == 0x478, "m_bWorldLayerVisible");
static_assert(offsetof(CInfoWorldLayer, m_hLayerSpawnGroup) == 0x47c, "m_hLayerSpawnGroup");
static_assert(sizeof(CInfoWorldLayer) == 0x480, "CInfoWorldLayer size");
