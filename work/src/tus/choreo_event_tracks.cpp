// src: public Source SDK 2013 game/shared/choreoevent.cpp RemoveAllTracks / RemoveFlexAnimationTrack; server.dll:0xb04e40,
//      client.dll:0xa39520 (the track array at +0x128 and the deleting destructor in slot 6 of CFlexAnimationTrack)
#include "source2/choreo_event_ops_g15.h"

inline CFlexAnimationTrack* CChoreoEventController::GetFlexAnimationTrack(int nIndex) {
    if (nIndex < 0 || nIndex >= GetNumFlexAnimationTracks()) {
        return nullptr;
    }
    return m_FlexAnimationTracks[nIndex];
}

inline void CChoreoEventController::RemoveFlexAnimationTrack(int nIndex) {
    CFlexAnimationTrack* pTrack = GetFlexAnimationTrack(nIndex);
    if (!pTrack) {
        return;
    }
    m_FlexAnimationTracks.Remove(nIndex);
    delete pTrack;
}

void CChoreoEventController::RemoveAllTracks() {
    while (GetNumFlexAnimationTracks() > 0) {
        RemoveFlexAnimationTrack(0);
    }
}
