// src: disasm server.dll / client.dll CChoreoChannel::RemoveEvent & out-of-line CUtlVectorAutoPurge<T*> destructor
#include "source2/choreo_and_autodelete_g17.h"

void CChoreoChannelEventList::RemoveEvent(IChoreoChannelEvent* pEvent) {
    for (int i = m_Events.Count() - 1; i >= 0; --i) {
        if (m_Events[i] == pEvent) {
            m_Events.ShiftElementsLeft(i, 1);
            --m_Events.m_Size;
        }
    }
    if (pEvent) {
        pEvent->Destroy(1);
    }
}

template CUtlVectorAutoPurge<SharedOwnedPair16_t*>::~CUtlVectorAutoPurge();
