// src: RTTI (`CInlineJob_CMsgClientWelcome_Server` factory, server.dll @ 0x31f1b0, 142 B)
// Field layouts reconstructed directly from `CGCClient::CGCClient` (`server.dll:0xb426a0`),
// `CJob::CJob` (`server.dll:0xbe95b0`), and `CGCJob` base ctor (`server.dll:0xb41dd0`).

#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Alloc(size_t nSize) = 0;
};

__declspec(dllimport) extern IMemAlloc* g_pMemAlloc;

inline void* operator new(size_t nSize) {
    return g_pMemAlloc->Alloc(nSize);
}

inline void operator delete(void* pMem) noexcept {}

struct JobType_t {
    const char* m_pszName;
    int32_t m_eMsg;
    int32_t m_nServerType;
    void* m_pfnCreate;
};

extern const JobType_t g_JobType_CInlineJob_CMsgClientWelcome_Server;

class CJobMgr {
public:
    void* m_pJobsHead;
    int32_t m_nJobCount;
    int32_t m_nNextJobSeq;
};

// Reconstructed from `CGCClient::CGCClient` (`server.dll:0xb426a0`)
class CGCClient {
public:
    virtual ~CGCClient();

    void* m_pSteamClient;           // +0x08
    void* m_pSteamGameCoordinator;  // +0x10
    void* m_pMessageDispatcher;     // +0x18
    void* m_pRecvBuffer;            // +0x20 (allocated 0x400 bytes in ctor)
    int64_t m_cbRecvBuffer;         // +0x28 (initialized to 0x400 in ctor)
    CJobMgr m_JobMgr;               // +0x30 (constructed via 0xb56880)
};

static_assert(offsetof(CGCClient, m_pRecvBuffer) == 0x20, "m_pRecvBuffer offset mismatch");
static_assert(offsetof(CGCClient, m_cbRecvBuffer) == 0x28, "m_cbRecvBuffer offset mismatch");
static_assert(offsetof(CGCClient, m_JobMgr) == 0x30, "m_JobMgr offset mismatch");

template <typename T, int N>
struct CUtlVectorFixedGrowable {
    int32_t m_Size;
    T* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;
    T m_FixedMemory[N];
};

// Reconstructed from `CJob::CJob` (`server.dll:0xbe95b0`) and `0xb41dd0`
class CJob {
public:
    CJob(CJobMgr* pJobMgr);
    virtual ~CJob();

    void SetJobType(const JobType_t* pJobType) {
        m_pJobType = pJobType;
        if (!m_pszName || !*m_pszName) {
            m_pszName = pJobType->m_pszName;
        }
    }

    uint64_t m_JobID;                              // +0x08
    CJob* m_pParentJob;                            // +0x10
    uint32_t m_nFlags;                             // +0x18
    int32_t m_ePauseReason;                        // +0x1c
    void* m_pWaitingOn;                            // +0x20
    void* m_pActiveLock;                           // +0x28
    int32_t m_nRefCount;                           // +0x30
    int32_t m_nState;                              // +0x34
    void* m_pSubJob;                               // +0x38
    void* m_pUserData;                             // +0x40
    const JobType_t* m_pJobType;                   // +0x48
    const char* m_pszName;                         // +0x50
    CUtlVectorFixedGrowable<void*, 1> m_vecLocks;  // +0x58..0x78
    int32_t m_hCoroutine;                          // +0x78
    int32_t m_nCoroutineFlags;                     // +0x7c
    uint64_t m_lTimeStarted;                       // +0x80
    uint64_t m_lTimeLastYielded;                   // +0x88
    uint64_t m_lTimeTimeout;                       // +0x90
    void* m_pCurrentMsg;                           // +0x98
    void* m_pCurrentPacket;                        // +0xa0
    void* m_pCurrentSQL;                           // +0xa8
    CUtlVectorFixedGrowable<void*, 2> m_vecSubLocks; // +0xb0..0xd8
    void* m_pLockLink;                             // +0xd8
    uint64_t m_nMetricStart;                       // +0xe0
    uint64_t m_nMetricElapsed;                     // +0xe8
    void* m_pStatsHead;                            // +0xf0
    void* m_pStatsTail;                            // +0xf8
    int64_t m_nTimeoutHandle;                      // +0x100
    void* m_pInternalJobMgr;                       // +0x108
    void* m_pWorkItem;                             // +0x110
    void* m_pCleanupList;                          // +0x118
    void* m_pDebugContext;                         // +0x120
    CJobMgr* m_pJobMgr;                            // +0x128
};

static_assert(offsetof(CJob, m_pJobType) == 0x48, "m_pJobType offset mismatch");
static_assert(offsetof(CJob, m_pszName) == 0x50, "m_pszName offset mismatch");
static_assert(offsetof(CJob, m_hCoroutine) == 0x78, "m_hCoroutine offset mismatch");
static_assert(offsetof(CJob, m_lTimeStarted) == 0x80, "m_lTimeStarted offset mismatch");
static_assert(offsetof(CJob, m_nTimeoutHandle) == 0x100, "m_nTimeoutHandle offset mismatch");
static_assert(offsetof(CJob, m_pJobMgr) == 0x128, "m_pJobMgr offset mismatch");
static_assert(sizeof(CJob) == 0x130, "CJob size mismatch");

class CGCClientJob : public CJob {
public:
    CGCClientJob(CGCClient* pGCClient)
        : CJob(&pGCClient->m_JobMgr)
        , m_pGCClient(pGCClient)
        , m_nPriority(4)
    {}
    virtual ~CGCClientJob();

    CGCClient* m_pGCClient; // +0x130
    int32_t m_nPriority;    // +0x138
};

static_assert(sizeof(CGCClientJob) == 0x140, "CGCClientJob size mismatch");

class CInlineJob_CMsgClientWelcome_Server : public CGCClientJob {
public:
    CInlineJob_CMsgClientWelcome_Server(CGCClient* pGCClient)
        : CGCClientJob(pGCClient)
    {}
    virtual ~CInlineJob_CMsgClientWelcome_Server();

    static CJob* CreateJob(CGCClient* pGCClient);
};

CJob* CInlineJob_CMsgClientWelcome_Server::CreateJob(CGCClient* pGCClient) {
    CInlineJob_CMsgClientWelcome_Server* pJob = new CInlineJob_CMsgClientWelcome_Server(pGCClient);
    if (pJob) {
        pJob->SetJobType(&g_JobType_CInlineJob_CMsgClientWelcome_Server);
    }
    return pJob;
}
