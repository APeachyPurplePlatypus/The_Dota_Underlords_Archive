// src: public Source SDK 2013 gcsdk/workthreadpool.cpp (CWorkThreadPool::CWorkThreadPool); str "CWorkThreadPool::m_WorkThreadMutex"
#include "source2/gcsdk_p19.h"
#include "source2/gcsdk_util_p20.h"
#include "source2/tier1/cojobmgr.h"
#include "../client.dll/include/tslist_queue.h"

namespace GCSDK {

// server.dll:0xb57d20 / client.dll:0xaa4fc0 (346 B)
CWorkThreadPool::CWorkThreadPool(const char* pszName)
    : m_bStarted(false),
      m_MutexCompleted("CWorkThreadPool::m_MutexOnItemCompletedOrdered"),
      m_bOrdered(false),
      m_ulNextSeq(0),
      m_ulLastQueued(0),
      m_ulLastDispatched(0),
      m_bReservedB0(false),
      m_MutexThreads("CWorkThreadPool::m_WorkThreadMutex"),
      m_nRunningThreads(0),
      m_bExit(false),
      m_EventNewWorkItem(false),
      m_cEventSuppressed(0),
      m_bDynamicEnabled(false),
      m_bAllowDynamic(false),
      m_nMinThreads(0),
      m_pCallback(nullptr),
      m_pJobNotifyTarget(nullptr) {
    _V_strncpy(m_szName, pszName, sizeof(m_szName));
    m_ulNextThreadStart = Plat_TicksAfterMicroSecs(1);
    m_pQueued = new CWorkItemQueue;
    m_pCompleted = new CWorkItemQueue;
}

} // namespace GCSDK
