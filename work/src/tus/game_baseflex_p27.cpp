// src: schema (work/schemas/server.dll.json: CBaseFlex);
//      verified against server.dll:0x7e99c0 (3ch 203 B) via /GL + /LTCG.
// Canonical recipe: 14.29.30037 --profile valve -- /GL /fp:fast /Iwork/include.

#include "source2/game_baseflex_p27.h"

static inline float GetServerFlexCurTime() {
    return !gpGlobals ? 0.0f : gpGlobals->GetCurTime();
}

// CBaseFlexOps::ShouldThrottleFlexAnim (server.dll:0x7e99c0, 3ch 203 B)
bool CBaseFlexOps::ShouldThrottleFlexAnim(const CFlexAnimRequest* pRequest) {
    if (pRequest->m_pScene && IsFlexSceneActive(pRequest->m_pScene)) {
        float flCurTime = GetServerFlexCurTime();
        float flWindow = GetFlexAnimInterval(this) * 1.5f;
        return (flCurTime - flWindow) < m_flLastFlexAnimationTime;
    }
    m_flLastFlexAnimationTime = GetServerFlexCurTime();
    return false;
}
