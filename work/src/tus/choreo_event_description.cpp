// src: public Source SDK 2013 game/shared/choreoevent.cpp CChoreoEvent::GetDescription, RescaleGestureTimes
//      (server.dll:0xb03dc0, 0xb04fc0) and the copy of the event list at +0x198 (server.dll:0xb03f60)

#include "source2/choreo_event_ops_g15.h"
#include "source2/tier1/fmtstr.h"

// src: public SDK mathlib.h fpmin / fpmax
static inline float fpmin(float a, float b) { return a < b ? a : b; }
static inline float fpmax(float a, float b) { return a > b ? a : b; }

const char* CChoreoEventController::NameForType(int nType) {
    if (nType < 0 || nType >= NUM_TYPES) {
        return g_ChoreoEventNameTable[0].m_pszName;
    }
    return g_ChoreoEventNameTable[nType].m_pszName;
}

CUtlString CChoreoEventController::GetDescription() const {
    CUtlString description;
    if (!m_pActor) {
        description.Format("global %s", m_Name.Get());
    } else {
        description.Format("%s : %s : %s -- %s \"%s\"", m_pActor->GetName(), m_pChannel->GetName(), m_Name.Get(),
                           NameForType(m_nEventType), m_Parameters.Get());
        if (m_nEventType == EXPRESSION) {
            CFmtStr parameters2(" \"%s\"", m_Parameters2.Get());
            description += parameters2.Get();
        }
    }
    return description;
}

void CChoreoEventController::AppendRelatedEvents(CUtlVector<CChoreoEventController*>& vecEvents) const {
    int nCount = m_RelatedEvents.Count();
    for (int i = 0; i < nCount; i++) {
        vecEvents.AddToTail(m_RelatedEvents[i]);
    }
}

void CChoreoEventController::RescaleGestureTimes(float flNewStart, float flNewEnd, bool bMaintainAbsoluteTagPositions) {
    if (m_nEventType != GESTURE) {
        return;
    }

    // Did it actually change
    if (flNewStart == m_flStartTime && flNewEnd == m_flEndTime) {
        return;
    }

    float flNewDuration = flNewEnd - flNewStart;

    float dt = 0.0f;
    // If the end is moving, leave tags stay where they are (dt == 0.0f)
    if (flNewStart != m_flStartTime) {
        // Otherwise, if the new start is later, then tags need to be shifted backwards
        dt -= (flNewStart - m_flStartTime);
    }

    if (bMaintainAbsoluteTagPositions) {
        int nCount = m_AbsoluteTags[PLAYBACK].Count();
        for (int i = 0; i < nCount; i++) {
            CEventAbsoluteTag* pTag = &m_AbsoluteTags[PLAYBACK][i];

            float flTagTime = pTag->GetPercentage() * GetDuration();
            flTagTime += dt;

            flTagTime = fpmin(fpmax(flTagTime / flNewDuration, 0.0f), 1.0f);

            pTag->SetPercentage(flTagTime);
        }
    }
}
