// tier1/cojob.cpp: CCoJob::Continue (server.dll:0xbe9c80, 453 B).
// Names and statement order follow the public gcsdk job.cpp (class CJob::Continue).
// Area tier1: 14.29.30148 valve /Ob3 /fp:fast.

#include "source2/tier1/cojob_name.h"
#include "source2/tier0/vprof.h"

extern "C" __declspec(dllimport) bool Coroutine_Continue(int hCoroutine, const char* pszName); // src: imp:vstdlib.dll!Coroutine_Continue

void CCoJob::Continue()
{
    m_pJobPrev = g_pJobCur;
    g_pJobCur = this;

    m_FastTimerDelta.Start();
    m_STimeSwitched.SetToJobTime();
    if (m_STimeNextHeartbeat.CServerMicroSecsPassed() >= 0)
        m_STimeNextHeartbeat.SetFromJobTime(k_cMicroSecJobHeartbeat);

    ++GetCoJobManager()->m_JobStats.m_cTimeslices;

    m_ePauseReason = k_EJobPauseReasonNone;
    m_pchPauseDetail = nullptr;

    void* pvDebugInfo = GetCoJobManager()->GetMainMemoryDebugInfo();
    g_pMemAlloc->SaveDebugInfo(pvDebugInfo);
    g_pMemAlloc->RestoreDebugInfo(m_memAllocStack.Base());

    bool bJobReturn;
    if (g_VProfCurrentProfile.m_nEnabled != 0) {
        const char* pszName = GetName();
        if (g_VProfCurrentProfile.m_nEnabled != 0) {
            g_VProfCurrentProfile.EnterScope(pszName, 0, "Jobs/Coroutines", false, 4);
            bJobReturn = Coroutine_Continue(m_hCoroutine, "");
            g_VProfCurrentProfile.ExitScope();
        } else {
            bJobReturn = Coroutine_Continue(m_hCoroutine, "");
        }
    } else {
        bJobReturn = Coroutine_Continue(m_hCoroutine, "");
    }

    if (bJobReturn)
        g_pMemAlloc->SaveDebugInfo(m_memAllocStack.Base());
    g_pMemAlloc->RestoreDebugInfo(pvDebugInfo);
}
