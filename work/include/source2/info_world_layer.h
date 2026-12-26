#pragma once
// src: RTTI (.?AVCInfoWorldLayer@@ in server.dll & client.dll);
//      schema (work/schemas/server.dll.json CInfoWorldLayer sizeof 0x480 m_worldName +0x468 m_layerName +0x470;
//              work/schemas/client.dll.json CInfoWorldLayer sizeof 0x520 m_worldName +0x500 m_layerName +0x508);
//      str "defaultSession"; disasm server.dll:0x3cdad0 & client.dll:0x28cfa0 (160 B, 38 insns, 2-DLL pair).
// Canonical Source 2 CInfoWorldLayer header.

#include <stddef.h>
#include <stdint.h>

struct IWorldLayerResource {
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void PrecacheResource(const char* pszPath) = 0; // slot 2 (+0x10)
    virtual void BuildPath(const char* pszSession, const char* pszWorld, const char* pszLayer, void* pUnk, char* pszBuf, int nBufSize) = 0; // slot 3 (+0x18)
};

struct CWorldLayerPrecacheCtx {
    uint8_t m_OpaqueHead[0x10]; // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque precache context header before m_pRes (+0x10)
    IWorldLayerResource* m_pRes; // +0x10
};
static_assert(offsetof(CWorldLayerPrecacheCtx, m_pRes) == 0x10, "CWorldLayerPrecacheCtx::m_pRes offset");

class CInfoWorldLayerBase {
public:
    void PrecacheBase(CWorldLayerPrecacheCtx* pCtx); // src: server.dll:0xb19690 (CEntityInstance::Precache)
};

class CInfoWorldLayer : public CInfoWorldLayerBase {
public:
    // src: script binding names in the class description builder client.dll:0x28d740 (#func strings)
    void Script_ShowWorldLayer(); // client.dll:0x28d2e0
    void Script_HideWorldLayer(); // client.dll:0x28d390

#ifdef CLIENT_DLL
    uint8_t m_OpaqueBase[0x500]; // +0x00..+0x500 // RULE-EXCEPTION: filler-member, opaque client C_BaseEntity + m_pOutputOnEntitiesSpawned prefix (+0x00..+0x500)
#else
    uint8_t m_OpaqueBase[0x468]; // +0x00..+0x468 // RULE-EXCEPTION: filler-member, opaque server CBaseEntity + m_pOutputOnEntitiesSpawned prefix (+0x00..+0x468)
#endif
    const char* m_worldName;     // server +0x468 / client +0x500 (schema: m_worldName)
    const char* m_layerName;     // server +0x470 / client +0x508 (schema: m_layerName)
    bool m_bWorldLayerVisible;
    bool m_bEntitiesSpawned;
    uint16_t m_bCreateAsChildSpawnGroup;
    uint32_t m_hLayerSpawnGroup;
#ifdef CLIENT_DLL
    uint8_t m_OpaqueTail[0x08];  // +0x518..+0x520 // RULE-EXCEPTION: filler-member, opaque client CInfoWorldLayer trailing state (+0x518..+0x520)
#endif

    void Precache(CWorldLayerPrecacheCtx* pCtx); // src: server.dll:0x3cdad0, client.dll:0x28cfa0
};

#ifdef CLIENT_DLL
static_assert(offsetof(CInfoWorldLayer, m_worldName) == 0x500, "client CInfoWorldLayer::m_worldName offset");
static_assert(offsetof(CInfoWorldLayer, m_layerName) == 0x508, "client CInfoWorldLayer::m_layerName offset");
static_assert(sizeof(CInfoWorldLayer) == 0x520, "client CInfoWorldLayer size");
#else
static_assert(offsetof(CInfoWorldLayer, m_worldName) == 0x468, "server CInfoWorldLayer::m_worldName offset");
static_assert(offsetof(CInfoWorldLayer, m_layerName) == 0x470, "server CInfoWorldLayer::m_layerName offset");
static_assert(sizeof(CInfoWorldLayer) == 0x480, "server CInfoWorldLayer size");
#endif
