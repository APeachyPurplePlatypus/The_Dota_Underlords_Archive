#pragma once
// src: RTTI (.?AVCInfoWorldLayer@@, .?AVC_BaseEntity@@ in client.dll); vtable client.dll:0xd6a0a8
//      schema (work/schemas/client.dll.json CInfoWorldLayer, sizeof 0x520);
//      field names and input handlers: data description client.dll:0x28c920
// Client CInfoWorldLayer on the shared C_BaseEntity. info_world_layer.h is the older opaque-base spelling of the same
// class (used by the Precache / VScript pairs); do not include both.

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "client_ui_unit_scene_panel.h" // IUnitSceneEngine: the engine interface 0x118e828 (slot 134 unloads a spawn group)
#include "entity_io.h"

// src: guess - names; world renderer manager 0x111bdd8 and the counted world reference it hands out.
class IWorldLayerWorldReference {
public:
    virtual int AddRef() = 0;                                               // slot 0 guess: SDK reference counting pair
    virtual int Release() = 0;                                              // slot 1 (+0x08)
    virtual void v02() = 0; virtual void v03() = 0; virtual void v04() = 0; virtual void v05() = 0;
    virtual void v06() = 0; virtual void v07() = 0; virtual void v08() = 0; virtual void v09() = 0;
    virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0;
    virtual bool SetLayerVisibility(const char* pszLayer, bool bVisible) = 0; // slot 13 (+0x68) guess: name
};

class IWorldLayerWorldRendererMgr {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0;
    virtual IWorldLayerWorldReference* GetWorldReference(uint32_t nWorldGroupId) = 0; // slot 13 (+0x68) guess: name
};

extern IWorldLayerWorldRendererMgr* g_pWorldLayerWorldRendererMgr; // src: client.dll:0x111bdd8

extern void WorldLayer_EntityInstanceSpawn(CEntityInstance* pEnt, CEntityKeyValues* pKV);  // src: client.dll:0xa69540
extern void WorldLayer_BaseUpdateOnRemove(C_BaseEntity* pEnt);                              // src: client.dll:0x7c56c0
extern void WorldLayer_BaseOnDataChanged(C_BaseEntity* pEnt, DataUpdateType_t updateType); // src: client.dll:0x7ca2b0

// guess: name. The world group of an entity sits beside the identity flags (0 without an identity).
inline uint32_t GetEntityWorldGroupId(const CEntityInstance* pEnt) {
    return pEnt->m_pEntity ? pEnt->m_pEntity->m_nFlagsHigh : 0;
}

class CInfoWorldLayer : public C_BaseEntity {
public:
    CInfoWorldLayer();
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0: client.dll:0x28c900
    ~CInfoWorldLayer() override {}                         // slot 1: client.dll:0x28cd10

    void OnSpawn(CEntityKeyValues* pKV);              // vtable slot 7: client.dll:0x28cdb0
    void UpdateOnRemove();                            // vtable slot 10: client.dll:0x28cf50
    void OnDataChanged(DataUpdateType_t updateType);  // vtable slot 86: client.dll:0x28ce90

    void SpawnEntities();                    // src: client.dll:0x28d040 (the "SpawnEntities" input 0x28d440 jumps to it)
    void ShowWorldLayer();                   // src: client.dll:0x28d2e0
    void HideWorldLayer();                   // src: client.dll:0x28d390
    void DestroyEntities();                  // src: client.dll:0x28d450
    void ShowWorldLayerAndSpawnEntities();   // src: client.dll:0x28d490
    void HideWorldLayerAndDestroyEntities(); // src: client.dll:0x28d540

    CEntityIOOutput m_pOutputOnEntitiesSpawned; // +0x4d8
    CUtlSymbolLarge m_worldName;                // +0x500
    CUtlSymbolLarge m_layerName;                // +0x508
    CNetworkVar(bool, m_bWorldLayerVisible);    // +0x510
    bool m_bEntitiesSpawned;                    // +0x511
    bool m_bCreateAsChildSpawnGroup;            // +0x512
    uint32_t m_hLayerSpawnGroup;                // +0x514 (SpawnGroupHandle_t)
    bool m_bWorldLayerActuallyVisible;          // +0x518

private:
    void SetWorldLayerVisible(bool bVisible);         // guess: name; inlined in every caller
    void UpdateWorldLayerVisibility(bool bVisible);   // guess: name; inlined in every caller
};
static_assert(offsetof(CInfoWorldLayer, m_pOutputOnEntitiesSpawned) == 0x4d8, "CInfoWorldLayer::m_pOutputOnEntitiesSpawned");
static_assert(offsetof(CInfoWorldLayer, m_worldName) == 0x500, "CInfoWorldLayer::m_worldName");
static_assert(offsetof(CInfoWorldLayer, m_bWorldLayerVisible) == 0x510, "CInfoWorldLayer::m_bWorldLayerVisible");
static_assert(offsetof(CInfoWorldLayer, m_hLayerSpawnGroup) == 0x514, "CInfoWorldLayer::m_hLayerSpawnGroup");
static_assert(offsetof(CInfoWorldLayer, m_bWorldLayerActuallyVisible) == 0x518, "CInfoWorldLayer::m_bWorldLayerActuallyVisible");
static_assert(sizeof(CInfoWorldLayer) == 0x520, "CInfoWorldLayer size");
