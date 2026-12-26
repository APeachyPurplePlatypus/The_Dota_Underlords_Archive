#pragma once
// src: RTTI (.?AVCLogicRelay@@ in server.dll);
//      schema (work/schemas/server.dll.json: CLogicRelay 0x498 [7 fields], base CLogicalEntity);
//      str ("------Logic Relay------", "Disabled: %s", "TriggerOnce: %s", "FastRetrigger: %s", "PassthroughCaller: %s").
#include <stddef.h>
#include <stdint.h>
#define SOURCE2_NO_GLOBAL_NEW
#include "../../../include/source2/server_entities.h"

// CFmtStrN<256> as laid out in work/include/source2/interpolated_var.h (text at +9)
struct CFmtStr256 {
    void* m_pVtable;
    bool m_bQuietTruncation;
    char m_szText[256];
    int32_t m_nLength;

    CFmtStr256(const char* pszFormat, ...); // src: server.dll:0xa2a90
    const char* Access() const { return m_szText; }
};

struct CRelayEntityTextOverlay {
    void AddEntityText(CBaseEntity* pEntity, int32_t nLineOffset, const char* pszText, double flDuration,
                       int32_t r, int32_t g, int32_t b, int32_t a); // src: server.dll:0x711620
};
extern CRelayEntityTextOverlay* g_pEntityTextOverlay; // src: server.dll:0x12b36a0

int32_t Server_BaseDrawDebugTextOverlays(CBaseEntity* pSelf, uint64_t nOverlayBits, int32_t nFlags); // src: server.dll:0x3a6f00

class CLogicRelay : public CLogicalEntity {
public:
    int32_t DrawDebugTextOverlays(uint64_t nOverlayBits, int32_t nFlags); // server.dll:0x75c7d0

    CEntityOutput m_OnTrigger;  // +0x440
    CEntityOutput m_OnSpawn;    // +0x468
    bool m_bDisabled;           // +0x490
    bool m_bWaitForRefire;      // +0x491
    bool m_bTriggerOnce;        // +0x492
    bool m_bFastRetrigger;      // +0x493
    bool m_bPassthoughCaller;   // +0x494 (schema: uint32_t, tested as a byte)
};
static_assert(offsetof(CLogicRelay, m_bDisabled) == 0x490, "CLogicRelay::m_bDisabled");
static_assert(offsetof(CLogicRelay, m_bPassthoughCaller) == 0x494, "CLogicRelay::m_bPassthoughCaller");
