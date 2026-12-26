#pragma once
// src: RTTI .?AVCCoJob@@ (server.dll, client.dll); str "C:\buildworker\dac_rel_win64\build\src\tier1\cojob.cpp",
//      "Job of type %s held lock %s for %.2f seconds while job of type %s was waiting in %s:%d",
//      "Job %s trying to release lock %s at %s(%d) though the lock is held by %s".
// tier1 coroutine job and its lock object (the tier1 successors of the public gcsdk CJob / CLock).
// Member names follow the public gcsdk job.h spelling where the shipped use agrees with it; `// guess:` otherwise.

#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include <typeinfo>

#include "cojobmgr.h"

extern "C" __declspec(dllimport) uint64_t Plat_GetCPUFrequency(); // src: imp:tier0.dll!Plat_GetCPUFrequency

class CCoJob;

// gcsdk CLock; layout from server.dll:0xbea5d0, 0xbea1a0, 0xbea330 and FormatLockDesc's caller 0xbe9f30.
class CCoLock {
public:
    virtual const char* FormatName() = 0; // slot 0, guess: name; builds the text cached at +0x28

    const char* GetName() {
        if (!m_pchConstStr) {
            if (!m_strName)
                m_strName = FormatName();
            return m_strName;
        }
        return m_pchConstStr;
    }
    int64_t GetMicroSecondsSinceLock() const { return CJobTime::sm_lTimeCur - m_sTimeAcquired.m_lTime; }

    CCoJob* m_pJob;               // +0x08 job holding the lock
    CCoJob* m_pJobToNotifyLock;   // +0x10 next job waiting for it
    CCoJob** m_ppJobToNotifyTail; // +0x18 guess: name and type; cleared with the waiting list
    const char* m_pchConstStr;    // +0x20
    const char* m_strName;        // +0x28 guess: name; cached result of FormatName
    int32_t m_nRefCount;          // +0x30
    int32_t m_nWaitingCount;      // +0x34
    CJobTime m_sTimeAcquired;     // +0x38
    uint64_t m_ulUnused40;        // +0x40 guess: not touched by the functions studied
    const char* m_pFilename;      // +0x48
    int32_t m_nLine;              // +0x50
};
static_assert(offsetof(CCoLock, m_pJobToNotifyLock) == 0x10, "CCoLock::m_pJobToNotifyLock");
static_assert(offsetof(CCoLock, m_sTimeAcquired) == 0x38, "CCoLock::m_sTimeAcquired");
static_assert(offsetof(CCoLock, m_nLine) == 0x50, "CCoLock::m_nLine");

// gcsdk IMsgNetPacket: reference counted, destroyed through slot 0 once OnFinalRelease agrees (server.dll:0xbe97d0).
class CCoJobNetPacket { // guess: name
public:
    virtual ~CCoJobNetPacket();
    virtual bool OnFinalRelease(); // slot 1

    void AddRef() { _InterlockedIncrement(&m_cRefCount); }
    void Release()
    {
        if (_InterlockedDecrement(&m_cRefCount) == 0 && OnFinalRelease())
            delete this;
    }

    // volatile: interlocked reference count (server.dll:0xbe97dd `lock xadd`)
    volatile long m_cRefCount; // +0x08
};

// gcsdk CWorkItem (workthreadpool.h): the members a job reads while it waits for one (server.dll:0xbe9e59).
class CCoWorkItem { // guess: class name; member names gcsdk
public:
    virtual ~CCoWorkItem();

    void ForceTimeOut() { m_jobtimeTimeout.SetFromJobTime(-1); }
    bool BIsRunning() const { return m_bRunning; }

    JobID_t m_JobID;           // +0x08 guess: not read here
    uint64_t m_ulSequence;     // +0x10 guess: not read here
    uint64_t m_ulUnused18;     // +0x18 guess: not read here
    bool m_bResubmit;          // +0x20 guess: not read here
    // volatile: set by the worker thread, polled in a sleep loop (server.dll:0xbe9e90)
    volatile bool m_bRunning;  // +0x21
    CJobTime m_jobtimeTimeout; // +0x28
};
static_assert(offsetof(CCoWorkItem, m_bRunning) == 0x21, "CCoWorkItem::m_bRunning");
static_assert(offsetof(CCoWorkItem, m_jobtimeTimeout) == 0x28, "CCoWorkItem::m_jobtimeTimeout");

// public tier0/fasttimer.h: a time-stamp counter span.
class CCoJobTimer { // guess: name (gcsdk CFastTimer)
public:
    CCoJobTimer() : m_ulCycles(0) {}
    explicit CCoJobTimer(uint64_t ulCycles) : m_ulCycles(ulCycles) {}
    void Start() { m_ulCycles = __rdtsc(); }
    void End() { m_ulCycles = __rdtsc() - m_ulCycles; }
    uint64_t GetMicroseconds() const
    {
        uint64_t ulFrequency = Plat_GetCPUFrequency(); // the cycle count is read after this call (server.dll:0xbea8d5)
        return m_ulCycles / ulFrequency * 1000000 + m_ulCycles % ulFrequency * 1000000 / ulFrequency;
    }

    uint64_t m_ulCycles;
};

enum ECoJobFlags { // guess: enum and value names
    k_ECoJobFlagFailed = 0x1,
    k_ECoJobFlagHeldLockTooLong = 0x4,
    k_ECoJobFlagWaitedForLockTooLong = 0x8,
    k_ECoJobFlagLongInterYield = 0x20,
};

enum ECoJobPauseReason { // guess: names; values index the pause text table read at server.dll:0xbe9f30
    k_EJobPauseReasonNone = 0,
    k_EJobPauseReasonNotStarted = 1,
    k_EJobPauseReasonWaitingForMsg = 2,
    k_EJobPauseReasonSleepForTime = 3,
    k_EJobPauseReasonWaitingForLock = 4, // "waiting for lock"
    k_EJobPauseReasonYield = 5,
    k_EJobPauseReasonSQL = 6, // "SQL"
    k_EJobPauseReasonWorkItem = 7,
    k_EJobPauseReasonJob = 8, // "job"
};

// Heartbeats a paused job may miss (gcsdk names).
const uint32_t k_cJobHeartbeatsBeforeTimeoutDefault = 4;     // server.dll:0xbf476d
const uint32_t k_cJobHeartbeatsBeforeTimeoutWorkItem = 4320; // guess: name; six hours (server.dll:0xbf4730)

struct CoJobType_t { // gcsdk JobType_t; only the name is read here
    const char* m_pchName; // +0x00
};

class CCoJob {
public:
    CCoJob();          // server.dll:0xbe95b0 / client.dll:0xbfb1b0

    // Virtual table server.dll:0xc7bfc8. guess: every name except the destructor and the two gcsdk run functions
    virtual bool BShouldTerminate(int nReason) { return nReason == 2; } // slot 0, asked by CCoJobMgr::TerminateJobs
    virtual const char* GetWaitDescription(); // slot 1; text printed after "Paused for"
    virtual int GetQueryValue() { return 0; }      // slot 2
    virtual bool BCanSQLTimeout() { return false; } // slot 3, guess: name; asked for a job paused on SQL (server.dll:0xbf1d04)
    virtual uint64_t GetSQLTimeoutMicroSec() { return 0; } // slot 4, guess: name; server.dll:0xbf474d
    virtual bool BSecondQueryFlag() { return false; } // slot 5
    virtual ~CCoJob();                             // slot 6, server.dll:0xbe9770 / client.dll:0xbfb370
    virtual bool BYieldingRunJob(void* pvStartParam) { return true; }              // slot 7, gcsdk
    virtual bool BYieldingRunJobFromMsg(CCoJobNetPacket* pNetPacket) { return true; } // slot 8, gcsdk
    virtual uint32_t CHeartbeatsBeforeTimeout() { return k_cJobHeartbeatsBeforeTimeoutDefault; } // slot 9, gcsdk; server.dll:0xbf4766

    void AddPacketToList(CCoJobNetPacket* pNetPacket);           // server.dll:0xbe99b0 / client.dll:0xbfb5b0, gcsdk
    static void BRunProxy(void* pvThis);                         // server.dll:0xbe9aa0 / client.dll:0xbfb6a0, gcsdk
    bool BYieldingWaitForMsg(CCoJobNetPacket** ppNetPacket);     // server.dll:0xbe9ba0 / client.dll:0xbfb7a0, gcsdk
    bool BYieldingWaitOneFrame();                                // client.dll:0xbfb820, gcsdk
    void Continue();                                             // server.dll:0xbe9c80 / client.dll:0xbfb880, gcsdk
    static void DeleteJob(CCoJob* pJob);                         // server.dll:0xbe9e50 / client.dll:0xbfba50, gcsdk
    void Heartbeat();                                            // server.dll:0xbea010 / client.dll:0xbfbc20, gcsdk
    void SetPauseReason(int ePauseReason, const char* pchDetail); // server.dll:0xbea4f0, gcsdk name
    bool BJobNeedsToHeartbeat() const { return m_STimeNextHeartbeat.CServerMicroSecsPassed() >= 0; } // gcsdk; server.dll:0xbf1e71
    JobID_t GetJobID() const { return m_JobID; }                 // gcsdk
    void InitDebugInfo();                                        // server.dll:0xbea030 / client.dll:0xbfbc40, guess: name
    void Pause();                                                // server.dll:0xbea8a0 / client.dll:0xbfc4b0, gcsdk
    void WaitForWorkItemBlocking();                              // gcsdk WaitForThreadFuncWorkItemBlocking; expanded

    const char* GetName() const; // server.dll:0xbe9ed0; body in cojob_name.h (expanded only inside cojob.cpp)
    // guess: name. ".?AVCName@@" -> "CName@@", "?$CName@..." -> "CName@..."
    static const char* StripTypeNamePrefix(const char* pchRaw) {
        if (pchRaw[0] == '.' && pchRaw[1] == '?' && pchRaw[2] == 'A')
            pchRaw += 4;
        if (pchRaw[0] == '?' && pchRaw[1] == '$')
            pchRaw += 2;
        return pchRaw;
    }

    const char* GetYieldDesc() const; // server.dll:0xbe9f30 / client.dll:0xbfbb40
    void StartDelayed(void* pvStartParam); // server.dll:0xbea500 / client.dll:0xbfc110, guess: name
    void Start(void* pvStartParam);        // server.dll:0xbea550 / client.dll:0xbfc160, guess: name

    void UnsetLock(CCoLock* pLock);                                        // server.dll:0xbea5d0 / client.dll:0xbfc1e0
    void PassLockToJob(CCoJob* pNewJob, CCoLock* pLock);                   // server.dll:0xbea1a0 / client.dll:0xbfbdb0
    void ReleaseLocks();                                                   // server.dll:0xbea330 / client.dll:0xbfbf40
    void ReleaseLock(CCoLock* pLock, const char* pchFilename, int nLine);  // gcsdk _ReleaseLock; expanded in ReleaseLocks
    void SetLock(CCoLock* pLock, const char* pchFilename, int nLine);      // server.dll:0xbea920, guess: name

    JobID_t m_JobID;                              // +0x08
    void* m_pvStartParam;                         // +0x10
    uint32_t m_bRunFromMsg : 1;                   // +0x18 gcsdk
    uint32_t m_bWorkItemCanceled : 1;             // gcsdk
    uint32_t m_bIsTest : 1;                       // gcsdk
    uint32_t m_unWaitMsgType;                     // +0x1c gcsdk
    uint32_t m_unUnused20;                        // +0x20 guess: only cleared in the functions studied
    union {
        uint32_t m_unFlags;                       // +0x24 ECoJobFlags
        struct { // gcsdk names
            uint32_t m_bJobFailed : 1;
            uint32_t m_bLocksFailed : 1;
            uint32_t m_bLocksLongHeld : 1;
            uint32_t m_bLocksWaitTooLong : 1;
            uint32_t m_bWaitTimeout : 1;
            uint32_t m_bLongInterYield : 1;
            uint32_t m_bTimeoutNetMsg : 1; // server.dll:0xbf1db1
            uint32_t m_bTimeoutOther : 1;  // server.dll:0xbf1e48
        } m_flagBits;
    };
    int32_t m_cLocksAttempted;                    // +0x28 gcsdk
    int32_t m_cLocksWaitedFor;                    // +0x2c gcsdk
    int32_t m_ePauseReason;                       // +0x30
    int32_t m_nUnused34;                          // +0x34 guess: not touched by the functions studied
    const char* m_pchPauseDetail;                 // +0x38
    void* m_pvUnused40;                           // +0x40 guess: only cleared in the functions studied
    const CoJobType_t* m_pJobType;                // +0x48
    const char* m_pchJobName;                     // +0x50
    CUtlVectorFixedGrowable<CCoJobNetPacket*, 1> m_vecNetPackets; // +0x58 gcsdk
    int32_t m_hCoroutine;                         // +0x78 gcsdk
    CJobTime m_STimeStarted;                      // +0x80 gcsdk
    CJobTime m_STimeSwitched;                     // +0x88 gcsdk
    CJobTime m_STimeNextHeartbeat;                // +0x90 gcsdk
    CCoJobTimer m_FastTimerDelta;                 // +0x98 gcsdk
    uint64_t m_cyclecountTotal;                   // +0xa0 gcsdk
    CCoJob* m_pJobPrev;                           // +0xa8 gcsdk
    CUtlVectorFixedGrowable<CCoLock*, 2> m_vecLocks; // +0xb0
    CCoLock* m_pWaitingOnLock;                    // +0xd8
    const char* m_pWaitingOnLockFilename;         // +0xe0
    int32_t m_waitingOnLockLine;                  // +0xe8
    CCoJob* m_pJobToNotifyLock;                   // +0xf0 next job in the lock's waiting list
    CCoWorkItem* m_pWaitingOnWorkItem;            // +0xf8 gcsdk
    JobID_t m_ulWaitJobID;                        // +0x100 guess: name; starts at -1
    CCoJob* m_pJobsWaitingOnThis;                 // +0x108 guess: name; first job waiting for this one to end
    CCoJob* m_pNextWaitingJob;                    // +0x110 guess: name; next job waiting for the same job (server.dll:0xbf51e3)
    CUtlMemory<uint8_t> m_memAllocStack;          // +0x118 gcsdk; IMemAlloc debug information of the coroutine
};
extern CCoJob* g_pJobCur; // gcsdk; server.dll:0x125b420
// server.dll:0xbf5340 / client.dll:0xc10140, str "WakeGotLock": hands a job that now owns its lock back to the manager.
void CoJobMgr_WakeGotLock(CCoJobMgr* pJobMgr, CCoJob* pJob); // guess: name

static_assert(offsetof(CCoJob, m_unFlags) == 0x24, "CCoJob::m_unFlags");
static_assert(offsetof(CCoJob, m_ePauseReason) == 0x30, "CCoJob::m_ePauseReason");
static_assert(offsetof(CCoJob, m_vecNetPackets) == 0x58, "CCoJob::m_vecNetPackets");
static_assert(offsetof(CCoJob, m_pWaitingOnWorkItem) == 0xf8, "CCoJob::m_pWaitingOnWorkItem");
static_assert(offsetof(CCoJob, m_memAllocStack) == 0x118, "CCoJob::m_memAllocStack");
static_assert(sizeof(CCoJob) == 0x128, "CCoJob size"); // src: sized delete server.dll:0xbe9989
static_assert(offsetof(CCoJob, m_vecLocks) == 0xb0, "CCoJob::m_vecLocks");
static_assert(offsetof(CCoJob, m_pWaitingOnLock) == 0xd8, "CCoJob::m_pWaitingOnLock");
static_assert(offsetof(CCoJob, m_pJobToNotifyLock) == 0xf0, "CCoJob::m_pJobToNotifyLock");
