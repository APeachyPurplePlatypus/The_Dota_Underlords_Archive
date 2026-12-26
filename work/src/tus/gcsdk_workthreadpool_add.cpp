// src: public Source SDK 2013 gcsdk/workthreadpool.cpp (CWorkThreadPool::AddWorkItem); str "ThreadingMain", "SetEvent()"
#include "source2/gcsdk_p19.h"
#include "source2/tier0/vprof.h"
#include "source2/tier1/cojobmgr.h"
#include "../server.dll/include/w203_tslist.h"

namespace GCSDK {

const int k_nWorkItemsPerThread = 12;             // guess: name
const uint64_t k_cMicroSecThreadStart = 250000;   // guess: name

// server.dll:0xb58590 / client.dll:0xaa5830 (323 B)
bool CWorkThreadPool::AddWorkItem(CWorkItem* pWorkItem) {
    if (m_bExit) {
        return false;
    }

    if (m_bAllowDynamic && m_vecWorkThreads.Count() < m_nMinThreads) {
        int cQueued = m_pQueued->Count();
        int cThreads = m_vecWorkThreads.Count();
        if (cThreads < 1 || cThreads * k_nWorkItemsPerThread < cQueued + 1) {
            if (cThreads < 2 || Plat_RelativeTicks() >= m_ulNextThreadStart) {
                if (BStartOneThread()) {
                    m_ulNextThreadStart = Plat_TicksAfterMicroSecs(k_cMicroSecThreadStart);
                }
            }
        }
    }
    if (m_vecWorkThreads.Count() == 0) {
        return false;
    }

    pWorkItem->AddRef();
    pWorkItem->m_ulSeq = ++m_ulNextSeq;
    m_pQueued->PushItem(pWorkItem);
    if (!m_bDynamicEnabled && m_cEventSuppressed == 0) {
        VPROF_BUDGET("SetEvent()", "ThreadingMain");
        m_EventNewWorkItem.Set();
    }
    return true;
}

} // namespace GCSDK
