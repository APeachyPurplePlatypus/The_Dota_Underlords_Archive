#pragma once
// src: RTTI (.?AVCPlayerResource@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CPlayerResource 0x738 [8 fields], base CBaseEntity 0x440);
//      reads server_entities.h read-only.
// Standalone Source 2 server CPlayerResource header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

// ---- CPlayerResource (schema server.dll.json: sizeof 0x738, 8 fields, base CBaseEntity 0x440) ----
class CPlayerResource : public CBaseEntity {
public:
    uint32_t GetHierarchyTransmitFlags() override; // server.dll:0x443f40 (114 B)
    virtual void ResourceThink();                  // server.dll:0x8fbdc0 (107 B), slot 210 (+0x690) of RTTI vtable 0xe5d128
    virtual void UpdatePlayerData();               // server.dll:0x8fbe30, slot 211 (+0x698): loops over gpGlobals->maxClients (Source SDK name)

    int32_t m_iPing[34];                  // +0x440
    int32_t m_iScore[34];                 // +0x4c8
    int32_t m_iDeaths[34];                // +0x550
    bool m_bConnected[34];                // +0x5d8
    alignas(4) int32_t m_iTeam[34];       // +0x5fc
    bool m_bAlive[34];                    // +0x684
    alignas(4) int32_t m_iHealth[34];     // +0x6a8
    int32_t m_nUpdateCounter;             // +0x730
    int32_t m_nUpdateCounterAlign;        // +0x734
};
static_assert(offsetof(CPlayerResource, m_iPing) == 0x440, "CPlayerResource::m_iPing");
static_assert(offsetof(CPlayerResource, m_iScore) == 0x4c8, "CPlayerResource::m_iScore");
static_assert(offsetof(CPlayerResource, m_iDeaths) == 0x550, "CPlayerResource::m_iDeaths");
static_assert(offsetof(CPlayerResource, m_bConnected) == 0x5d8, "CPlayerResource::m_bConnected");
static_assert(offsetof(CPlayerResource, m_iTeam) == 0x5fc, "CPlayerResource::m_iTeam");
static_assert(offsetof(CPlayerResource, m_bAlive) == 0x684, "CPlayerResource::m_bAlive");
static_assert(offsetof(CPlayerResource, m_iHealth) == 0x6a8, "CPlayerResource::m_iHealth");
static_assert(offsetof(CPlayerResource, m_nUpdateCounter) == 0x730, "CPlayerResource::m_nUpdateCounter");
static_assert(sizeof(CPlayerResource) == 0x738, "CPlayerResource size");
