// tier1/cojob.cpp: the life cycle of the coroutine job class (the lock functions are in tier1_cojob_locks.cpp).
// server.dll / client.dll: 0xbe99b0 / 0xbfb5b0 AddPacketToList (228 B), 0xbe9aa0 / 0xbfb6a0 BRunProxy (249 B),
// 0xbe9ba0 / 0xbfb7a0 BYieldingWaitForMsg (123 B), 0xbe9e50 / 0xbfba50 DeleteJob (121 B), 0xbea030 / 0xbfbc40
// InitDebugInfo (357 B), 0xbea8a0 / 0xbfc4b0 Pause (123 B).
// Names and statement order follow the public gcsdk job.cpp (class CJob).
// Area tier1: 14.29.30148 valve /Ob3 /fp:fast.

#include "source2/tier1/cojob_name.h"

extern "C" __declspec(dllimport) void Coroutine_YieldToMain();                                 // src: imp:vstdlib.dll!Coroutine_YieldToMain
extern "C" __declspec(dllimport) void ThreadSleep(unsigned int nMilliseconds);                 // src: imp:tier0.dll!ThreadSleep

const uint64_t k_cMicroSecTaskGranularity = 50 * 1000;      // gcsdk name

void CCoJob::AddPacketToList(CCoJobNetPacket* pNetPacket)
{
    pNetPacket->AddRef();
    m_vecNetPackets.AddToTail(pNetPacket);
}

inline void CCoJob::WaitForWorkItemBlocking()
{
    if (m_pWaitingOnWorkItem && m_ePauseReason == k_EJobPauseReasonWorkItem) {
        m_pWaitingOnWorkItem->ForceTimeOut();
        while (m_pWaitingOnWorkItem->BIsRunning())
            ThreadSleep(25);
        m_pWaitingOnWorkItem = nullptr;
    }
}

void CCoJob::DeleteJob(CCoJob* pJob)
{
    pJob->WaitForWorkItemBlocking();
    delete pJob;
}

void CCoJob::BRunProxy(void* pvThis)
{
    CCoJob* pJob = (CCoJob*)pvThis;

    bool bJobReturn;
    if (pJob->m_bRunFromMsg) {
        if (uint32_t cMilliSec = GetCoJobManager()->GetMessageDelayMilliSec())
            GetCoJobManager()->BYieldingWaitTimeMilliSec(*pJob, cMilliSec);
        bJobReturn = pJob->BYieldingRunJobFromMsg(pJob->m_vecNetPackets.Head());
    } else {
        bJobReturn = pJob->BYieldingRunJob(pJob->m_pvStartParam);
    }

    pJob->m_unFlags &= ~k_ECoJobFlagFailed;
    pJob->m_unFlags |= (bJobReturn != true) ? k_ECoJobFlagFailed : 0;

    if (pJob->m_pJobsWaitingOnThis)
        GetCoJobManager()->WakeJobsWaitingOnJob(*pJob);

    DeleteJob(pJob);
}

bool CCoJob::BYieldingWaitForMsg(CCoJobNetPacket** ppNetPacket)
{
    *ppNetPacket = nullptr;
    CCoJobMgr& jobMgr = *GetCoJobManager();
    if (jobMgr.BYieldingWaitForMsg(*this)) {
        *ppNetPacket = m_vecNetPackets.Tail();
        if (uint32_t cMilliSec = GetCoJobManager()->GetMessageDelayMilliSec())
            GetCoJobManager()->BYieldingWaitTimeMilliSec(*this, cMilliSec);
        return true;
    }
    return false;
}

void CCoJob::InitDebugInfo()
{
    if (g_pMemAlloc->GetDebugInfoSize()) {
        m_memAllocStack.EnsureCapacity(g_pMemAlloc->GetDebugInfoSize());
        g_pMemAlloc->InitDebugInfo(m_memAllocStack.Base(), GetName(), 0);
    }

    if (!m_pJobType && !m_pchJobName[0])
        m_pchJobName = StripTypeNamePrefix(typeid(*this).raw_name());
}

void CCoJob::Pause()
{
    g_pJobCur = m_pJobPrev;

    m_FastTimerDelta.End();
    m_cyclecountTotal += m_FastTimerDelta.m_ulCycles;
    if (m_FastTimerDelta.GetMicroseconds() > k_cMicroSecTaskGranularity)
        m_unFlags |= k_ECoJobFlagLongInterYield;

    Coroutine_YieldToMain();
}
