#pragma once
// src: RTTI (.?AVCProtoBufSharedObjectBase@GCSDK@@, .?AVCSharedObjectTypeCache@GCSDK@@,
//            .?AVCGCPingJob@GCSDK@@, .?AVCGCSOCacheUnsubscribedJob@GCSDK@@,
//            .?AVCGCSODestroyJob@GCSDK@@, .?AVCGCSOUpdateJob@GCSDK@@,
//            .?AVCProtoBufGCClientSendHandler@GCSDK@@ in client.dll & server.dll);
//      imp:vstdlib.dll!?V_SplitString@@YAXPEBD0AEAV?$CUtlVector@PEADV?$CUtlMemory@PEADH@@@@@Z,
//      imp:tier0.dll!LoggingSystem_IsChannelEnabled, imp:tier0.dll!LoggingSystem_Log,
//      imp:tier0.dll!g_VProfCurrentProfile;
//      str "CProtoBufMsg::CProtoBufMsg( MsgType_t )", "Networking", "CGCSOCacheUnsubscribedJob(owner=%s)\n",
//          "---------------------------------------------------\n", "%s ID:%d (%d objects):\n", "[unknown]".
// Phase 18 Milestone 2 standalone GCSDK header (reads frozen tier0_memalloc.h, tier1/utlvector.h,
// econ_item.h, loopmodegame.h, gcsdk_shared_object_cache.h, gcsdk_job_runfrompacket.h, and
// generated protobuf headers 100% read-only; zero frozen-header edits).

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string>

#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlvector.h"
#include "source2/econ_item.h"
#include "source2/loopmodegame.h"
#include "source2/gcsdk_shared_object_cache.h"
#include "source2/gcsdk_shared_object_type_cache.h"
#include "source2/gcsdk_job_runfrompacket.h"

#include "google/protobuf/message.h"
#include "google/protobuf/descriptor.h"
#include "google/protobuf/descriptor.pb.h"
#include "gcsdk_gcmessages.pb.h"
#include "steammessages.pb.h"

__declspec(dllimport) void V_SplitString(
    const char* pString,
    const char* pSeparator,
    CUtlVector<char*, CUtlMemory<char*, int>>& outStrings);

namespace GCSDK {

// ---------------------------------------------------------------------------
// 1. CProtoBufSharedObjectBase (client.dll & server.dll paired 2-DLL methods)
// ---------------------------------------------------------------------------
struct CEmitGroupSO {
    void EmitInfo(int nLevel, int nVerbose, const char* pszFmt, ...); // src: client.dll:0xaa0350, server.dll:0xb5b3e0
    void EmitInfoPlain(const char* pszFmt, ...);                      // src: client.dll:0xaa0580, server.dll:0xb5b610
};
extern CEmitGroupSO g_EmitGroupSO;
extern CEmitGroupSO g_EmitGroupSOCache;

extern google::protobuf::internal::ExtensionIdentifier<
    google::protobuf::FieldOptions,
    google::protobuf::internal::PrimitiveTypeTraits<bool>,
    8, false> key_field;

extern void CopyProtoBufField(
    google::protobuf::Message* pDst,
    const google::protobuf::Message* pSrc,
    const google::protobuf::FieldDescriptor* pDstField,
    const google::protobuf::FieldDescriptor* pSrcField); // src: client.dll:0xa9b050, server.dll:0xb3f9b0

extern bool BIsProtoBufFieldLess(
    const google::protobuf::Message* pLHS,
    const google::protobuf::Message* pRHS,
    const google::protobuf::FieldDescriptor* pLHSField,
    const google::protobuf::FieldDescriptor* pRHSField); // src: client.dll:0xa9c360, server.dll:0xb40cc0

class CProtoBufSharedObjectBase : public CSharedObject {
public:
    bool BParseFromMessage(CSOID owner, CUtlBuffer& buf) override;     // slot 2 (+0x10): client:0xa9afa0, server:0xb3f900
    bool BUpdateFromNetwork(const CSharedObject& objUpdate) override; // slot 3 (+0x18): client:0xa9afd0, server:0xb3f930
    virtual bool BIsKeyLess(const CSharedObject& soRHS) const;  // slot 4 (+0x20): client:0xa9aed0, server:0xb3f830 (205 B)
    void Copy(const CSharedObject& soRHS) override;             // slot 5 (+0x28): client:0xa9b010, server:0xb3f970
    virtual void Dump() const;                                  // slot 6 (+0x30): client:0xa9c1d0, server:0xb40b30 (390 B, 3ch)
    virtual bool BAddToMessage(std::string* pOut) const;        // slot 7 (+0x38): client:0xa9aeb0, server:0xb3f810 (31 B, exact-refs)
    virtual bool BAddDestroyToMessage(std::string* pOut) const; // slot 8 (+0x40): client:0xa9adc0, server:0xb3f720 (233 B, 5ch)
    virtual google::protobuf::Message* GetPObject() const = 0;  // slot 9 (+0x48)

    static void Dump(const google::protobuf::Message& msg);     // server:0xb409b0 (public SDK 2013 gcsdk/protobufsharedobject.h)
};

// ---------------------------------------------------------------------------
// 2. CSharedObjectTypeCache (base of CGCClientSharedObjectTypeCache)
// ---------------------------------------------------------------------------
extern const char* GetSharedObjectTypeName(int32_t nTypeID); // src: client.dll:0xa9ac40, server.dll:0xb3f5a0
extern void* UtlMemoryGrowRealloc(void* pOld, bool bOwnOld, size_t nNewBytes, size_t nOldBytes); // src: client.dll:0xc05b90

// CSharedObjectTypeCache: gcsdk_shared_object_type_cache.h

// ---------------------------------------------------------------------------
// 3. CGCPingJob & SO update/destroy/unsubscribed jobs
// ---------------------------------------------------------------------------
__declspec(noinline) // noinline: shipped calls client.dll:0xa8bf50 / server.dll:0xb43de0
extern void* AllocPingMsgBody();

struct CGCClientSOHandler {
    bool BSendMessage(uint32_t eMsg, const void* pBuf, uint32_t cubBuf);
    void RemoveSOCache(CSOID soid);                                                   // src: client.dll:0xa904b0
    bool BCheckSOCacheUpdate(CSOID soid, uint32_t unServiceID, int32_t eMsg, void* pMsg);  // src: client.dll:0xa919a0
    void OnSODestroyed(void* pMsg);                                                   // src: client.dll:0xa93b40
    void OnSOUpdated(void* pMsg);                                                     // src: client.dll:0xa93ca0
};

// src: RTTI (.?AVCProtoBufGCClientSendHandler@GCSDK@@, vt client:0xcb3d88, server:0xc70c20)
class CProtoBufGCClientSendHandler {
public:
    explicit CProtoBufGCClientSendHandler(CGCClientSOHandler* pClient) : m_pGCClient(pClient) {}
    virtual bool BHandleMessage(uint32_t eMsg, const void* pBuf, uint32_t cubBuf);

    CGCClientSOHandler* m_pGCClient; // +0x08
};
static_assert(sizeof(CProtoBufGCClientSendHandler) == 0x10, "CProtoBufGCClientSendHandler size");

class CProtoBufMsgBaseTyped : public CProtoBufMsgBase {
public:
    CProtoBufMsgBaseTyped() : CProtoBufMsgBase() {}
    explicit CProtoBufMsgBaseTyped(uint32_t eMsg); // src: client.dll:0xa97530, server.dll:0xb52670
};

template <>
class CProtoBufMsg<CMsgGCClientPing> : public CProtoBufMsgBaseTyped {
public:
    CProtoBufMsg() : CProtoBufMsgBaseTyped(), m_pBody(nullptr) {}
    explicit CProtoBufMsg(uint32_t eMsg) : CProtoBufMsgBaseTyped(eMsg), m_pBody(nullptr) {
        if (g_VProfCurrentProfile.m_nEnabled != 0) {
            g_VProfCurrentProfile.EnterScope("CProtoBufMsg::CProtoBufMsg( MsgType_t )", 0, "Networking", false, 4);
            m_pBody = static_cast<CMsgGCClientPing*>(AllocPingMsgBody());
            g_VProfCurrentProfile.ExitScope();
        } else {
            m_pBody = static_cast<CMsgGCClientPing*>(AllocPingMsgBody());
        }
    }
    virtual ~CProtoBufMsg() override {
        if (m_pBody) {
            s_pPool->Free(m_pBody);
            m_pBody = nullptr;
        }
    }

    CMsgGCClientPing* m_pBody; // +0x20
    static bool s_bPoolInit;
    static CProtoBufMsgMemoryPool<CMsgGCClientPing>* s_pPool;
};
static_assert(sizeof(CProtoBufMsg<CMsgGCClientPing>) == 0x28, "CProtoBufMsg<CMsgGCClientPing> size");

extern void SendProtoBufMsgBase(CProtoBufMsgBase* pMsg, const CProtoBufGCClientSendHandler& handler); // src: client.dll:0xa97fb0
extern int g_nLogGCClientChannel;                                                                     // src: client.dll:0x111b708

struct CSOIDProtoHelper {
    static void InitFromProto(CSOID* pOut, const CMsgSOIDOwner& proto); // src: client.dll:0xa9a6a0
    static const char* Render(char* pBuf, CSOID soid);                  // src: client.dll:0xa9a300
};

// Mirrors canonical CJob (sizeof 0x130) + CGCClientJob (m_pGCClient at +0x130) from gcsdk_job.h
// without pulling in gcsdk_job.h's conflicting CProtoBufMsgMemoryPool definition.
class CGCClientProtoJobState : public CGCClientProtoJobBase {
public:
    uint64_t m_JobID;                                // +0x08
    void* m_pParentJob;                              // +0x10
    uint32_t m_nFlags;                               // +0x18
    int32_t m_ePauseReason;                          // +0x1c
    void* m_pWaitingOn;                              // +0x20
    void* m_pActiveLock;                             // +0x28
    int32_t m_nRefCount;                             // +0x30
    int32_t m_nState;                                // +0x34
    void* m_pSubJob;                                 // +0x38
    void* m_pUserData;                               // +0x40
    const void* m_pJobType;                          // +0x48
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
    void* m_pJobMgr;                                 // +0x128
    CGCClientSOHandler* m_pGCClient;                 // +0x130
    int32_t m_nPriority;                             // +0x138
};
static_assert(offsetof(CGCClientProtoJobState, m_pGCClient) == 0x130, "CGCClientProtoJobState::m_pGCClient offset");
static_assert(sizeof(CGCClientProtoJobState) == 0x140, "CGCClientProtoJobState size");

class CGCPingJob : public CGCClientProtoJobState {
public:
    virtual bool BRunFromPacket(::IMsgNetPacket* pPacket) override;              // slot 11 (+0x58): client:0xa8c6a0, server:0xb44530 (165 B)
    virtual bool BYieldingRunJobFromMsg(CProtoBufMsg<CMsgGCClientPing>& msg);    // slot 12 (+0x60): client:0xa8d170, server:0xb45000 (296 B)
};

class CGCSOCacheUnsubscribedJob : public CGCClientProtoJobState {
public:
    virtual bool BYieldingRunJobFromMsg(CProtoBufMsg<CMsgSOCacheUnsubscribed>& msg); // client:0xa8d380, server:0xb45210 (167 B)
};

class CGCSODestroyJob : public CGCClientProtoJobState {
public:
    virtual bool BYieldingRunJobFromMsg(CProtoBufMsg<CMsgSOSingleObject>& msg); // client:0xa8d4c0, server:0xb45350 (137 B)
};

class CGCSOUpdateJob : public CGCClientProtoJobState {
public:
    virtual bool BYieldingRunJobFromMsg(CProtoBufMsg<CMsgSOSingleObject>& msg); // client:0xa8d550, server:0xb453e0 (137 B)
};

} // namespace GCSDK
