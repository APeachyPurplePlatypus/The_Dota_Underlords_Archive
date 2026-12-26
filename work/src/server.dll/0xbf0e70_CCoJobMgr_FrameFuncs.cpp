// src: str "CCoJobMgr::BResumeSleepingJobs", "CCoJobMgr::CheckForJobTimeouts", "CCoJobMgr::BResumeYieldingJobs",
//      "Jobs/Coroutines", "CCoJobMgr::CheckThreadID" (inlined assert, cojobmgr.cpp line 1647).
// CheckThreadID (server.dll:0xbf1f90) has ONE definition, in 0xbf1f90_CCoJobMgr_CheckThreadID.cpp. Both sources are parts of
// the same shipped file (tier1/cojobmgr.cpp): this one includes the other so the three frame functions expand it, as
// the shipped translation unit did, and the out-of-line copy is still emitted from its own source.
// server.dll:0xbf0e70 / client.dll:0xc0ba30 (301 B), server.dll:0xbf0fa0 / client.dll:0xc0bb60 (297 B, 3 chunks),
// server.dll:0xbf14d0 / client.dll:0xc0c090 (582 B, 3 chunks). Area tier1.
#include "../../include/source2/tier1/cojobmgr.h"
#include "../../include/source2/tier0/vprof.h"

#include "0xbf1f90_CCoJobMgr_CheckThreadID.cpp"

bool CCoJobMgr::BFrameFuncRunSleepingJobs(CLimitTimer& limitTimer)
{
    CheckThreadID();

    bool bWorkRemaining;
    {
        VPROF_BUDGET("CCoJobMgr::BResumeSleepingJobs", "Jobs/Coroutines");
        bWorkRemaining = BResumeSleepingJobs(limitTimer);
    }
    {
        VPROF_BUDGET("CCoJobMgr::CheckForJobTimeouts", "Jobs/Coroutines");
        CheckForJobTimeouts(limitTimer);
    }

    m_JobStats.m_cJobsCurrent = m_MapJob.Count();
    return bWorkRemaining;
}

bool CCoJobMgr::BFrameFuncRunYieldingJobs(CLimitTimer& limitTimer)
{
    CheckThreadID();

    bool bWorkRemaining;
    {
        VPROF_BUDGET("CCoJobMgr::BResumeYieldingJobs", "Jobs/Coroutines");
        bWorkRemaining = BResumeYieldingJobs(m_ListJobsYielding, m_nCurrentYieldIteration++, limitTimer);
    }

    for (int i = 0; i < m_vecFrameFuncs.Count(); i++) {
        bWorkRemaining |= m_vecFrameFuncs[i].m_pFunc(limitTimer, m_vecFrameFuncs[i].m_pContext);
    }

    m_JobStats.m_cJobsCurrent = m_MapJob.Count();
    return bWorkRemaining;
}

bool CCoJobMgr::BFrameFuncRunJobs(uint64_t cMicroSecLimit, uint64_t cMicroSecFrame)
{
    CLimitTimer limitTimer;
    limitTimer.SetLimit(cMicroSecLimit);
    CJobTime::UpdateJobTime(cMicroSecFrame ? (int)cMicroSecFrame : k_cMicroSecPerShellFrame);

    bool bWorkRemaining = BFrameFuncRunSleepingJobs(limitTimer);
    bWorkRemaining |= BFrameFuncRunYieldingJobs(limitTimer);
    return bWorkRemaining;
}
