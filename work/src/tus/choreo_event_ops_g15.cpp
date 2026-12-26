// src: disasm server.dll & client.dll CChoreoEvent / CChoreoEventRamp / CFlexAnimationTrack operations (7 pairs = 14 rows)
#include "source2/choreo_event_ops_g15.h"

int32_t ChoreoEventNameToType(const char* pszName) {
    for (int i = 0; i < 20; ++i) {
        const ChoreoEventNameEntry_t* pEntry = &g_ChoreoEventNameTable[i];
        if (V_stricmp_fast(pszName, pEntry->m_pszName) == 0) {
            return pEntry->m_nType;
        }
    }
    return 0;
}

float CChoreoEventRamp::GetAbsoluteTime() const {
    ChoreoRampOwner_t* pOwner = m_pOwner;
    if (!pOwner) {
        return 0.0f;
    }
    float flStart = pOwner->m_flStartTime;
    return flStart + pOwner->GetDuration() * m_flRelativeTime;
}

void CChoreoEventController::DispatchStop(IChoreoEventDispatch* pCallback, void* pScene, float flCurrentTime) {
    if (pCallback) {
        pCallback->OnEventStop(flCurrentTime, pScene, this);
    }
    m_nStateFlags &= ~0x10;
}

void CChoreoEventController::AddTag(const char* pszName, float flFraction) {
    ChoreoEventTag_t tag;
    tag.m_Name.Set(pszName);
    tag.m_flFraction = flFraction;
    tag.m_pOwner = this;
    ChoreoTagVector_AddToTail(&m_Tags, tag);
}

float CChoreoEventController::GetIntensity(float flTime) const {
    float flParent = 1.0f;
    if (m_pScene) {
        flParent = m_pScene->m_Ramp.GetIntensity(flTime);
    }
    return m_Ramp.GetIntensity(flTime - m_flStartTime) * flParent;
}

void CFlexAnimationTrackCurveOps::SetCurveActive(bool bRightEdge, bool bActive) {
    int32_t nEdge = bRightEdge ? 0 : 1;
    for (int32_t i = 0; static_cast<uint32_t>(i) < 2u; ++i) {
        FlexTrackCurve_GetEdge(&m_Curves[i], nEdge)->m_bActive = bActive;
    }
}

void CFlexAnimationTrackCurveOps::SetCurveParams(bool bRightEdge, int32_t nType, float flZeroValue) {
    int32_t nEdge = bRightEdge ? 0 : 1;
    for (int32_t i = 0; static_cast<uint32_t>(i) < 2u; ++i) {
        FlexTrackCurve_GetEdge(&m_Curves[i], nEdge)->m_nType = static_cast<int16_t>(nType);
        FlexTrackCurve_GetEdge(&m_Curves[i], nEdge)->m_flZeroValue = flZeroValue;
    }
}
