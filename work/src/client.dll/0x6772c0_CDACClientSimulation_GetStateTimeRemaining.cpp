// src: RTTI (.?AVCDACClientSimulation@@); guess - GetRoundStateTimeRemaining (called by CDACClientSimulation::GetRoundTimeRemaining at client.dll:0x67749e)
#include "source2/client_entities.h"
#include "source2/dac_client_player_states.h"

// src: guess - developer-mode round timer referenced by CDACClientSimulation::m_pUnkc18 (+0xc18).
struct CDACDevModeTimer {
    void* m_pVtable;
    int32_t m_nPhase;
    int32_t m_nSubPhase;
    float m_flElapsed;
    float m_flScale;
    float m_flOffset;
    float m_flStartTime;  // +0x1c
    float m_flDuration;   // +0x20
};
static_assert(offsetof(CDACDevModeTimer, m_flStartTime) == 0x1c, "CDACDevModeTimer::m_flStartTime");
static_assert(offsetof(CDACDevModeTimer, m_flDuration) == 0x20, "CDACDevModeTimer::m_flDuration");

// client.dll:0x6772c0 (283 B)
// src: guess - returns remaining seconds in current round state (dev timer or CMsgMatchState countdown).
float GetRoundStateTimeRemaining(const CDACClientSimulation* pSim) {
    if (pSim->m_bInDeveloperMode) {
        const CDACDevModeTimer* pDevTimer = static_cast<const CDACDevModeTimer*>(pSim->m_pUnkc18);
        if (!pDevTimer) {
            return 0.0f;
        }
        float flElapsed = ReadClientCurTime() - pDevTimer->m_flStartTime;
        return pDevTimer->m_flDuration - flElapsed;
    }

    if (!pSim->m_pMatchState) {
        return 0.0f;
    }
    if (pSim->m_pMatchState->has_paused_state_time_remaining()) {
        return pSim->m_pMatchState->paused_state_time_remaining();
    }
    float flElapsed = ReadClientCurTime() - pSim->m_flUnkd48;
    return (pSim->m_pMatchState->state_duration() - flElapsed) + 1.0f;
}
