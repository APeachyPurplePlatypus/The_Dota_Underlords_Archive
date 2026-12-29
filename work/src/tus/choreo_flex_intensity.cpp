// src: public Source SDK 2013 game/shared/choreoevent.cpp CFlexAnimationTrack::GetIntensityInternal;
//      server.dll:0xb04110, client.dll:0xa38df0 (509 B, 139 insns, 2-DLL twin)
#include "source2/choreo_event_ops_g15.h"

inline float CFlexAnimationTrack::GetFracIntensity(float time, int type) {
    CFlexTrackCurveData* pCurve = &m_Curves[type];
    if (m_pEvent && m_pEvent->HasEndTime() && time >= m_pEvent->m_flStartTime) {
        if (time > m_pEvent->m_flEndTime) {
            return pCurve->GetEdgeZeroValue(false);
        }
        time -= m_pEvent->m_flStartTime;
        float flVal = pCurve->GetEdgeZeroValue(true);
        if (m_pEvent && m_pEvent->HasEndTime()) {
            flVal = pCurve->GetIntensity(time);
        }
        return flVal;
    }
    return pCurve->GetEdgeZeroValue(true);
}

inline float CFlexAnimationTrack::GetMainIntensity(float time) {
    CFlexTrackCurveData* pMain = &m_Curves[0];
    float flVal;
    if (pMain->GetCount() == 0) {
        flVal = pMain->IsEdgeActive(true) ? pMain->GetZeroValue(true) : GetDefaultCurveValue();
    } else {
        flVal = GetFracIntensity(time, 0);
    }
    if (m_flMin != m_flMax) {
        flVal = m_flMin + flVal * (m_flMax - m_flMin);
    }
    return flVal;
}

float CFlexAnimationTrack::GetIntensityInternal(float time, int side) {
    float flVal = GetMainIntensity(time);
    float flScale = 1.0f;
    if (m_bCombo) {
        CFlexTrackCurveData* pCombo = &m_Curves[1];
        float flBalance = (pCombo->GetCount() == 0) ? 0.5f : GetFracIntensity(time, 1);
        if (side == 0) {
            if (flBalance > 0.5f) {
                flScale = (1.0f - flBalance) * 2.0f;
            }
        } else if (side == 1) {
            if (flBalance < 0.5f) {
                flScale = flBalance * 2.0f;
            }
        }
    }
    return flVal * flScale;
}
