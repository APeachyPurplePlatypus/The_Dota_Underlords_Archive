// src: public Source SDK 2013 game/shared/choreoevent.cpp CChoreoEvent::PreventTagOverlap
//      (server.dll:0xb04c30, client.dll:0xa39310)

#include "source2/choreo_event_ops_g15.h"

template <class T>
static inline T Min(T a, T b) {
    return a < b ? a : b;
}
template <class T>
static inline T Max(T a, T b) {
    return a > b ? a : b;
}

bool CChoreoEventController::PreventTagOverlap() {
    bool bHadOverlap = false;

    float flMinStep = 0.01f;
    float flMinFraction = 1.0f;

    int nCount = m_AbsoluteTags[PLAYBACK].Count();
    for (int i = nCount - 1; i >= 0; i--) {
        CEventAbsoluteTag* pTag = &m_AbsoluteTags[PLAYBACK][i];
        if (pTag->GetPercentage() > flMinFraction) {
            pTag->SetPercentage(flMinFraction);
            flMinStep = Min<double>(0.01, flMinFraction / (i + 1));
            bHadOverlap = true;
        } else {
            flMinFraction = pTag->GetPercentage();
        }
        flMinFraction = Max<float>(flMinFraction - flMinStep, 0);
    }

    return bHadOverlap;
}
