#pragma once
// src: RTTI (.?AVCGCSubmitGameserverCrashReportJob@@ in server.dll, COL off=0x0);
//      str ("Crash report has been pending to submit for %d seconds\n",
//           "Submitting crash report message\n");
//      imp (tier0.dll!Msg, tier0.dll!Warning);
//      reads entity_common.h read-only.
// Standalone Source 2 server CGCSubmitGameserverCrashReportJob header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "entity_common.h"

extern "C" {
__declspec(dllimport) void Msg(const char* pMsg, ...);
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

namespace GCSubmitCrashReportDetail {

struct CGCConnectionChannel {
    uint64_t m_nChannelId;       // +0x00
    uint64_t m_nLastHeartbeat;   // +0x08
    uint64_t m_nPacketsSent;     // +0x10
    uint64_t m_nPacketsReceived; // +0x18
};
static_assert(sizeof(CGCConnectionChannel) == 0x20, "CGCConnectionChannel size");

struct CServerGCJobHost : public CBaseGameSystem {
    CUtlVectorRaw m_vecPendingJobs;         // +0x018..+0x030
    CUtlVectorRaw m_vecDeferredMessages;    // +0x030..+0x048
    CUtlVectorRaw m_vecRegisteredHandlers;  // +0x048..+0x060
    CGCConnectionChannel m_Channels[19];    // +0x060..+0x2c0
    uint32_t m_nHostFlags2c0;               // +0x2c0
    int32_t m_nConnectionMode;              // +0x2c4
};
static_assert(offsetof(CServerGCJobHost, m_nConnectionMode) == 0x2c4, "m_nConnectionMode");

class ICrashReportSubmitSink {
public:
    virtual void Cs00();
    virtual bool SendCrashReport(void* pMsg); // slot 1 (+0x08)
};

struct CGCJobFrame {
    uint64_t m_nJobId;         // +0x00
    uint64_t m_nParentJobId;   // +0x08
    uint64_t m_nStartTick;     // +0x10
    uint64_t m_nTimeoutTick;   // +0x18
};
static_assert(sizeof(CGCJobFrame) == 0x20, "CGCJobFrame size");

struct CCrashReportPayload {
    uint64_t m_nMessageVtable;    // +0x00
    uint64_t m_nCachedSize;       // +0x08
    const char* m_pszMinidumpId;  // +0x10
    const char* m_pszBuildId;     // +0x18
    const char* m_pszMapName;     // +0x20
    uint64_t m_unMatchId;         // +0x28
    uint64_t m_unServerSteamId;   // +0x30
    uint32_t m_nAppId;            // +0x38
    uint32_t m_nPlatform;         // +0x3c
    uint64_t m_nTimestamp;        // +0x40
    uint64_t m_nCrashFlags;       // +0x48
};
static_assert(sizeof(CCrashReportPayload) == 0x50, "CCrashReportPayload size");

extern uint32_t g_nServerGCSystemTimeSeconds; // src: server.dll:0x1253e7c

} // namespace GCSubmitCrashReportDetail

// ---- CGCSubmitGameserverCrashReportJob ----
class CGCSubmitGameserverCrashReportJob {
public:
    virtual ~CGCSubmitGameserverCrashReportJob();

    void BYieldingWaitTime(uint32_t nMicroseconds); // src: server.dll:0xbe9c50
    bool BRunJob();                                 // server.dll:0x39eab0 (155 B)

    void* m_pJobMgr;                                                // +0x008
    GCSubmitCrashReportDetail::CGCJobFrame m_JobFrames[9];          // +0x010..+0x130
    GCSubmitCrashReportDetail::CServerGCJobHost* m_pGCSystem;       // +0x130
    uint64_t m_nJobReserved138;                                     // +0x138
    GCSubmitCrashReportDetail::CCrashReportPayload m_CrashReportMsg;// +0x140..+0x190
    GCSubmitCrashReportDetail::ICrashReportSubmitSink* m_pSender;   // +0x190
};
static_assert(offsetof(CGCSubmitGameserverCrashReportJob, m_pGCSystem) == 0x130, "m_pGCSystem");
static_assert(offsetof(CGCSubmitGameserverCrashReportJob, m_CrashReportMsg) == 0x140, "m_CrashReportMsg");
static_assert(offsetof(CGCSubmitGameserverCrashReportJob, m_pSender) == 0x190, "m_pSender");
