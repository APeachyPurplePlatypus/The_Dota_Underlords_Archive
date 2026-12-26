// src: RTTI (.?AVCProtoBufGCClientSendHandler@GCSDK@@, .?AVCGCSOCacheSubscribedJob@GCSDK@@,
//            .?AVCGCSOCacheSubscribedJobUpToDate@GCSDK@@, .?AVCGCSOCreateJob@GCSDK@@,
//            .?AVCGCSOUpdateMultipleJob@GCSDK@@, .?AVCSharedObjectTypeCache@GCSDK@@,
//            .?AVCGCClientSharedObjectCache@GCSDK@@, .?AVCProtoBufMsgBase@GCSDK@@,
//            .?AVCProtoBufNetPacket@GCSDK@@, .?AVCWorkThreadPool@GCSDK@@ in client.dll & server.dll);
// Reconstructed Source 2 GCSDK Paired 2-DLL Translation Unit.

#include "source2/gcsdk_work_p21.h"
#include "source2/gcsdk_mempool_alloc.h"
#include "../server.dll/include/w203_tslist.h"

namespace GCSDK {

// 1. CProtoBufGCClientSendHandler::BHandleMessage (client:0xa8c070, server:0xb43f00; 252 B x2)
bool CProtoBufGCClientSendHandler::BHandleMessage(uint32_t eMsg, const void* pBuf, uint32_t cubBuf) {
    int nOuterEnabled = g_VProfCurrentProfile.m_nEnabled;
    if (nOuterEnabled != 0) {
        g_VProfCurrentProfile.EnterScope("CGCClient", 0, "Steam", false, 4);
    }
    bool bRet;
    {
        CVProfScopeGuard vprofInner("CGCClient - BSendGCMsgToClient (ProtoBuf)", "Steam");
        bRet = static_cast<CGCClientSOExt*>(static_cast<void*>(m_pGCClient))->BSendGCMsgToClientProto(
            eMsg | 0x80000000u, pBuf, cubBuf);
    }
    if (nOuterEnabled != 0) {
        g_VProfCurrentProfile.ExitScope();
    }
    return bRet;
}

// 2. CGCSOCacheSubscribedJob::BYieldingRunJobFromMsg (client:0xa8d2a0, server:0xb45130; 27 B x2)
bool CGCSOCacheSubscribedJob::BYieldingRunJobFromMsg(CProtoBufMsg<CMsgSOCacheSubscribed>& msg) {
    static_cast<CGCClientSOExt*>(static_cast<void*>(m_pGCClient))->OnSOCacheSubscribed(msg.m_pBody);
    return true;
}

// 3. CGCSOCacheSubscribedJobUpToDate::BYieldingRunJobFromMsg (client:0xa8d2c0, server:0xb45150; 3ch, 190 B x2)
bool CGCSOCacheSubscribedJobUpToDate::BYieldingRunJobFromMsg(CProtoBufMsg<CMsgSOCacheSubscribedUpToDate>& msg) {
    CMsgSOCacheSubscribedUpToDate* pBody = msg.m_pBody;
    CGCClientSOExt* pClient = static_cast<CGCClientSOExt*>(static_cast<void*>(m_pGCClient));
    if (pBody->has_owner_soid()) {
        pClient->OnSOCacheSubscribedUpToDate(
            (GetSOIDFromProtoMsg(pBody->owner_soid()), GetSOIDFromProtoMsg(pBody->owner_soid())),
            pBody->version(),
            pBody->service_id(),
            pBody->sync_version(),
            pBody->service_list_size(),
            pBody->service_list().data(),
            nullptr);
    }
    return true;
}

// 4. CGCSOCreateJob::BYieldingRunJobFromMsg (client:0xa8d430, server:0xb452c0; 137 B x2)
bool CGCSOCreateJob::BYieldingRunJobFromMsg(CProtoBufMsg<CMsgSOSingleObject>& msg) {
    if (msg.m_pBody->has_owner_soid()) {
        CSOID owner;
        CSOIDProtoHelper::InitFromProto(&owner, msg.m_pBody->owner_soid());
        if (m_pGCClient->BCheckSOCacheUpdate(owner, msg.m_pBody->service_id(), 0x15, msg.m_pBody)) {
            static_cast<CGCClientSOExt*>(static_cast<void*>(m_pGCClient))->OnSOCreated(msg.m_pBody);
        }
    }
    return true;
}

// 5. CGCSOUpdateMultipleJob::BYieldingRunJobFromMsg (client:0xa8d5e0, server:0xb45470; 134 B x2)
bool CGCSOUpdateMultipleJob::BYieldingRunJobFromMsg(CProtoBufMsg<CMsgSOMultipleObjects>& msg) {
    if (msg.m_pBody->has_owner_soid()) {
        CSOID owner;
        CSOIDProtoHelper::InitFromProto(&owner, msg.m_pBody->owner_soid());
        if (m_pGCClient->BCheckSOCacheUpdate(owner, msg.m_pBody->service_id(), 0x1a, msg.m_pBody)) {
            static_cast<CGCClientSOExt*>(static_cast<void*>(m_pGCClient))->OnSOMultipleUpdated(msg.m_pBody);
        }
    }
    return true;
}

// 6. CSharedObjectTypeCache::AddObject (client:0xa96350, server:0xb548b0; 86 B x2)
bool CSharedObjectTypeCacheOps::AddObject(CSharedObjectWithType* pObj) {
    CSharedObjectVecView* pVec = static_cast<CSharedObjectVecView*>(static_cast<void*>(&m_vecObjects));
    int nCount = pVec->m_nCount;
    for (int i = 0; i < nCount; ++i) {
        if (static_cast<void*>(pVec->m_pMemory[i]) == static_cast<void*>(pObj)) {
            if (i >= 0) {
                return false;
            }
            break;
        }
    }
    pVec->AddToTail(pObj);
    return true;
}

// 7. CGCClientSharedObjectCache::AddObject (client:0xa962f0, server:0xb54850; 85 B x2)
bool CGCClientSOCacheOps::AddObject(CSharedObjectWithType* pObj) {
    CSharedObjectTypeCache* pTypeCache = CreateBaseTypeCache(pObj->GetTypeID());
    if (!static_cast<ISharedObjectTypeCacheDispatch*>(static_cast<void*>(pTypeCache))->AddObject(pObj)) {
        return false;
    }
    MarkDirty();
    return true;
}

// 8. CGCClientSharedObjectCache::Dump (client:0xa96670, server:0xb54bd0; 3ch, 146 B x2)
void CGCClientSOCacheOps::Dump() const {
    char szBuf[128];
    const char* pszOwner = CSOIDProtoHelper::Render(szBuf, GetOwner());
    g_EmitGroupSOCache.EmitInfoPlain("SharedObjectCache for %s (%d types):\n", pszOwner, m_vecTypeCaches.m_Size);
    for (int i = 0; i < m_vecTypeCaches.m_Size; ++i) {
        static_cast<CSharedObjectTypeCache*>(m_vecTypeCaches.m_Memory.m_pMemory[i])->Dump();
    }
}

// 9. CGCClientSharedObjectCache::RemoveAllObjectsWithoutDeleting (client:0xa96a90, server:0xb54ff0; 3ch, 130 B x2, exact-refs)
bool CGCClientSOCacheOps::RemoveAllObjectsWithoutDeleting() {
    int nRemoved = 0;
    for (int i = 0; i < m_vecTypeCaches.m_Size; ++i) {
        CSharedObjectTypeCache* pCache = static_cast<CSharedObjectTypeCache*>(m_vecTypeCaches.m_Memory.m_pMemory[i]);
        nRemoved += pCache->m_vecObjects.m_Size;
        static_cast<ISharedObjectTypeCacheDispatch*>(static_cast<void*>(pCache))->RemoveAllObjectsWithoutDeleting();
    }
    if (nRemoved > 0) {
        MarkDirty();
        return true;
    }
    return false;
}

// 12. CProtoBufMsgMemoryPoolBase::Free (client:0xa98120, server:0xb53260; 46 B x2)
void CProtoBufMsgMemoryPoolBase::Free(google::protobuf::Message* pMsg) {
    pMsg->Clear();
    --m_unAllocCount;
    m_pTSQueueFreeObjects->PushItem(pMsg);
}

// 10. CProtoBufNetPacket::~CProtoBufNetPacket (client:0xa97e40, server:0xb52f80; 144 B x2)
CProtoBufNetPacket::~CProtoBufNetPacket() {
    google::protobuf::Message* pHeader = m_pHeader;
    google::protobuf::Message* pItem = pHeader;
    CProtoBufMsgMemoryPoolBase* pPool = GetProtoBufHeaderPool();
    pHeader->Clear();
    --pPool->m_unAllocCount;
    pPool->m_pTSQueueFreeObjects->PushItem(pItem);
    m_pNetPacket->Release();
}

// 11. CProtoBufMsgBase::~CProtoBufMsgBase (client:0xa97920, server:0xb52a60; 3ch, 192 B x2)
CProtoBufMsgBase::~CProtoBufMsgBase() {
    CRefCountedNetPacket* pPkt = static_cast<CRefCountedNetPacket*>(m_pHdr);
    if (pPkt) {
        if (_InterlockedExchangeAdd(&pPkt->m_nRefCount, -1) == 1) {
            if (pPkt->OnFinalRelease()) {
                delete pPkt;
            }
        }
        m_pHdr = nullptr;
    } else {
        google::protobuf::Message* pHeader = static_cast<google::protobuf::Message*>(m_pHdrRef);
        if (pHeader) {
            google::protobuf::Message* pItem = pHeader;
            CProtoBufMsgMemoryPoolBase* pPool = GetProtoBufHeaderPool();
            pHeader->Clear();
            --pPool->m_unAllocCount;
            pPool->m_pTSQueueFreeObjects->PushItem(pItem);
        }
    }
    m_pHdrRef = nullptr;
}

// 13. CUtlVectorEmitGroupEntry::Purge (client:0xa9ff00, server:0xb50660; 5ch, 197 B x2)
void CUtlVectorEmitGroupEntry::Purge() {
    for (int i = m_Size - 1; i >= 0; --i) {
        m_pMemory[i].~CGCEmitGroupEntry();
    }
    m_Size = 0;
    if ((m_nGrowSize & 0xC0000000) == 0) {
        if (m_pMemory) {
            g_pMemAlloc->Free(m_pMemory);
            m_pMemory = nullptr;
        }
        m_nAllocationCount = 0;
    }
}

// 14. CGCClientSOExt::BSendMessage (client:0xa8c4c0, server:0xb44350; 42 B x2)
bool CGCClientSOExt::BSendMessage(CProtoBufMsgBase& msg) {
    CProtoBufGCClientSendHandler handler(static_cast<CGCClientSOHandler*>(static_cast<void*>(this)));
    return BSendProtoBufMsgBase(&msg, handler);
}

// 15. CGCClientJobStartOps::StartJobFromUI (client:0xa8a170, server:0xb42000; 37 B x2)
void CGCClientJobStartOps::StartJobFromUI(void* pParam, int32_t nArg) {
    *static_cast<int32_t*>(static_cast<void*>(&m_pWaitingOn)) = nArg;
    InitJob(pParam);
    m_nFlags |= 1u;
    Start(nullptr);
}

// 16. CEmitGroupSO::EmitInfoPlain (client:0xaa0580, server:0xb41480; 55 B x2)
void CEmitGroupSO::EmitInfoPlain(const char* pszFmt, ...) {
    va_list ap;
    va_start(ap, pszFmt);
    static_cast<CEmitGroupWorkPool*>(this)->EmitV(0, 3, 3, pszFmt, ap);
    va_end(ap);
}

// 17. moved to gcsdk_client_so_subscribed.cpp (CGCClientSharedObjectCache::BParseCacheSubscribedMsg)

// 18. CWorkThreadPool::StartWorkThreads (client:0xaa6880, server:0xb595e0; 3ch, 170 B x2)
void CWorkThreadPool::StartWorkThreads(int32_t cThreads, void* pCallback, bool bStartImmediately) {
    m_bStarted = true;
    m_bAllowDynamic = true;
    m_pCallback = pCallback;
    m_nMinThreads = (cThreads >= 1) ? cThreads : 1;
    if (bStartImmediately) {
        m_MutexThreads.Lock("C:\\buildworker\\dac_rel_win64\\build\\src\\gcsdk\\workthreadpool.cpp", 0x1ae);
        while (m_vecWorkThreads.Count() < m_nMinThreads) {
            if (!BStartOneThread()) {
                break;
            }
        }
        m_MutexThreads.Unlock();
    }
}

// 19. CWorkThreadPool::BDispatchCompletedWorkItems (client:0xaa5b90, server:0xb588f0; 3ch, 204 B x2)
bool CWorkThreadPool::BDispatchCompletedWorkItems(const uint64_t* pLimitTime) {
    CheckIdleThreads();
    CWorkItem* pItem = PopCompletedWorkItem();
    while (pItem) {
        uint64_t ulSeq = pItem->m_ulSeq;
        if (!pItem->BOnCompleted(GetGCSDKCoJobMgr())) {
            const char* pszName = m_szName;
            g_EmitGroupWorkPool.EmitWarning(
                2,
                "Work Item for Work Pool %s completed but job no longer existed to notify\n",
                pszName ? pszName : "UNKNOWN");
        }
        m_ulLastDispatched = ulSeq;
        if (Plat_RelativeTicks() >= *pLimitTime) {
            break;
        }
        pItem = PopCompletedWorkItem();
    }
    return m_pCompleted->Count() > 0;
}

} // namespace GCSDK
