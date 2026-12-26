// tier1/cojobmgr.cpp: the coroutine job manager, the functions reconstructed so far in address order (one translation
// unit, as shipped: the frame functions expand CheckThreadID, the constructor takes the address of the less function).
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\tier1\\cojobmgr.cpp", "CCoJobMgr::CheckThreadID",
//      "m_unFrameFuncThreadID == unCurrentThread" (line 1647), "CCoJobMgr::BResumeSleepingJobs",
//      "CCoJobMgr::CheckForJobTimeouts", "CCoJobMgr::BResumeYieldingJobs", "Jobs/Coroutines";
//      mac552 __PRETTY_FUNCTION__ "void CCoJobMgr::CheckThreadID()".
// server.dll:0xbf43a0 JobSleepingLessFunc (12 B, leaf), 0xbefea0 constructor (748 B), 0xbf0190 destructor (968 B, 5 chunks),
// 0xbf0e70 BFrameFuncRunSleepingJobs (301 B), 0xbf0fa0 BFrameFuncRunYieldingJobs (297 B, 3 chunks), 0xbf14d0
// BFrameFuncRunJobs (582 B, 3 chunks), 0xbf1f90 CheckThreadID (86 B), 0xbf1ff0 GetCoJobManager (123 B; guess: name);
// client.dll twins 0xc0ba30, 0xc0bb60, 0xc0c090, 0xc0cb50, 0xc0cbb0.
// Area tier1: 14.29.30148 valve /Ob3 /fp:fast. The destructor has the shipped shape only with /Ob3 (member destructors
// expanded in place); every other function here compiles to the same bytes with or without the two flags.
#include "../../include/source2/tier1/cojobmgr.h"
#include "../../include/source2/tier0/vprof.h"

#define COJOBMGR_FILE "C:\\buildworker\\dac_rel_win64\\build\\src\\tier1\\cojobmgr.cpp"

// gcsdk jobmgr.cpp JobSleepingLessFunc: the job that wakes first is at the head of the queue.
static bool JobSleepingLessFunc(CCoJobMgr::JobSleeping_t const& lhs, CCoJobMgr::JobSleeping_t const& rhs)
{
    return lhs.m_SleepUntil.m_lTime > rhs.m_SleepUntil.m_lTime;
}

CCoJobMgr::CCoJobMgr()
    : m_QueueJobSleeping(0, 0, &JobSleepingLessFunc)
{
    m_bJobTimedOut = false;
    m_nCurrentYieldIteration = 0;
    m_bProfileJobs = false;
    m_cJobsFailed = 0;
    m_unFrameFuncThreadID = 0;
    m_ulFrameStat1 = 0;
    m_ulFrameStat2 = 0;
    m_cubDebugInfoUsed = 0;

    // init debug memory block
    if (g_pMemAlloc->GetDebugInfoSize())
        m_memDebugInfo.EnsureCapacity(g_pMemAlloc->GetDebugInfoSize());
}

CCoJobMgr::~CCoJobMgr()
{
    for (int i = 0; i < m_MapJob.MaxElement(); ++i) {
        if (!m_MapJob.IsValidIndex(i))
            continue;
        FUN_be9e50(m_MapJob[i]);
    }
}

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

// The first caller's thread becomes the frame-function thread; every later call must come from it.
void CCoJobMgr::CheckThreadID()
{
    uint32_t unCurrentThread = ThreadGetCurrentId();
    if (m_unFrameFuncThreadID == 0) {
        m_unFrameFuncThreadID = unCurrentThread;
        return;
    }
    AssertAt(m_unFrameFuncThreadID == unCurrentThread, COJOBMGR_FILE, 1647);
}

// The singleton: constructed on first use, destroyed at exit (atexit stub server.dll:0xc4ab30).
CCoJobMgr* GetCoJobManager()
{
    static CCoJobMgr s_CoJobMgr;
    return &s_CoJobMgr;
}
