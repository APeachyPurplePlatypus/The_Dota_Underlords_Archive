#pragma once
// src: RTTI (.?AVCDebugHistory@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDebugHistory 0x1b6c20 [1 field], base CBaseEntity 0x440);
//      reads server_entities.h read-only.
// Standalone Source 2 server CDebugHistory header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

struct CDebugHistoryChannel {
    char m_szBuffer[0x3e800]; // +0x00000..+0x3e800 (256,000 B)
    char* m_pWritePos;        // +0x3e800
};
static_assert(sizeof(CDebugHistoryChannel) == 0x3e808, "CDebugHistoryChannel size");

extern CBaseHandle g_hDebugHistory; // src: server.dll:0x11f8790

// ---- CDebugHistory (schema server.dll.json: sizeof 0x1b6c20, 1 field, base CBaseEntity 0x440) ----
class CDebugHistory : public CBaseEntity {
public:
    CDebugHistory(); // server.dll:0x81b720
    ~CDebugHistory() override; // server.dll:0x81b810 (scalar deleting dtor, 96 B)
    int Restore(class IRestore& restore) override; // slot 15, server.dll:0x81bd40
    void ClearHistories(); // server.dll:0x81bae0; public Source SDK debughistory.cpp

    CDebugHistoryChannel m_Histories[7]; // +0x000440..+0x1b5c78
    uint32_t m_nNpcEvents;               // +0x1b5c78
    uint8_t m_OpaqueTail[0xfa4];         // +0x1b5c7c..+0x1b6c20 // RULE-EXCEPTION: filler-member, opaque CDebugHistory tail after m_nNpcEvents (+0x1b5c78)
};
static_assert(offsetof(CDebugHistory, m_Histories) == 0x440, "CDebugHistory::m_Histories");
static_assert(offsetof(CDebugHistory, m_nNpcEvents) == 0x1b5c78, "CDebugHistory::m_nNpcEvents");
static_assert(sizeof(CDebugHistory) == 0x1b6c20, "CDebugHistory size");
