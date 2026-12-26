// src: public Source SDK 2013 game/shared/choreoevent.cpp CChoreoEvent::OffsetTime
//      server.dll:0xb04ba0 / client.dll:0xa39280 (134 B x 2, 3 chunks); in Source 2 child events move too

#include "source2/choreo_event_ops_g15.h"

void CChoreoEventController::OffsetTime(float flDelta) {
    if (HasEndTime()) {
        m_flEndTime += flDelta;
    }
    m_flStartTime += flDelta;

    if (m_ChildEvents.Count() > 0) {
        int i = 0;
        do {
            m_ChildEvents[i]->OffsetTime(flDelta);
            i++;
        } while (i < m_ChildEvents.Count());
    }
}
