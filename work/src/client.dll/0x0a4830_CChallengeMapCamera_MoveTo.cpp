// src: called by the world map's page with the place of a challenge
#include "source2/client_dac_challenge_map_camera.h"

const float k_flMinMoveDuration = 0.0001f; // guess: name

// client.dll:0xa4830
void CChallengeMapCamera::MoveTo(Vector vTarget, float flZoom, float flDelay, float flDuration, panorama::IUIEvent* pArrivalEvent, float flEventDelay) {
    flDuration = Max(flDuration, k_flMinMoveDuration);
    EndTransition();
    m_pArrivalEvent = pArrivalEvent;
    m_flArrivalEventDelay = flEventDelay;
    m_vStartPosition = m_vPosition;
    m_StartParams = m_BlendedParams;
    m_flStartZoom = m_flCurrentZoom;
    m_vEndPosition = vTarget;
    m_flEndZoom = flZoom;
    GetParams(vTarget, flZoom, &m_EndParams);
    m_MoveTimer.m_timestamp = ReadClientCurTime() + flDelay + flDuration;
    m_MoveTimer.m_duration = flDuration;
}
