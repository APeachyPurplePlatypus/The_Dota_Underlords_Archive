// tier1/cojobmgr.cpp: the functions of the coroutine job manager that work on single jobs.
// server.dll / client.dll: 0xbf0780 / 0xc0b340 AddFrameFunc (236 B),
// 0xbf1720 / 0xc0c2e0 BYieldingWaitForMsg (218 B), 0xbf1800 / 0xc0c3c0 BYieldingWaitTime (262 B),
// 0xbf2070 / 0xc0cc30 TerminateJobs (142 B).
// 0xbf0870 / 0xc0b430 AddToYieldList (277 B), 0xbf10d0 / 0xc0bc90 BResumeSleepingJobs (495 B),
// 0xbf4370 / 0xc0efd0 InsertJob (41 B), 0xbf43b0 / 0xc0f010 PauseJob (978 B), 0xbf4e70 / 0xc0fc70 RemoveJob (515 B),
// 0xbf5080 / 0xc0fe80 RemoveFrameFunc (131 B), 0xbf5180 / 0xc0ff80 WakeJobsWaitingOnJob (442 B),
// 0xbf4790 / 0xc0f3f0 CUtlPriorityQueue::PercolateDown (335 B), 0xbf48e0 / 0xc0f540 PercolateUp (203 B),
// 0xbf3c00 / 0xc0e860 CUtlHashMapLarge::InsertInternal of the time-out map (916 B),
// 0x9cb950 / 0x0ebbb0 and 0x1f7430 / 0xc0faa0 CUtlHashMapLarge::RemoveAt of the two job maps (487 B, 463 B).
// Area tier1: 14.29.30148 valve /Ob3 /fp:fast.

#include "source2/tier1/cojob.h"

extern "C" __declspec(dllimport) uint64_t Plat_RelativeTicks(); // src: imp:tier0.dll!Plat_RelativeTicks

extern "C" __declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int channelID, LoggingSeverity_t severity); // src: imp:tier0.dll!LoggingSystem_IsChannelEnabled
extern "C" __declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...);
extern int LOG_CONSOLE; // src: server.dll:0x127ca98, registered as "Console" at server.dll:0x685a0; public tier0/logging.h name

void CCoJobMgr::AddFrameFunc(bool (*pFunc)(CLimitTimer& limitTimer, void* pContext), void* pContext)
{
    FrameFunc_t& frameFunc = m_vecFrameFuncs[m_vecFrameFuncs.AddToTail()];
    frameFunc.m_pFunc = pFunc;
    frameFunc.m_pContext = pContext;
}

inline void CCoJobMgr::RemoveRunningJob(CCoJob& job)
{
    for (int i = m_vecJobsRunning.Count() - 1; i >= 0; --i) {
        if (m_vecJobsRunning[i].m_JobID != job.m_JobID)
            break;
        m_vecJobsRunning.Remove(i);
    }
}

bool CCoJobMgr::BYieldingWaitForMsg(CCoJob& job)
{
    RemoveRunningJob(job);
    PauseJob(job, k_EJobPauseReasonWaitingForMsg, nullptr);
    job.Pause();
    return !m_bJobTimedOut;
}

bool CCoJobMgr::BYieldingWaitTime(CCoJob& job, uint32_t cMicroSecSleep)
{
    JobSleeping_t jobSleeping;
    jobSleeping.m_JobID = job.m_JobID;
    jobSleeping.m_SleepUntil.SetFromJobTime(cMicroSecSleep);
    jobSleeping.m_StartSleep.SetToJobTime();
    m_QueueJobSleeping.Insert(jobSleeping);

    RemoveRunningJob(job);
    PauseJob(job, k_EJobPauseReasonSleepForTime, nullptr);
    job.Pause();
    return !m_bJobTimedOut;
}

void CCoJobMgr::TerminateJobs(int nReason)
{
    for (int i = 0; i < m_MapJob.MaxElement(); ++i) {
        if (!m_MapJob.IsValidIndex(i))
            continue;
        if (m_MapJob[i]->BShouldTerminate(nReason))
            CCoJob::DeleteJob(m_MapJob[i]);
    }
}

void CCoJobMgr::RemoveFrameFunc(bool (*pFunc)(CLimitTimer& limitTimer, void* pContext), void* pContext)
{
    for (int i = 0; i < m_vecFrameFuncs.Count(); ++i) {
        if (m_vecFrameFuncs[i].m_pFunc == pFunc && m_vecFrameFuncs[i].m_pContext == pContext) {
            m_vecFrameFuncs.Remove(i);
            return;
        }
    }
}

void CCoJobMgr::AddToYieldList(CCoJob& job)
{
    JobYielding_t jobYielding;
    jobYielding.m_JobID = job.GetJobID();
    jobYielding.m_nIteration = m_nCurrentYieldIteration;
    m_ListJobsYielding.AddToTail(jobYielding);
}

bool CCoJobMgr::BResumeSleepingJobs(CLimitTimer& limitTimer)
{
    while (m_QueueJobSleeping.Count()) {
        const JobSleeping_t& jobSleeping = m_QueueJobSleeping.ElementAtHead();
        if (jobSleeping.m_SleepUntil.m_lTime > CJobTime::sm_lTimeCur) {
            if (jobSleeping.m_StartSleep.CServerMicroSecsPassed() >= k_cMicroSecJobHeartbeat) {
                int iMap = m_MapJob.Find(jobSleeping.m_JobID);
                if (iMap != m_MapJob.InvalidIndex())
                    m_MapJob[iMap]->Heartbeat();
            }
            return false;
        }

        int iMap = m_MapJob.Find(jobSleeping.m_JobID);
        m_QueueJobSleeping.RemoveAtHead();
        if (iMap == m_MapJob.InvalidIndex())
            continue;

        CCoJob* pJob = m_MapJob[iMap];
        if (pJob->m_ePauseReason == k_EJobPauseReasonSleepForTime)
            pJob->Continue();
        if (Plat_RelativeTicks() >= limitTimer.m_lCycleLimit)
            break;
    }
    return m_QueueJobSleeping.Count() > 0;
}

inline bool CCoJobMgr::BShouldTerminateJob(CCoJob& job)
{
    for (int i = 0; i < m_vecNoTimeoutPauseReasons.Count(); ++i) {
        if (job.BShouldTerminate(m_vecNoTimeoutPauseReasons[i]))
            return true;
    }
    return false;
}

inline void CCoJobMgr::RemoveJobTimeout(int iTimeout)
{
    m_MapJobTimeoutsIndexByJobID.Remove(m_ListJobTimeouts[iTimeout].m_JobID);
    m_ListJobTimeouts.Remove(iTimeout);
}

inline void CCoJobMgr::RemoveSleepingJob(CCoJob& job)
{
    for (uint32_t i = 0; i < (uint32_t)m_QueueJobSleeping.Count(); ++i) {
        if (m_QueueJobSleeping.Element(i).m_JobID == job.GetJobID()) {
            m_QueueJobSleeping.RemoveAt(i);
            break;
        }
    }
}

// server.dll:0xbf1910 / client.dll:0xc0c4d0 (1658 B). Not identical yet: PercolateUp is expanded here, the shipped body
// calls it. It is the second caller of CUtlPriorityQueue::PercolateDown in this unit, as in the shipped module.
void CCoJobMgr::CheckForJobTimeouts(CLimitTimer& limitTimer)
{
    int cIter = 0;
    while (m_ListJobTimeouts.Head() != m_ListJobTimeouts.InvalidIndex()) {
        ++cIter;
        if (cIter > 1 && Plat_RelativeTicks() >= limitTimer.m_lCycleLimit)
            break;

        JobTimeout_t& jobTimeout = m_ListJobTimeouts[m_ListJobTimeouts.Head()];
        if (m_vecNoTimeoutPauseReasons.Count() == 0 && jobTimeout.m_timeTouched.CServerMicroSecsPassed() < k_cMicroSecJobHeartbeat)
            break;

        int iMap = m_MapJob.Find(jobTimeout.m_JobID);
        if (iMap != m_MapJob.InvalidIndex()) {
            CCoJob& job = *m_MapJob[iMap];
            if (job.m_STimeSwitched.m_lTime == jobTimeout.m_timePaused.m_lTime) {
                --jobTimeout.m_cHeartbeatsBeforeTimeout;
                job.Heartbeat();

                bool bTerminate = BShouldTerminateJob(job);
                if (!bTerminate && jobTimeout.m_cHeartbeatsBeforeTimeout > 0) {
                    jobTimeout.m_timeTouched.SetToJobTime();
                    m_ListJobTimeouts.LinkToTail(m_ListJobTimeouts.Head());
                    int iTimeout = m_MapJobTimeoutsIndexByJobID.Find(jobTimeout.m_JobID);
                    if (iTimeout != m_MapJobTimeoutsIndexByJobID.InvalidIndex())
                        m_MapJobTimeoutsIndexByJobID[iTimeout] = m_ListJobTimeouts.Tail();
                    continue;
                }

                m_MapJobTimeoutsIndexByJobID.Remove(jobTimeout.m_JobID);
                m_ListJobTimeouts.Remove(m_ListJobTimeouts.Head());

                switch (job.m_ePauseReason) {
                case k_EJobPauseReasonWaitingForMsg:
                    break;
                case k_EJobPauseReasonSleepForTime:
                    if (!bTerminate)
                        continue;
                    RemoveSleepingJob(job);
                    break;
                case k_EJobPauseReasonSQL:
                    if (!job.BCanSQLTimeout())
                        continue;
                    break;
                default:
                    continue;
                }

                if (job.m_ePauseReason == k_EJobPauseReasonWaitingForMsg) {
                    job.m_flagBits.m_bTimeoutNetMsg = true;
                } else {
                    if (!BShouldTerminateJob(job) && LoggingSystem_IsChannelEnabled(LOG_CONSOLE, LS_WARNING))
                        LoggingSystem_Log(LOG_CONSOLE, LS_WARNING, "job warning: Resuming job '%s (id: %lld)' due to timeout while paused for %s\n",
                            job.GetName(), job.GetJobID(), job.GetWaitDescription());
                    job.m_flagBits.m_bTimeoutOther = true;
                }

                ++m_JobStats.m_cJobsTimedOut;
                m_bJobTimedOut = true;
                job.Continue();
                m_bJobTimedOut = false;
                continue;
            }
            if (job.BJobNeedsToHeartbeat())
                job.Heartbeat();
        }

        m_MapJobTimeoutsIndexByJobID.Remove(jobTimeout.m_JobID);
        m_ListJobTimeouts.Remove(m_ListJobTimeouts.Head());
    }
}

void CCoJobMgr::PauseJob(CCoJob& job, int ePauseReason, const char* pchDetail)
{
    JobTimeout_t* pJobTimeout;
    int iMap = m_MapJobTimeoutsIndexByJobID.Find(job.GetJobID());
    if (iMap == m_MapJobTimeoutsIndexByJobID.InvalidIndex()) {
        int iTimeout = m_ListJobTimeouts.AddToTail();
        pJobTimeout = &m_ListJobTimeouts[iTimeout];
        m_MapJobTimeoutsIndexByJobID.Insert(job.GetJobID(), m_ListJobTimeouts.Tail());
    } else {
        int& iTimeout = m_MapJobTimeoutsIndexByJobID[iMap];
        m_ListJobTimeouts.LinkToTail(iTimeout);
        iTimeout = m_ListJobTimeouts.Tail();
        pJobTimeout = &m_ListJobTimeouts[iTimeout];
    }

    pJobTimeout->m_JobID = job.GetJobID();
    pJobTimeout->m_timePaused.SetToJobTime();
    pJobTimeout->m_timeTouched.SetToJobTime();
    job.SetPauseReason(ePauseReason, pchDetail);

    if (ePauseReason == k_EJobPauseReasonWorkItem) {
        pJobTimeout->m_cHeartbeatsBeforeTimeout = k_cJobHeartbeatsBeforeTimeoutWorkItem;
        return;
    }
    uint32_t cHeartbeats;
    if (ePauseReason == k_EJobPauseReasonSQL)
        cHeartbeats = (uint32_t)(job.GetSQLTimeoutMicroSec() / k_cMicroSecJobHeartbeat);
    else
        cHeartbeats = job.CHeartbeatsBeforeTimeout();
    if (cHeartbeats == 0)
        cHeartbeats = k_cJobHeartbeatsBeforeTimeoutDefault;
    pJobTimeout->m_cHeartbeatsBeforeTimeout = cHeartbeats;
}

void CCoJobMgr::InsertJob(CCoJob& job)
{
    m_MapJob.Insert(job.GetJobID(), &job);
}

void CCoJobMgr::RemoveJob(CCoJob& job)
{
    RemoveRunningJob(job);
    m_MapJob.Remove(job.GetJobID());
    AccumulateStatsOfJob(job);

    ++m_JobStats.m_cJobsTotal;
    if (job.m_flagBits.m_bJobFailed)
        ++m_JobStats.m_cJobsFailed;

    uint64_t ulJobDuration = job.m_STimeStarted.CServerMicroSecsPassed();
    m_JobStats.m_flSumJobTimeMicrosec += ulJobDuration;
    if (ulJobDuration > m_JobStats.m_unMaxJobTimeMicrosec)
        m_JobStats.m_unMaxJobTimeMicrosec = ulJobDuration;
}

void CCoJobMgr::WakeJobsWaitingOnJob(CCoJob& job)
{
    CCoJob* pWaitingJob = job.m_pJobsWaitingOnThis;
    if (!pWaitingJob)
        return;

    job.m_pJobsWaitingOnThis = nullptr;
    do {
        if (pWaitingJob->m_ePauseReason != k_EJobPauseReasonJob || pWaitingJob->m_ulWaitJobID != job.GetJobID())
            break;
        CCoJob* pNextJob = pWaitingJob->m_pNextWaitingJob;
        pWaitingJob->m_pNextWaitingJob = nullptr;
        pWaitingJob->m_ulWaitJobID = k_ulInvalidJobID;
        AddToYieldList(*pWaitingJob);
        pWaitingJob->SetPauseReason(k_EJobPauseReasonYield, "WakeDependentJobFinished");
        pWaitingJob = pNextJob;
    } while (pWaitingJob);
}

// The profile map is keyed by the job name pointer: server.dll:0xbf4d40 / client.dll:0xc0f860 (301 B).
template void CUtlHashMapLarge<const char*, CCoJobMgr::JobProfileStats_t>::RehashNodesInBucket(int iBucketSrc);
