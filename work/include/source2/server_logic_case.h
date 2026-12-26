#pragma once
// src: RTTI (.?AVCLogicCase@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CLogicCase 0x780 [6 fields], base CLogicalEntity);
//      str ("Warning! Can't specify mins/maxs for point entities! (%s)\n");
//      imp (tier0.dll!Warning);
//      reads server_entities.h read-only.
// Standalone Source 2 server CLogicCase header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

extern "C" {
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

bool Server_LogicCaseKVHasKey(CEntityKeyValues* pKV, uint32_t nKeyHash);    // src: server.dll:0xb38060
void Server_LogicCaseKVRemoveKey(CEntityKeyValues* pKV, uint32_t nKeyHash); // src: server.dll:0xb38390
void Server_LogicCaseBaseSpawn(CBaseEntity* pSelf, CEntityKeyValues* pKV);  // src: server.dll:0x7d94a0

// ---- CLogicCase (schema server.dll.json: sizeof 0x780, 6 fields, base CLogicalEntity) ----
class CLogicCase : public CLogicalEntity {
public:
    CLogicCase(); // server.dll:0x88a530 (schema class ops 0x88a400)
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // guess: name (inlined into op 0 of the class ops)
    void Spawn(CEntityKeyValues* pKV); // server.dll:0x884b30 (187 B)

    const char* m_nCase[16];          // +0x440..+0x4c0
    int32_t m_nShuffleCases;          // +0x4c0
    int32_t m_nLastShuffleCase;       // +0x4c4
    uint8_t m_uchShuffleCaseMap[16];  // +0x4c8..+0x4d8
    CEntityOutput m_OnCase[16];       // +0x4d8..+0x758
    CEntityOutput m_OnDefault;        // +0x758..+0x780
};
static_assert(offsetof(CLogicCase, m_nCase) == 0x440, "CLogicCase::m_nCase");
static_assert(offsetof(CLogicCase, m_nShuffleCases) == 0x4c0, "CLogicCase::m_nShuffleCases");
static_assert(offsetof(CLogicCase, m_nLastShuffleCase) == 0x4c4, "CLogicCase::m_nLastShuffleCase");
static_assert(offsetof(CLogicCase, m_OnCase) == 0x4d8, "CLogicCase::m_OnCase");
static_assert(offsetof(CLogicCase, m_OnDefault) == 0x758, "CLogicCase::m_OnDefault");
static_assert(sizeof(CLogicCase) == 0x780, "CLogicCase size");
