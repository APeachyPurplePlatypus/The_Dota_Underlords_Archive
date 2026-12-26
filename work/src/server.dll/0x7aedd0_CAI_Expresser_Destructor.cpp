// src: RTTI .?AVCAI_Expresser@@; public Source SDK game/server/ai_speech.cpp ~CAI_Expresser and tier1/utldict.h
// server.dll: ~CAI_Expresser 0x7aedd0 and the Purge of the tree of CUtlDict<ConceptHistory_t, int> 0x7e3460. RemoveAll of that
// dictionary (0x7e2330, 295 B) is defined here because it is the other caller of Purge.
#include "../../include/source2/ai_speech.h"
#include "../../include/source2/server_response_queue_manager.h"

template <class T, class I>
void CUtlDict<T, I>::RemoveAll() {
    I index = m_Elements.FirstInorder();
    while (index != m_Elements.InvalidIndex()) {
        g_pMemAlloc->Free((void*)m_Elements.Key(index));
        index = m_Elements.NextInorder(index);
    }
    m_Elements.Purge();
}

CAI_Expresser::~CAI_Expresser() {
    m_ConceptHistories.Purge();

    if (GetOuter()) {
        CResponseQueue* pQueue = g_ResponseQueueManager.GetQueue();
        if (pQueue)
            pQueue->RemoveExpresserHost(this);
    }
}
