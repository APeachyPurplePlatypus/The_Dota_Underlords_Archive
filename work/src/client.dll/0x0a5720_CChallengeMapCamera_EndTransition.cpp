// src: called at the start of CChallengeMapCamera::MoveTo (client.dll:0xa4830)
#include "source2/client_countdown_timer_fraction.h"
#include "source2/client_dac_challenge_map_camera.h"

// client.dll:0xa5720
void CChallengeMapCamera::EndTransition() {
    if (m_MoveTimer.HasStarted() && m_MoveTimer.m_duration > 0.0f) {
        float flFraction = SmoothStep(GetElapsedFraction(m_MoveTimer));
        float flZoom = m_flStartZoom + (m_flEndZoom - m_flStartZoom) * flFraction;
        m_flTargetZoom = flZoom;
        m_flCurrentZoom = flZoom;
        m_vPosition = m_CurrentParams.m_vecTarget;
        m_MoveTimer.Invalidate();
        if (m_pArrivalEvent) {
            m_pArrivalEvent = nullptr;
            m_flArrivalEventDelay = -1.0f;
        }
    }
}
