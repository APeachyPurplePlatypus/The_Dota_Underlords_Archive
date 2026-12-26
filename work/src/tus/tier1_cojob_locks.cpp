// tier1/cojob.cpp: the lock functions of the coroutine job class.
// server.dll:0xbea1a0 / client.dll:0xbfbdb0 PassLockToJob (393 B), 0xbea330 / 0xbfbf40 ReleaseLocks (440 B),
// 0xbea5d0 / 0xbfc1e0 UnsetLock (714 B).
// Area tier1: 14.29.30148 valve /Ob3 /fp:fast. Function names follow the public gcsdk CJob.

#include "source2/tier1/cojob_name.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp:tier0.dll!Warning
extern "C" __declspec(dllimport) uint64_t Plat_GetTime();             // src: imp:tier0.dll!Plat_GetTime

const int64_t k_cMicroSecLockHeldAlert = 10 * 1000 * 1000; // guess: name

// guess: the two names. Long-held lock messages are limited to a few per second.
static uint64_t s_ulLockHeldMessageSecond;
static int s_cLockHeldMessages;
const int k_cLockHeldMessagesPerSecond = 5; // guess: name

static int CountLockHeldMessage() // guess: name
{
    uint64_t ulNow = Plat_GetTime();
    if (ulNow > s_ulLockHeldMessageSecond) {
        s_ulLockHeldMessageSecond = ulNow;
        s_cLockHeldMessages = 0;
    }
    return ++s_cLockHeldMessages;
}

void CCoJob::PassLockToJob(CCoJob* pNewJob, CCoLock* pLock)
{
    pLock->m_pJobToNotifyLock = pNewJob->m_pJobToNotifyLock;
    if (!pLock->m_pJobToNotifyLock)
        pLock->m_ppJobToNotifyTail = nullptr;
    pNewJob->m_pJobToNotifyLock = nullptr;
    pLock->m_nWaitingCount--;

    UnsetLock(pLock);

    if (pNewJob->m_ePauseReason == k_EJobPauseReasonWaitingForLock && pNewJob->m_pWaitingOnLock == pLock) {
        pNewJob->SetLock(pLock, pNewJob->m_pWaitingOnLockFilename, pNewJob->m_waitingOnLockLine);
        CoJobMgr_WakeGotLock(GetCoJobManager(), pNewJob);
    } else {
        Warning("Job passed lock it wasn't waiting for. Job: %s, Lock: %s %s(%d), Paused for %s, Waiting on %s\n",
            pNewJob->GetName(), pLock->GetName(), pLock->m_pFilename, pLock->m_nLine, pNewJob->GetWaitDescription(),
            m_pWaitingOnLock ? m_pWaitingOnLock->GetName() : "none");
    }
}

void CCoJob::ReleaseLock(CCoLock* pLock, const char* pchFilename, int nLine)
{
    if (!pLock)
        return;

    if (pLock->m_pJob != this) {
        Warning("Job %s trying to release lock %s at %s(%d) though the lock is held by %s\n",
            GetName(), pLock->GetName(), pchFilename, nLine, pLock->m_pJob ? pLock->m_pJob->GetName() : "[none]");
        return;
    }

    pLock->m_nRefCount = 0;
    if (pLock->m_pJobToNotifyLock) {
        PassLockToJob(pLock->m_pJobToNotifyLock, pLock);
        m_pJobToNotifyLock = nullptr;
    } else {
        UnsetLock(pLock);
        pLock->m_ppJobToNotifyTail = nullptr;
    }
}

void CCoJob::ReleaseLocks()
{
    for (int i = m_vecLocks.Count() - 1; i >= 0; --i)
        ReleaseLock(m_vecLocks[i], "C:\\buildworker\\dac_rel_win64\\build\\src\\tier1\\cojob.cpp", 984);
    m_vecLocks.RemoveAll();
}

void CCoJob::UnsetLock(CCoLock* pLock)
{
    pLock->m_pJob = nullptr;

    if (pLock->GetMicroSecondsSinceLock() >= k_cMicroSecLockHeldAlert) {
        m_unFlags |= k_ECoJobFlagHeldLockTooLong;
        int cMessages = CountLockHeldMessage();
        if (pLock->m_pJobToNotifyLock) {
            pLock->m_pJobToNotifyLock->m_unFlags |= k_ECoJobFlagWaitedForLockTooLong;
            if (cMessages <= k_cLockHeldMessagesPerSecond)
                Warning("Job of type %s held lock %s for %.2f seconds while job of type %s was waiting in %s:%d\n",
                    GetName(), pLock->GetName(), pLock->GetMicroSecondsSinceLock() * 0.000001,
                    pLock->m_pJobToNotifyLock->GetName(), pLock->m_pFilename, pLock->m_nLine);
        } else if (cMessages <= k_cLockHeldMessagesPerSecond) {
            Warning("Job of type %s held lock %s for %.2f seconds in %s:%d\n",
                GetName(), pLock->GetName(), pLock->GetMicroSecondsSinceLock() * 0.000001, pLock->m_pFilename, pLock->m_nLine);
        }
    }

    m_vecLocks.FindAndRemove(pLock);
}
