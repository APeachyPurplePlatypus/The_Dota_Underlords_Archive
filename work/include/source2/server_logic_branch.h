#pragma once
// src: RTTI (.?AVCLogicBranch@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CLogicBranch 0x4b0 [4 fields], base CLogicalEntity);
//      str ("Branch value: %s", "TRUE", "FALSE");
//      imp (tier0.dll!V_snprintf);
//      reads server_trigger.h read-only.
// Standalone Source 2 server CLogicBranch header.

#include <stddef.h>
#include <stdint.h>

#include "server_trigger.h"

extern "C" {
__declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);
}

// ---- CLogicBranch (schema server.dll.json: sizeof 0x4b0, 4 fields, base CLogicalEntity) ----
class CLogicBranch : public CLogicalEntity {
public:
    int32_t DrawDebugTextOverlays(uint64_t nOverlayBits, uint32_t nFlags); // server.dll:0x886460 (190 B)

    bool m_bInValue;              // +0x440
    uint8_t m_nAlign441[7];       // +0x441..+0x448
    CUtlVectorRaw m_Listeners;    // +0x448..+0x460
    CEntityOutput m_OnTrue;       // +0x460..+0x488
    CEntityOutput m_OnFalse;      // +0x488..+0x4b0
};
static_assert(offsetof(CLogicBranch, m_bInValue) == 0x440, "CLogicBranch::m_bInValue");
static_assert(offsetof(CLogicBranch, m_Listeners) == 0x448, "CLogicBranch::m_Listeners");
static_assert(offsetof(CLogicBranch, m_OnTrue) == 0x460, "CLogicBranch::m_OnTrue");
static_assert(offsetof(CLogicBranch, m_OnFalse) == 0x488, "CLogicBranch::m_OnFalse");
static_assert(sizeof(CLogicBranch) == 0x4b0, "CLogicBranch size");
