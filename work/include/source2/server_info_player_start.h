#pragma once
// src: RTTI (.?AVCInfoPlayerStart@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CInfoPlayerStart 0x448 [1 field], base CPointEntity 0x440);
//      str ("Enabled: %s", "TRUE", "FALSE");
//      imp (tier0.dll!V_snprintf);
//      reads server_trigger.h read-only.
// Standalone Source 2 server CInfoPlayerStart header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "server_trigger.h"

extern "C" {
__declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);
}

// ---- CInfoPlayerStart (schema server.dll.json: sizeof 0x448, 1 field, base CPointEntity 0x440) ----
class CInfoPlayerStart : public CPointEntity {
public:
    int32_t DrawDebugTextOverlays(uint64_t nOverlayBits, uint32_t nFlags); // server.dll:0x445380 (190 B)

    bool m_bDisabled; // +0x440
};
static_assert(offsetof(CInfoPlayerStart, m_bDisabled) == 0x440, "CInfoPlayerStart::m_bDisabled");
static_assert(sizeof(CInfoPlayerStart) == 0x448, "CInfoPlayerStart size");
