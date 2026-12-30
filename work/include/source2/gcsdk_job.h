#pragma once
// src: RTTI verified GCSDK layouts (CGCClient, CJob, CGCClientJob, GCSDK::IProtoBufMsgMemoryPool; verified in server.dll:0x31f1b0, 0x372e40, 0xb426a0, 0xbe95b0)

#include <stddef.h>
#include <stdint.h>

#include "steam_callback.h"
#include "tier0_memalloc.h"
#include "tier1/utlmap.h"
#include "tier1_containers.h"

namespace google { namespace protobuf { class Message; } }

namespace GCSDK {
struct CSOID;                     // gcsdk_shared_object_cache.h
class CSharedObject;              // econ_item.h
class CGCClientSharedObjectCache; // gcsdk_shared_object_cache.h
class ISharedObjectListener;      // gcsdk_shared_object_listener.h
} // namespace GCSDK
class CMsgSOSingleObject; // gcsdk_gcmessages.pb.h
class CMsgSOCacheSubscribed;

struct JobType_t {
    const char* m_pszName;
    uint32_t m_eMsg; // unsigned: compared with `jbe` and used in place as the uint32 map key at server.dll:0xbf49d5
    int32_t m_nServerType;
    void* m_pfnCreate;
};
static_assert(sizeof(JobType_t) == 0x18, "JobType_t size mismatch");

class CJobMgr {
public:
    void SetThreadPoolSize(uint32_t cThreads, bool bStartImmediately); // server.dll:0xb56cc0, public SDK name; guess: second parameter
    void Uninit(); // server.dll:0xb56cd0 / client.dll:0xaa4260 (stops and unregisters the work thread pool)

    void* m_pJobsHead;
    int32_t m_nJobCount;
    int32_t m_nNextJobSeq;
    uint64_t m_aWorkPool[51]; // +0x10 the work thread pool the constructor server.dll:0xb56880 builds; typed in gcsdk_work_p21.h
};
static_assert(sizeof(CJobMgr) == 0x1a8, "CJobMgr size mismatch");

// public Steamworks isteamgamecoordinator.h
class ISteamGameCoordinator {
public:
    virtual int SendMessage(uint32_t unMsgType, const void* pubData, uint32_t cubData) = 0; // slot 0, returns EGCResults (0 = OK)
};

// guess: name. A message type with a flag; CGCClient::BSendMessage lowers the log level of the types listed with true.
struct GCMessageSpew_t {
    uint32_t m_unMsgType;
    bool m_bQuiet; // guess: name
    bool operator==(const GCMessageSpew_t& rhs) const { return m_unMsgType == rhs.m_unMsgType && m_bQuiet == rhs.m_bQuiet; }
};

// Reconstructed from CGCClient::CGCClient (server.dll:0xb426a0)
class CGCClient {
public:
    virtual ~CGCClient();

    // Tell every listener of the client (vector at +0x280, not declared below) about one object. guess: names
    void DispatchSOCreated(GCSDK::CSOID owner, const GCSDK::CSharedObject* pObject, int32_t eEvent);   // server.dll:0xb46300
    void DispatchSODestroyed(GCSDK::CSOID owner, const GCSDK::CSharedObject* pObject, int32_t eEvent); // server.dll:0xb46380
    void DispatchSOUpdated(GCSDK::CSOID owner, const GCSDK::CSharedObject* pObject, int32_t eEvent);   // server.dll:0xb46400

    // guess: names; the log lines of the three handlers name the jobs that call them ("CGCSOCreateJob(owner=%s, type=%d)\n")
    void OnSOCreated(const CMsgSOSingleObject& msg);   // server.dll:0xb4b200 / client.dll:0xa93a40
    void OnSODestroyed(const CMsgSOSingleObject& msg); // server.dll:0xb4b300 / client.dll:0xa93b40
    void OnSOUpdated(const CMsgSOSingleObject& msg);   // server.dll:0xb4b460 / client.dll:0xa93ca0
    void OnSOCacheSubscribed(const CMsgSOCacheSubscribed& msg); // server.dll:0xb4a050 / client.dll:0xa92440
    // guess: name. False when the caller has nothing to parse: the message was kept for later or is out of date.
    bool BCheckSOCacheVersion(GCSDK::CSOID owner, uint64_t ulVersion, uint32_t unServiceID, uint64_t ulSyncVersion, int32_t nServices,
                              const uint32_t* punServices, const CMsgSOCacheSubscribed* pMsg); // server.dll:0xb48d70 / client.dll:0xa91160
    // src: guess - the four shared object jobs defer updates while a subscription is incomplete.
    bool BShouldProcessSOMessage(GCSDK::CSOID owner, uint32_t unServiceID, int32_t nMsgType, const google::protobuf::Message& msg);
    GCSDK::CGCClientSharedObjectCache* FindSOCache(const GCSDK::CSOID& owner);     // inline
    GCSDK::CGCClientSharedObjectCache* FindOrAddSOCache(GCSDK::CSOID owner);       // server.dll:0xb46480 / client.dll:0xa8e5f0
    // Records the version of one service for the owner of the cache; a negative count leaves the service count alone.
    void SetSOCacheVersion(GCSDK::CGCClientSharedObjectCache* pCache, uint32_t unServiceID, uint64_t ulVersion, int32_t nServices); // server.dll:0xb4bf90

    // The names of the first two are in their log lines ("NotifySOCacheUnsubscribed(%s) [not in cache]\n").
    void NotifySOCacheUnsubscribed(GCSDK::CSOID owner);  // server.dll:0xb480c0 / client.dll:0xa904b0
    void NotifyResubscribedUpToDate(GCSDK::CSOID owner); // server.dll:0xb47ee0 / client.dll:0xa902d0
    void ForgetSOCacheVersion(GCSDK::CSOID owner);       // server.dll:0xb49390 / client.dll:0xa91780 guess: name
    struct PartialSOCache_t; // gcsdk_client_so_partial.h; the name in the node type of the third map
    // True when the version known of every service equals the one the parts reported as up to date. guess: name
    bool BIsSOCacheUpToDate(GCSDK::CGCClientSharedObjectCache* pCache, const PartialSOCache_t& partial); // server.dll:0xb497a0

    bool AddSOCacheListener(GCSDK::ISharedObjectListener* pListener); // client.dll:0xa8bd30 / server.dll:0xb43bc0 guess: name
    // Tells the listener that every initialized cache is gone, then forgets it. False when it was not registered.
    bool RemoveSOCacheListener(GCSDK::ISharedObjectListener* pListener); // server.dll:0xb4b090 / client.dll:0xa938d0 guess: name

    bool BSendMessage(uint32_t unMsgType, const void* pubData, uint32_t cubData); // server.dll:0xb44380 / client.dll:0xa8c4f0, public SDK name

    // Runs the job manager for one frame when asked to, and repeats the hello message while there is no session.
    bool BMainLoop(uint64_t ulLimitMicroseconds, uint64_t ulFrameTimeMicroseconds, bool bRunJobs); // server.dll:0xb44210, public SDK name
    void SendHello();                                             // server.dll:0xb4b8a0, public SDK name
    void SetSimulateGCConnectionFailure(bool bForceGCConnectionFailure); // server.dll:0xb4c340 / client.dll:0xa94b70 guess: name

    // Connects to the Steam interfaces of the process and registers the four callbacks below.
    bool BInit(uint32_t unAppID, ISteamClient* pSteamClient, HSteamUser hSteamUser, HSteamPipe hSteamPipe); // server.dll:0xb44000, public SDK name
    void Uninit(); // server.dll:0xb4c4a0 / client.dll:0xa94cd0, public SDK name
    void UpdateSteamLogonState(); // server.dll:0xb4c700 / client.dll:0xa95150 guess: name
    void SendHelloIfDue();        // server.dll:0xb4c3e0 guess: name
    void OnGCMessageAvailable(GCMessageAvailable_t* pCallback);               // server.dll:0xb483c0 / client.dll:0xa907b0, public SDK name
    void OnSteamServersDisconnected(SteamServersDisconnected_t* pParam);      // server.dll:0xb48760 / client.dll:0xa90b50
    void OnSteamServerConnectFailure(SteamServerConnectFailure_t* pParam);    // server.dll:0xb486b0 / client.dll:0xa90aa0
    void OnSteamServersConnected(SteamServersConnected_t* pParam);            // server.dll:0xb48710 / client.dll:0xa90b00

    struct SOVersion_t; // gcsdk_client_so_partial.h; the name in the node type of the second map (server.dll:0xb47790)

    ISteamUser* m_pSteamUser;             // +0x08 set on a client (server.dll:0xb440bf)
    ISteamGameServer* m_pSteamGameServer; // +0x10 set on a game server (server.dll:0xb4408e)
    ISteamGameCoordinator* m_pMessageDispatcher; // +0x18
    void* m_pRecvBuffer;           // +0x20
    int64_t m_cbRecvBuffer;        // +0x28
    CJobMgr m_JobMgr;              // +0x30
    CUtlMap<GCSDK::CSOID, GCSDK::CGCClientSharedObjectCache*, int, CDefLess<GCSDK::CSOID>> m_mapSOCache; // +0x1d8 public SDK name
    CUtlMap<GCSDK::CSOID, SOVersion_t*, int, CDefLess<GCSDK::CSOID>> m_mapSOVersions;                    // +0x208 guess: name
    CUtlVector<GCMessageSpew_t> m_vecMessageSpew;           // +0x238 guess: name
    CUtlMap<GCSDK::CSOID, PartialSOCache_t*, int, CDefLess<GCSDK::CSOID>> m_mapPartialSOCache; // +0x250 guess: name
    CUtlVector<GCSDK::ISharedObjectListener*> m_vecListeners; // +0x280 guess: name
    uint64_t m_aSession298[2];  // +0x298 two words the constructor zeroes, no reader looked at
    uint64_t m_ulTimeLastHello; // +0x2a8 guess: name; job time of the last hello message (server.dll:0xb4b8c2)
    uint64_t m_ulTimeStatusChanged; // +0x2b0 guess: name; job time (server.dll:0xb4c39a)
    uint64_t m_ulTimeLoggedOn;  // +0x2b8 guess: name; job time of the Steam logon, 0 while logged off (server.dll:0xb4c74d)
    uint32_t m_unAppID;         // +0x2c0 guess: name; the first argument of BInit
    int32_t m_eConnectionStatus; // +0x2c4 guess: name; 0 connected, 5 no session wanted (BSendMessage stays silent), starts at 4
    bool m_bGameServer;         // +0x2c8 guess: name; the constructor argument
    bool m_bSimulateGCDown;     // +0x2c9 guess: name; str "Not sending message type %u (%s); simulating connection failure\n"
    int32_t m_nHelloVersion;     // +0x2cc guess: names; a hello is due while the last one sent carried another version
    int32_t m_nHelloVersionSent; // +0x2d0 -1 before the first one
    bool m_bRepeatHello;         // +0x2d4 guess: name; false = no hello while nothing changed
    int32_t m_nHelloField2d8;    // +0x2d8 guess: names; two fields of the hello message (server.dll:0xb4ba79), 0 and -1 at first
    int32_t m_nHelloField2dc;    // +0x2dc
    int32_t m_nQueuePosition;    // +0x2e0 guess: names; set from the connection status message (server.dll:0xb45f3e, 0xb45f4c),
    int32_t m_nQueueSize;        // +0x2e4 -1 while not queued, reset when the Steam logon state changes (server.dll:0xb4c840)
    uint64_t m_ulTimeQueueEntered;  // +0x2e8 job time minus the seconds waited (server.dll:0xb46002)
    uint64_t m_ulTimeQueueExpected; // +0x2f0 job time plus the estimated wait (server.dll:0xb4606d)
    uint64_t m_ulReserved2f8;    // +0x2f8 zeroed by the constructor
    CCallback<CGCClient, GCMessageAvailable_t> m_CallbackGCMessageAvailable;               // +0x300 public SDK: STEAM_CALLBACK members
    CCallback<CGCClient, SteamServersDisconnected_t> m_CallbackSteamServersDisconnected;   // +0x320
    CCallback<CGCClient, SteamServerConnectFailure_t> m_CallbackSteamServerConnectFailure; // +0x340
    CCallback<CGCClient, SteamServersConnected_t> m_CallbackSteamServersConnected;         // +0x360
};
static_assert(offsetof(CGCClient, m_pRecvBuffer) == 0x20, "CGCClient::m_pRecvBuffer offset mismatch");
static_assert(offsetof(CGCClient, m_cbRecvBuffer) == 0x28, "CGCClient::m_cbRecvBuffer offset mismatch");
static_assert(offsetof(CGCClient, m_JobMgr) == 0x30, "CGCClient::m_JobMgr offset mismatch");
static_assert(offsetof(CGCClient, m_mapSOCache) == 0x1d8, "CGCClient::m_mapSOCache offset mismatch");
static_assert(offsetof(CGCClient, m_mapSOVersions) == 0x208, "CGCClient::m_mapSOVersions offset mismatch");
static_assert(offsetof(CGCClient, m_vecMessageSpew) == 0x238, "CGCClient::m_vecMessageSpew offset mismatch");
static_assert(offsetof(CGCClient, m_vecListeners) == 0x280, "CGCClient::m_vecListeners offset mismatch");
static_assert(offsetof(CGCClient, m_eConnectionStatus) == 0x2c4, "CGCClient::m_eConnectionStatus offset mismatch");
static_assert(offsetof(CGCClient, m_bSimulateGCDown) == 0x2c9, "CGCClient::m_bSimulateGCDown offset mismatch");

// Reconstructed from CJob::CJob (server.dll:0xbe95b0) & CGCJob base ctor (0xb41dd0)
struct IMsgNetPacket;
namespace GCSDK { struct CJobNetPacketCheck; }

class CJob {
public:
    CJob(CJobMgr* pJobMgr);
    // src: RTTI - CGCUpdateItemSchema and other client jobs share slots 0..5.
    // The class of the client is client.dll:0xcb3748; the bodies here are the ones of its slots 0, 3 and 7..9.
    virtual bool AcceptsType(int type) { // server.dll:0x1a1f30 / client.dll:0x092d70
        if (type == 3)
            return true;
        return type == 2;
    }
    virtual const char* GetYieldDesc();                                      // server.dll:0xb41f40 / client.dll:0xa8a0b0
    virtual const char* GetWaitMsgDesc(int* pOutType, char* pBuf, int nLen); // server.dll:0xb41eb0 / client.dll:0xa8a020
    virtual bool v03() { return false; }                                     // client.dll:0x074440
    virtual uint64_t GetYieldData();                                         // server.dll:0xb41fc0 / client.dll:0xa8a130
    virtual bool OnNetPacket(GCSDK::CJobNetPacketCheck* pPacket);            // server.dll:0xb41e60 / client.dll:0xa89fd0
    virtual ~CJob();                                                         // slot 6: client.dll:0xa89f90
    virtual bool BYieldingRunJob(void* context) { return true; }             // slot 7: client.dll:0x074430
    virtual bool BYieldingRunJobFromPacket(IMsgNetPacket* packet) { return true; } // slot 8
    virtual uint32_t CHeartbeatsBeforeTimeout() { return 4; }                // slot 9: client.dll:0x293c90; gcsdk name

    // src: guess - server.dll:0xbe9c20 schedules this job with a delay of one.
    void ScheduleNextTick();
    void StartDelayed(void* context); // server.dll:0xbea500 / client.dll:0xbfc110, guess: name as in tier1/cojob.h

    void SetJobType(const JobType_t* pJobType) {
        m_pJobType = pJobType;
        if (!m_pszName || !*m_pszName) {
            m_pszName = pJobType->m_pszName;
        }
    }

    uint64_t m_JobID;                                // +0x08
    CJob* m_pParentJob;                              // +0x10
    uint32_t m_nFlags;                               // +0x18
    int32_t m_ePauseReason;                          // +0x1c
    void* m_pWaitingOn;                              // +0x20
    void* m_pActiveLock;                             // +0x28
    int32_t m_nRefCount;                             // +0x30
    int32_t m_nState;                                // +0x34
    void* m_pSubJob;                                 // +0x38
    void* m_pUserData;                               // +0x40
    const JobType_t* m_pJobType;                     // +0x48
    const char* m_pszName;                           // +0x50
    CUtlVectorFixedGrowable<void*, 1> m_vecLocks;    // +0x58..+0x78
    int32_t m_hCoroutine;                            // +0x78
    int32_t m_nCoroutineFlags;                       // +0x7c
    uint64_t m_lTimeStarted;                         // +0x80
    uint64_t m_lTimeLastYielded;                     // +0x88
    uint64_t m_lTimeTimeout;                         // +0x90
    void* m_pCurrentMsg;                             // +0x98
    void* m_pCurrentPacket;                          // +0xa0
    void* m_pCurrentSQL;                             // +0xa8
    CUtlVectorFixedGrowable<void*, 2> m_vecSubLocks; // +0xb0..+0xd8
    void* m_pLockLink;                               // +0xd8
    uint64_t m_nMetricStart;                         // +0xe0
    uint64_t m_nMetricElapsed;                       // +0xe8
    void* m_pStatsHead;                              // +0xf0
    void* m_pStatsTail;                              // +0xf8
    int64_t m_nTimeoutHandle;                        // +0x100
    void* m_pInternalJobMgr;                         // +0x108
    void* m_pWorkItem;                               // +0x110
    void* m_pCleanupList;                            // +0x118
    void* m_pDebugContext;                           // +0x120
    CJobMgr* m_pJobMgr;                              // +0x128
};
static_assert(offsetof(CJob, m_pJobType) == 0x48, "CJob::m_pJobType offset mismatch");
static_assert(offsetof(CJob, m_pszName) == 0x50, "CJob::m_pszName offset mismatch");
static_assert(offsetof(CJob, m_hCoroutine) == 0x78, "CJob::m_hCoroutine offset mismatch");
static_assert(offsetof(CJob, m_lTimeStarted) == 0x80, "CJob::m_lTimeStarted offset mismatch");
static_assert(offsetof(CJob, m_nTimeoutHandle) == 0x100, "CJob::m_nTimeoutHandle offset mismatch");
static_assert(offsetof(CJob, m_pJobMgr) == 0x128, "CJob::m_pJobMgr offset mismatch");
static_assert(sizeof(CJob) == 0x130, "CJob size mismatch");

class CGCClientJob : public CJob {
public:
    CGCClientJob(CGCClient* pGCClient)
        : CJob(&pGCClient->m_JobMgr)
        , m_pGCClient(pGCClient)
        , m_nPriority(4)
    {}
    // server.dll:0x1a1fb0 / client.dll:0x092dc0. Without a client the job only gives up its time slice.
    bool BYieldingRunJob(void* context) override {
        if (!m_pGCClient) {
            ScheduleNextTick();
            return false;
        }
        return BRun(context);
    }
    bool BYieldingRunJobFromPacket(IMsgNetPacket* packet) override { // server.dll:0x1a1f80 / client.dll:0x092d90
        if (!m_pGCClient) {
            ScheduleNextTick();
            return false;
        }
        return BRunFromPacket(packet);
    }
    uint32_t CHeartbeatsBeforeTimeout() override { return m_nPriority; }  // server.dll:0x1a1f70 / client.dll:0x092d80
    virtual bool BRun(void* context) { return false; }                    // slot 10: client.dll:0x074440
    virtual bool BRunFromPacket(IMsgNetPacket* packet) { return false; }  // slot 11: client.dll:0x074440

    CGCClient* m_pGCClient; // +0x130
    int32_t m_nPriority;    // +0x138
};
static_assert(offsetof(CGCClientJob, m_pGCClient) == 0x130, "CGCClientJob::m_pGCClient offset mismatch");
static_assert(sizeof(CGCClientJob) == 0x140, "CGCClientJob size mismatch");

namespace GCSDK {

class IProtoBufMsgMemoryPool {
public:
    virtual ~IProtoBufMsgMemoryPool() {}
    virtual CUtlString GetName() = 0;
};
static_assert(sizeof(IProtoBufMsgMemoryPool) == 0x08, "IProtoBufMsgMemoryPool size mismatch");

template <typename T>
class CProtoBufMsgMemoryPool : public IProtoBufMsgMemoryPool {
public:
    CUtlString GetName() override {
        return CUtlString(T::default_instance().GetTypeName().c_str());
    }
};

} // namespace GCSDK
