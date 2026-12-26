// src: RTTI (.?AVCTimerEntity@@ in server.dll)
// src: schema (work/schemas/server.dll.json CTimerEntity, base CLogicalEntity)
// src: str "refire interval: %.2f sec", "      firing in: %.2f sec"
// server.dll:0x87fb40 (chained, 419 B)
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_info_visibility_box.h"

class CTimerEntity : public CLogicalEntity {
public:
    int32_t DrawDebugTextOverlays(uint64_t nFlags, int32_t nDebugBits); // server.dll:0x87fb40

    uint8_t m_OnTimer[0x28];     // +0x440 src: schema
    uint8_t m_OnTimerHigh[0x28]; // +0x468 src: schema
    uint8_t m_OnTimerLow[0x28];  // +0x490 src: schema
    int32_t m_iDisabled;         // +0x4b8 src: schema
    float m_flInitialDelay;      // +0x4bc src: schema
    float m_flRefireTime;        // +0x4c0 src: schema
};
static_assert(offsetof(CTimerEntity, m_iDisabled) == 0x4b8, "CTimerEntity::m_iDisabled");
static_assert(offsetof(CTimerEntity, m_flRefireTime) == 0x4c0, "CTimerEntity::m_flRefireTime");

static inline float Timer_GetCurTime(CGlobalVarsBase* pGlobals) {
    if (!pGlobals) {
        return 0.0f;
    }
    return pGlobals->GetCurTime();
}

int32_t CTimerEntity::DrawDebugTextOverlays(uint64_t nFlags, int32_t nDebugBits) {
    int32_t nOffset = Server_VisBoxBaseDrawDebugText(this, nFlags, nDebugBits);
    if ((nFlags & 1u) != 0 && (nDebugBits & 0x4000) != 0) {
        char szBuf[512];
        V_snprintf(szBuf, sizeof(szBuf), "refire interval: %.2f sec", m_flRefireTime);
        Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
        ++nOffset;
        if (m_iDisabled == 0) {
            CGlobalVarsBase* pGlobals = gpGlobals;
            float flNextThink = (m_nNextThinkTick == -1) ? -1.0f : m_nNextThinkTick * pGlobals->m_flTickInterval;
            float flCurTime = Timer_GetCurTime(pGlobals);
            V_snprintf(szBuf, sizeof(szBuf), "      firing in: %.2f sec", flNextThink - flCurTime);
            Server_VisBoxEntityText(g_pVisBoxDebugOverlay, this, nOffset, szBuf, 0.0, 255, 255, 255, 255);
            ++nOffset;
        }
    }
    return nOffset;
}
