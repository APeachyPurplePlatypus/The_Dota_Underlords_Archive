#pragma once
// src: RTTI (.?AVCLogicLineToEntity@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CLogicLineToEntity 0x478 [4 fields], base CLogicalEntity 0x440);
//      str ("Warning! Can't specify mins/maxs for point entities! (%s)\n");
//      imp (tier0.dll!Warning);
//      reads server_entities.h read-only.
// Standalone Source 2 server CLogicLineToEntity header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

struct CLogicLineKeyValues {
    bool HasKey(uint32_t nHash) const; // src: server.dll:0xb38060
    void RemoveKey(uint32_t nHash);    // src: server.dll:0xb38390
};

void Server_LogicLineBaseSpawn(CBaseEntity* pSelf, CLogicLineKeyValues* pKV); // src: server.dll:0x7d94a0

// ---- CLogicLineToEntity (schema server.dll.json: sizeof 0x478, 4 fields, base CLogicalEntity 0x440) ----
class CLogicLineToEntity : public CLogicalEntity {
public:
    void Spawn(CLogicLineKeyValues* pKV); // server.dll:0x880020 (245 B)

    CEntityOutput m_Line;          // +0x440
    CUtlSymbolLarge m_SourceName;  // +0x468
    CBaseHandle m_StartEntity;     // +0x470
    CBaseHandle m_EndEntity;       // +0x474
};
static_assert(offsetof(CLogicLineToEntity, m_Line) == 0x440, "CLogicLineToEntity::m_Line");
static_assert(offsetof(CLogicLineToEntity, m_SourceName) == 0x468, "CLogicLineToEntity::m_SourceName");
static_assert(offsetof(CLogicLineToEntity, m_StartEntity) == 0x470, "CLogicLineToEntity::m_StartEntity");
static_assert(offsetof(CLogicLineToEntity, m_EndEntity) == 0x474, "CLogicLineToEntity::m_EndEntity");
static_assert(sizeof(CLogicLineToEntity) == 0x478, "CLogicLineToEntity size");
