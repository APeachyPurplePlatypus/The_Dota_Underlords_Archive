// src: RTTI (.?AVCLogicRelay@@ in server.dll)
// src: schema (work/schemas/server.dll.json CLogicRelay, sizeof 0x498, base CLogicalEntity)
// src: str "------Logic Relay------", "Disabled: %s", "TriggerOnce: %s", "FastRetrigger: %s", "PassthroughCaller: %s"
// server.dll:0x75c7d0 (chained, 572 B)
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_phys_box.h"

class CLogicRelay : public CLogicalEntity {
public:
    int32_t DrawDebugTextOverlays(uint64_t nFlags, int32_t nDebugBits); // server.dll:0x75c7d0

    uint8_t m_OnTrigger[0x28];  // +0x440 src: schema
    uint8_t m_OnSpawn[0x28];    // +0x468 src: schema
    bool m_bDisabled;           // +0x490 src: schema
    bool m_bWaitForRefire;      // +0x491 src: schema
    bool m_bTriggerOnce;        // +0x492 src: schema
    bool m_bFastRetrigger;      // +0x493 src: schema
    bool m_bPassthoughCaller;   // +0x494 src: schema
};
static_assert(offsetof(CLogicRelay, m_bDisabled) == 0x490, "CLogicRelay::m_bDisabled");
static_assert(offsetof(CLogicRelay, m_bPassthoughCaller) == 0x494, "CLogicRelay::m_bPassthoughCaller");

int32_t CLogicRelay::DrawDebugTextOverlays(uint64_t nFlags, int32_t nDebugBits) {
    int32_t nOffset = Server_PhysBoxBaseDrawDebugTextOverlays(this, nFlags, nDebugBits);
    if ((nFlags & 1u) != 0 && (nDebugBits & 0x4000) != 0) {
        CPhysBoxFmtBuf fmtBuf;
        const char* pszRaw = Server_PhysBoxFormatText(&fmtBuf, "------Logic Relay------");
        Server_PhysBoxAddEntityTextOverlay(g_pPhysBoxDebugOverlay, this, nOffset, pszRaw + 9, 0.0, 255, 255, 0, 255);
        ++nOffset;
        pszRaw = Server_PhysBoxFormatText(&fmtBuf, "Disabled: %s", m_bDisabled ? "TRUE" : "FALSE");
        Server_PhysBoxAddEntityTextOverlay(g_pPhysBoxDebugOverlay, this, nOffset, pszRaw + 9, 0.0, 255, 255, 0, 255);
        ++nOffset;
        pszRaw = Server_PhysBoxFormatText(&fmtBuf, "TriggerOnce: %s", m_bTriggerOnce ? "TRUE" : "FALSE");
        Server_PhysBoxAddEntityTextOverlay(g_pPhysBoxDebugOverlay, this, nOffset, pszRaw + 9, 0.0, 255, 255, 0, 255);
        ++nOffset;
        pszRaw = Server_PhysBoxFormatText(&fmtBuf, "FastRetrigger: %s", m_bFastRetrigger ? "TRUE" : "FALSE");
        Server_PhysBoxAddEntityTextOverlay(g_pPhysBoxDebugOverlay, this, nOffset, pszRaw + 9, 0.0, 255, 255, 0, 255);
        ++nOffset;
        pszRaw = Server_PhysBoxFormatText(&fmtBuf, "PassthroughCaller: %s", m_bPassthoughCaller ? "TRUE" : "FALSE");
        Server_PhysBoxAddEntityTextOverlay(g_pPhysBoxDebugOverlay, this, nOffset, pszRaw + 9, 0.0, 255, 255, 0, 255);
        ++nOffset;
    }
    return nOffset;
}
