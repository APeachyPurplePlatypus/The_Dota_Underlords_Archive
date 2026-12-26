// src: public Source SDK 2013 game/shared/choreoevent.cpp SetEndTime / OnEndTimeChanged (server.dll:0xb052e0), FindAbsoluteTag
//      (0xb03b10), SetUsingRelativeTag (0xb056d0) and SnapTimes (0xb05780); the links
//      between parent and child events (server.dll:0xb04ed0, 0xb068d0) are new in Source 2, names are guesses

#include "source2/choreo_event_ops_g15.h"

static const float CHOREO_NO_END_TIME = -1.0f;

CFlexAnimationTrack* CChoreoEventController::GetFlexAnimationTrack(int nIndex) {
    if (nIndex < 0 || nIndex >= GetNumFlexAnimationTracks()) {
        return nullptr;
    }
    return m_FlexAnimationTracks[nIndex];
}

void CFlexAnimationTrack::Resort() {
    for (int nCurve = 0; nCurve < 2; nCurve++) {
        m_Curves[nCurve].Resort();
    }
}

void CChoreoEventController::OnEndTimeChanged() {
    int nTracks = GetNumFlexAnimationTracks();
    for (int i = 0; i < nTracks; i++) {
        CFlexAnimationTrack* pTrack = GetFlexAnimationTrack(i);
        if (!pTrack) {
            continue;
        }
        pTrack->Resort();
    }
}

void CChoreoEventController::SetEndTime(float flEndTime) {
    bool bChanged = m_flEndTime != flEndTime;

    m_flEndTime = flEndTime;

    if (flEndTime != CHOREO_NO_END_TIME) {
        if (m_flEndTime < m_flStartTime) {
            m_flEndTime = m_flStartTime;
        }
        if (bChanged) {
            OnEndTimeChanged();
        }
    }
}

void CChoreoEventController::ClearParentEvent() {
    if (m_nParentEventId != 0 && m_pScene) {
        CChoreoEventController* pParent = m_pScene->FindEventById(m_nParentEventId);
        if (pParent && pParent->m_ChildEvents.Count() != 0) {
            pParent->m_ChildEvents.FindAndRemove(this);
        }
    }
    m_nParentEventId = 0;
}

CEventAbsoluteTag* CChoreoEventController::FindAbsoluteTag(AbsoluteTagType_t nType, const char* pszTagName) {
    for (int i = 0; i < m_AbsoluteTags[nType].Count(); i++) {
        CEventAbsoluteTag* pTag = &m_AbsoluteTags[nType][i];
        if (!pTag) {
            continue;
        }
        if (V_stricmp_fast(pTag->GetName(), pszTagName) == 0) {
            return pTag;
        }
    }
    return nullptr;
}

void CChoreoEventController::SetUsingRelativeTag(bool bUsesTag, const char* pszTagName, const char* pszWavName) {
    m_bUsesTag = bUsesTag;
    if (pszTagName) {
        m_TagName = pszTagName;
    } else {
        m_TagName.Set("");
    }
    if (pszWavName) {
        m_TagWavName = pszWavName;
    } else {
        m_TagWavName.Set("");
    }
}

float CChoreoEventController::SnapTime(float flTime) {
    if (!m_pScene) {
        return flTime;
    }
    return m_pScene->SnapTime(flTime);
}

void CChoreoEventController::SnapTimes() {
    if (HasEndTime() && !IsFixedLength()) {
        m_flEndTime = SnapTime(m_flEndTime);
    }

    float flOldStart = m_flStartTime;
    m_flStartTime = SnapTime(m_flStartTime);

    // the end time of a fixed length event is moved by the same distance instead
    if (IsFixedLength()) {
        float flDelta = m_flStartTime - flOldStart;
        m_flEndTime += flDelta;
    }
}
