#pragma once
// src: str "C:\buildworker\dac_rel_win64\build\src\tier1\cojobmgr.cpp", "CCoJobMgr::CheckThreadID",
//      "m_unFrameFuncThreadID == unCurrentThread", "CCoJobMgr::BResumeSleepingJobs", "CCoJobMgr::CheckForJobTimeouts",
//      "CCoJobMgr::BResumeYieldingJobs", "Jobs/Coroutines" (server.dll:0xc7c710.. / client.dll);
//      mac552 __PRETTY_FUNCTION__ "void CCoJobMgr::CheckThreadID()";
//      mac552 __PRETTY_FUNCTION__ of "CUtlLinkedList<CCoJobMgr::JobYielding_t, int, false, int, ...>::AllocInternal(bool)"
//      and of the CCoJobMgr::JobTimeout_t instantiation (the two list members and their element type names).
// tier1 coroutine job manager (the tier1 successor of the public gcsdk CJobMgr).
// Layout: constructor server.dll:0xbefea0 (748 B) and destructor 0xbf0190; every member below is initialised or
// destroyed there with the width given. Member names: the assert text for m_unFrameFuncThreadID; the public gcsdk
// jobmgr.h spelling where the shipped use agrees with it (marked "gcsdk"); `// guess:` otherwise.
// The one object of this class is the function-local static of GetCoJobManager.

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "../tier0/dbg.h"
#include "utlvector.h"
#include "utllinkedlist.h"
#include "utlhashmaplarge.h"
#include "utlpriorityqueue.h"

extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId(); // src: imp:KERNEL32.dll!GetCurrentThreadId
extern "C" __declspec(dllimport) uint64_t Plat_TicksAfterMicroSecs(uint64_t cMicroSecs); // src: imp:tier0.dll!Plat_TicksAfterMicroSecs

// public SDK tier0/threadtools.h name; inline on Windows (mac552 / linux552 import it from tier0)
inline uint32_t ThreadGetCurrentId() { return GetCurrentThreadId(); }

class CCoJob;
// The manager's destructor releases every job through this function (server.dll:0xbe9e50: waits for a paused
// coroutine, then calls the job's virtual deleting destructor). guess: it is the static CCoJob::DeleteJob of the gcsdk
// CJob shape; declared by address because the CCoJob class body lives in cojob.h, which includes this header.
void FUN_be9e50(CCoJob* pJob);
typedef uint64_t JobID_t; // gcsdk name; CCoJob +0x08, the 8-byte key of the job map
const JobID_t k_ulInvalidJobID = ~0ull; // guess: name (gcsdk k_GIDNil); server.dll:0xbf51f8

// gcsdk limittimer.h: a deadline in platform ticks. SetLimit is inline in this build
// (server.dll:0xbf14e3 `Plat_TicksAfterMicroSecs(cMicroSecs)` stored into the local timer).
class CLimitTimer {
public:
    CLimitTimer() {}
    void SetLimit(uint64_t cMicroSecDuration) { m_lCycleLimit = Plat_TicksAfterMicroSecs(cMicroSecDuration); }

    uint64_t m_lCycleLimit; // +0x00 compared with Plat_RelativeTicks() in CheckForJobTimeouts (server.dll:0xbf195f)
};

// gcsdk jobtime.h: the job clock, advanced once per frame.
const int64_t k_cMicroSecJobHeartbeat = 5000000; // gcsdk name; server.dll:0xbf128f and the heartbeat step 0xbea017
const int k_cMicroSecPerShellFrame = 50000; // gcsdk name; the default frame step of server.dll:0xbf14f4

class CJobTime {
public:
    static void UpdateJobTime(int cMicroSecPerShellFrame) { sm_lTimeCur += cMicroSecPerShellFrame; } // gcsdk; inline at server.dll:0xbf14fc
    static uint64_t sm_lTimeCur; // src: server.dll:0x1136c10 (.data); gcsdk name

    CJobTime() : m_lTime(0) {} // gcsdk jobtime.h; the member at CCoJobMgr +0x198 is zeroed in member order (server.dll:0xbf0022)
    // The time members of CCoJob (server.dll:0xbe9607..0xbe962a) and of JobSleeping_t (0xbf2e13..0xbf2e2a) start at the
    // current job time instead.
    explicit CJobTime(uint64_t lTime) : m_lTime(lTime) {}

    void SetToJobTime() { m_lTime = sm_lTimeCur; }                                                    // gcsdk
    void SetFromJobTime(int64_t dMicroSecOffset) { m_lTime = sm_lTimeCur + dMicroSecOffset; }         // gcsdk
    int64_t CServerMicroSecsPassed() const { return sm_lTimeCur - m_lTime; }                          // gcsdk

    uint64_t m_lTime;
};

class CCoJobMgr {
public:
    CCoJobMgr();  // src: server.dll:0xbefea0 (748 B) / client twin; called once, by GetCoJobManager
    ~CCoJobMgr(); // src: server.dll:0xbf0190, reached from the atexit stub server.dll:0xc4ab30

    void CheckThreadID(); // src: server.dll:0xbf1f90 / client.dll:0xc0cb50 (86 B)

    // guess: the three frame-function names (gcsdk CJobMgr::BFrameFuncRunSleepingJobs / BFrameFuncRunYieldingJobs; the
    // third runs both under one limit and has no gcsdk counterpart). Bodies name the helpers they profile.
    bool BFrameFuncRunSleepingJobs(CLimitTimer& limitTimer);                    // src: server.dll:0xbf0e70 / client.dll:0xc0ba30
    bool BFrameFuncRunYieldingJobs(CLimitTimer& limitTimer);                    // src: server.dll:0xbf0fa0 / client.dll:0xc0bb60
    bool BFrameFuncRunJobs(uint64_t cMicroSecLimit, uint64_t cMicroSecFrame);   // src: server.dll:0xbf14d0 / client.dll:0xc0c090

    struct JobSleeping_t { // gcsdk; 0x18 bytes built at server.dll:0xbf1810 and inserted into the queue at +0xa8
        JobSleeping_t() : m_SleepUntil(CJobTime::sm_lTimeCur), m_StartSleep(CJobTime::sm_lTimeCur) {} // src: server.dll:0xbf2e13..0xbf2e2a
        JobID_t m_JobID;          // +0x00
        CJobTime m_SleepUntil;    // +0x08 sm_lTimeCur + the requested microseconds
        CJobTime m_StartSleep;    // +0x10 guess: name; sm_lTimeCur at the call
    };
    struct JobYielding_t { // src: mac552 type name; members gcsdk
        JobID_t m_JobID;
        uint32_t m_nIteration;
    };
    struct JobTimeout_t { // src: mac552 type name; 0x20 bytes (list stride 0x28 at server.dll:0xbf1977); members gcsdk
        JobTimeout_t() : m_timePaused(CJobTime::sm_lTimeCur), m_timeTouched(CJobTime::sm_lTimeCur) {} // src: server.dll:0xbf469a..0xbf46b0
        JobID_t m_JobID;                      // +0x00
        CJobTime m_timePaused;                // +0x08
        CJobTime m_timeTouched;               // +0x10 read at server.dll:0xbf198f
        uint32_t m_cHeartbeatsBeforeTimeout;  // +0x18 tested at server.dll:0xbf1acd
    };
    struct FrameFunc_t { // guess: name and member names. 0x10-byte entries called once per yielding frame (server.dll:0xbf1080)
        bool (*m_pFunc)(CLimitTimer& limitTimer, void* pContext); // +0x00
        void* m_pContext;                                         // +0x08
    };
    struct JobRunning_t { // guess: name. 0x10-byte entries searched by job id from the tail (server.dll:0xbf1760)
        JobID_t m_JobID;   // +0x00
        void* m_pContext;  // +0x08 guess: never read in the functions studied
    };
    struct JobStats_t { // gcsdk name; 0x30 bytes zeroed as one block by the constructor (server.dll:0xbf000d)
        JobStats_t() { memset(this, 0, sizeof(JobStats_t)); } // gcsdk jobmgr.h
        uint32_t m_cJobsCurrent;   // +0x00 = m_MapJob.Count() after each frame function
        uint32_t m_cJobsTotal;     // +0x04 gcsdk; incremented by RemoveJob (server.dll:0xbf4ff4)
        uint32_t m_cJobsFailed;    // +0x08 gcsdk; server.dll:0xbf5010
        uint64_t m_cJobsTimedOut;  // +0x10 guess: name; incremented where a job times out (server.dll:0xbf1e4f)
        double m_flSumJobTimeMicrosec;   // +0x18 gcsdk; server.dll:0xbf5055
        uint64_t m_unMaxJobTimeMicrosec; // +0x20 gcsdk; server.dll:0xbf5066
        uint32_t m_cTimeslices;    // +0x28 gcsdk; incremented by CCoJob::Continue (server.dll:0xbe9ce8)
        uint32_t m_nUnused2c;      // +0x2c guess: no reader found
    };
    struct JobProfileStats_t { // guess: name. 0xe0-byte per-job-name record (server.dll:0xbf05f2 clears 0xe0; map node 0xf0)
        char m_szName[64];        // +0x00 V_strncpy(.., 0x40) at server.dll:0xbf063f
// Counters added up by AccumulateStatsOfJob (server.dll:0xbf065e..0xbf074f); names follow gcsdk JobStatsBucket_t
        uint64_t m_cCompletes;           // +0x40
        uint64_t m_u64RuntimeMax;        // +0x48
        uint64_t m_cTimeoutNetMsg;       // +0x50 guess: which flag this is
        uint64_t m_cLongInterYieldTime;  // +0x58
        uint64_t m_cLocksAttempted;      // +0x60
        uint64_t m_cLocksWaitedFor;      // +0x68
        uint64_t m_cLocksFailed;         // +0x70
        uint64_t m_cLocksLongHeld;       // +0x78
        uint64_t m_cLocksWaitTooLong;    // +0x80
        uint64_t m_cWaitTimeout;         // +0x88
        uint64_t m_u64JobDuration;       // +0x90
        uint64_t m_cJobsPaused;          // +0x98
        uint64_t m_cJobsFailed;          // +0xa0
        uint64_t m_u64RunTime;           // +0xa8
        uint64_t m_cCounters[6];         // +0xb0..+0xe0 guess: no reader found // RULE-EXCEPTION: filler-member, six 64-bit counters nothing typed reads
    };

    JobID_t GetNewJobID();               // src: server.dll:0xbf2cd0, gcsdk name
    void InsertJob(CCoJob& job);         // src: server.dll:0xbf4370, gcsdk name
    void RemoveJob(CCoJob& job);         // src: server.dll:0xbf4e70, gcsdk name
    bool BYieldingWaitForMsg(CCoJob& job);                        // src: server.dll:0xbf1720, gcsdk name
    bool BYieldingWaitTime(CCoJob& job, uint32_t cMicroSecSleep); // src: server.dll:0xbf1800, gcsdk name
    bool BYieldingWaitTimeMilliSec(CCoJob& job, uint32_t cMilliSec) { return BYieldingWaitTime(job, cMilliSec * 1000); } // guess: name
    void PauseJob(CCoJob& job, int ePauseReason, const char* pchDetail); // src: server.dll:0xbf43b0, gcsdk name
    void RemoveRunningJob(CCoJob& job);  // guess: name; expanded in the two wait functions (server.dll:0xbf1730, 0xbf1847)
    void AccumulateStatsOfJob(CCoJob& job);                              // src: server.dll:0xbf0560, gcsdk name
    void AddFrameFunc(bool (*pFunc)(CLimitTimer& limitTimer, void* pContext), void* pContext); // src: server.dll:0xbf0780, guess: name
    void TerminateJobs(int nReason);     // src: server.dll:0xbf2070, guess: name
    void AddDelayedJobToYieldList(CCoJob& job); // src: server.dll:0xbf0770 / client.dll:0xc0b330 (tail call of the next one), gcsdk name
    void AddToYieldList(CCoJob& job);    // src: server.dll:0xbf0870 / client.dll:0xc0b430, gcsdk name
    void RemoveJobTimeout(int iTimeout); // guess: name; expanded twice in CheckForJobTimeouts (server.dll:0xbf1b50, 0xbf1e89)
    void RemoveSleepingJob(CCoJob& job); // guess: name; expanded in CheckForJobTimeouts (server.dll:0xbf1d1d)
    bool BShouldTerminateJob(CCoJob& job); // guess: name; expanded in CheckForJobTimeouts (server.dll:0xbf1a92, 0xbf1dba)
    void RemoveFrameFunc(bool (*pFunc)(CLimitTimer& limitTimer, void* pContext), void* pContext); // src: server.dll:0xbf5080, guess: name
    void WakeJobsWaitingOnJob(CCoJob& job); // src: server.dll:0xbf5180, guess: name; run when a job with a list at +0x108 ends

    // The member at +0x230 is a delay in milliseconds: a job sleeps that long before it handles a message
    // (server.dll:0xbe9ab9 and 0xbe9be0, `imul r8d, edi, 1000`). guess: name
    uint32_t GetMessageDelayMilliSec() const { return m_cubDebugInfoUsed; }
    void* GetMainMemoryDebugInfo() { return m_memDebugInfo.Base(); } // gcsdk name

    bool BResumeSleepingJobs(CLimitTimer& limitTimer); // src: str "CCoJobMgr::BResumeSleepingJobs"; server.dll:0xbf10d0
    void CheckForJobTimeouts(CLimitTimer& limitTimer); // src: str "CCoJobMgr::CheckForJobTimeouts"; server.dll:0xbf1910
    // src: str "CCoJobMgr::BResumeYieldingJobs"; server.dll:0xbf12c0 (list, iteration, limit: gcsdk parameter list plus the iteration)
    bool BResumeYieldingJobs(CUtlLinkedList<JobYielding_t, int>& listJobsYielding, uint32_t nIteration, CLimitTimer& limitTimer);

    CUtlHashMapLarge<JobID_t, CCoJob*> m_MapJob;                      // +0x000 gcsdk; node 0x18, values deleted by the destructor
    CUtlVector<FrameFunc_t> m_vecFrameFuncs;                          // +0x058 guess: name
    CUtlLinkedList<JobYielding_t, int> m_ListJobsYielding;            // +0x070 gcsdk (m_ListJobsYieldingRegPri)
    uint32_t m_nCurrentYieldIteration;                                // +0x0a0 gcsdk (m_nCurrentYieldIterationRegPri)
    CUtlPriorityQueue<JobSleeping_t> m_QueueJobSleeping;              // +0x0a8 gcsdk
    CUtlLinkedList<JobTimeout_t, int> m_ListJobTimeouts;              // +0x0c8 gcsdk
    CUtlHashMapLarge<JobID_t, int> m_MapJobTimeoutsIndexByJobID;      // +0x0f8 gcsdk
    bool m_bJobTimedOut;                                              // +0x150 gcsdk; set around the timeout resume (server.dll:0xbf1e59)
    JobStats_t m_JobStats;                                            // +0x158 gcsdk
    uint64_t m_ulFrameStat1;                                          // +0x188 guess: zeroed in the constructor body, no reader found
    uint64_t m_ulFrameStat2;                                          // +0x190 guess: zeroed in the constructor body, no reader found
    CJobTime m_timeLastStatsReport;                                   // +0x198 guess: an 8-byte member zeroed by its own constructor, no reader found
    uint32_t m_unFrameFuncThreadID;                                   // +0x1a0 src: assert text "m_unFrameFuncThreadID == unCurrentThread"
    bool m_bProfileJobs;                                              // +0x1a4 guess: name; forces the per-name accounting at server.dll:0xbf056d
    CUtlVector<int> m_vecNoTimeoutPauseReasons;                       // +0x1a8 guess: name; ints passed to CCoJob slot 0 before a timeout (server.dll:0xbf1aad)
    uint32_t m_cJobsFailed;                                           // +0x1c0 guess: name; counted when a finished job carries flags (server.dll:0xbf059c)
    CUtlHashMapLarge<const char*, JobProfileStats_t> m_MapJobProfileStats; // +0x1c8 guess: name; keyed by the job name pointer
    CUtlMemory<uint8_t> m_memDebugInfo;                               // +0x220 guess: name (gcsdk g_memMainDebugInfo); sized to IMemAlloc::GetDebugInfoSize() by the constructor
    int32_t m_cubDebugInfoUsed;                                       // +0x230 guess: name; zeroed in the constructor body, no reader found
    CUtlVector<JobRunning_t> m_vecJobsRunning;                        // +0x238 guess: name
};
static_assert(offsetof(CCoJobMgr, m_vecFrameFuncs) == 0x58, "CCoJobMgr::m_vecFrameFuncs");
static_assert(offsetof(CCoJobMgr, m_ListJobsYielding) == 0x70, "CCoJobMgr::m_ListJobsYielding");
static_assert(offsetof(CCoJobMgr, m_nCurrentYieldIteration) == 0xa0, "CCoJobMgr::m_nCurrentYieldIteration");
static_assert(offsetof(CCoJobMgr, m_QueueJobSleeping) == 0xa8, "CCoJobMgr::m_QueueJobSleeping");
static_assert(offsetof(CCoJobMgr, m_ListJobTimeouts) == 0xc8, "CCoJobMgr::m_ListJobTimeouts");
static_assert(offsetof(CCoJobMgr, m_MapJobTimeoutsIndexByJobID) == 0xf8, "CCoJobMgr::m_MapJobTimeoutsIndexByJobID");
static_assert(offsetof(CCoJobMgr, m_bJobTimedOut) == 0x150, "CCoJobMgr::m_bJobTimedOut");
static_assert(offsetof(CCoJobMgr, m_JobStats) == 0x158, "CCoJobMgr::m_JobStats");
static_assert(sizeof(CCoJobMgr::JobStats_t) == 0x30, "CCoJobMgr::JobStats_t size");
static_assert(sizeof(CCoJobMgr::JobProfileStats_t) == 0xe0, "CCoJobMgr::JobProfileStats_t size");
static_assert(offsetof(CCoJobMgr, m_unFrameFuncThreadID) == 0x1a0, "CCoJobMgr::m_unFrameFuncThreadID");
static_assert(offsetof(CCoJobMgr, m_vecNoTimeoutPauseReasons) == 0x1a8, "CCoJobMgr::m_vecNoTimeoutPauseReasons");
static_assert(offsetof(CCoJobMgr, m_MapJobProfileStats) == 0x1c8, "CCoJobMgr::m_MapJobProfileStats");
static_assert(offsetof(CCoJobMgr, m_memDebugInfo) == 0x220, "CCoJobMgr::m_memDebugInfo");
static_assert(offsetof(CCoJobMgr, m_vecJobsRunning) == 0x238, "CCoJobMgr::m_vecJobsRunning");
static_assert(sizeof(CCoJobMgr) == 0x250, "CCoJobMgr size");

// guess: name (first used for the client twin). The singleton: a function-local static, constructed
// on first use (server.dll:0xbf1ff0 / client.dll:0xc0cbb0, 123 B).
CCoJobMgr* GetCoJobManager();
