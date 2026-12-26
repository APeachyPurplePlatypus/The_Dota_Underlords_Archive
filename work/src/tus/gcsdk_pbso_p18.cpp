// src: RTTI (.?AVCProtoBufSharedObjectBase@GCSDK@@, .?AVCSharedObjectTypeCache@GCSDK@@,
//            .?AVCGCPingJob@GCSDK@@, .?AVCGCSOCacheUnsubscribedJob@GCSDK@@,
//            .?AVCGCSODestroyJob@GCSDK@@, .?AVCGCSOUpdateJob@GCSDK@@);
// Reconstructed Source 2 GCSDK Translation Unit (Phase 18 Milestone 2):
//   - CProtoBufSharedObjectBase::{Dump, BAddDestroyToMessage, BAddToMessage, BIsKeyLess} (client+server, 20 rows)
//   - CSharedObjectTypeCache::{Dump, EnsureCapacity} (client+server, 12 rows)
//   - CGCPingJob::{BRunFromPacket, BYieldingRunJobFromMsg} (client+server, 4 rows)
//   - CGCSOCacheUnsubscribedJob::BYieldingRunJobFromMsg (client+server, 2 rows)
//   - CGCSODestroyJob::BYieldingRunJobFromMsg (client+server, 2 rows)
//   - CGCSOUpdateJob::BYieldingRunJobFromMsg (client+server, 2 rows)

#include "source2/gcsdk_pbso_p18.h"

namespace GCSDK {

bool CProtoBufMsg<CMsgGCClientPing>::s_bPoolInit = false;
CProtoBufMsgMemoryPool<CMsgGCClientPing>* CProtoBufMsg<CMsgGCClientPing>::s_pPool = nullptr;

bool CProtoBufSharedObjectBase::BIsKeyLess(const CSharedObject& soRHS) const {
    const google::protobuf::Message* pObjLHS = GetPObject();
    const google::protobuf::Message* pObjRHS = static_cast<const CProtoBufSharedObjectBase&>(soRHS).GetPObject();
    const google::protobuf::Descriptor* pDesc = pObjLHS->GetDescriptor();
    for (int i = 0; i < pDesc->field_count(); ++i) {
        const google::protobuf::FieldDescriptor* pField = pDesc->field(i);
        if (pField->options().GetExtension(key_field)) {
            if (BIsProtoBufFieldLess(pObjLHS, pObjRHS, pField, pField))
                return true;
            if (BIsProtoBufFieldLess(pObjRHS, pObjLHS, pField, pField))
                return false;
        }
    }
    return false;
}

// server.dll:0xb409b0 (374 B)
void CProtoBufSharedObjectBase::Dump(const google::protobuf::Message& msg) {
    CUtlVector<char*> vecLines;
    V_SplitString(msg.DebugString().c_str(), "\n", vecLines);
    for (int i = 0; i < vecLines.Count(); ++i) {
        g_EmitGroupSO.EmitInfo(1, 1, "%s\n", vecLines[i]);
    }
    // V_SplitString hands out heap copies; they are freed one by one and the vector goes out of scope
    for (int i = 0; i < vecLines.Count(); ++i) {
        g_pMemAlloc->Free(vecLines[i]);
    }
}

void CProtoBufSharedObjectBase::Dump() const {
    Dump(*GetPObject());
}

bool CProtoBufSharedObjectBase::BAddToMessage(std::string* pOut) const {
    return GetPObject()->SerializeToString(pOut);
}

bool CProtoBufSharedObjectBase::BAddDestroyToMessage(std::string* pOut) const {
    google::protobuf::Message* pObj = GetPObject();
    const google::protobuf::Descriptor* pDesc = pObj->GetDescriptor();
    google::protobuf::Message* pTemp = pObj->New();
    for (int i = 0; i < pDesc->field_count(); ++i) {
        const google::protobuf::FieldDescriptor* pField = pDesc->field(i);
        if (pField->options().GetExtension(key_field)) {
            CopyProtoBufField(pTemp, pObj, pField, pField);
        }
    }
    pTemp->SerializeToString(pOut);
    delete pTemp;
    return true;
}

void CSharedObjectTypeCache::Dump() const {
    if (m_vecObjects.m_Size == 0)
        return;
    const char* pszName = GetSharedObjectTypeName(m_nTypeID);
    g_EmitGroupSOCache.EmitInfoPlain("---------------------------------------------------\n");
    g_EmitGroupSOCache.EmitInfoPlain("%s ID:%d (%d objects):\n", pszName ? pszName : "[unknown]", m_nTypeID, m_vecObjects.m_Size);
    g_EmitGroupSOCache.EmitInfoPlain("---------------------------------------------------\n");
    for (int i = 0; i < m_vecObjects.m_Size; ++i) {
        m_vecObjects.m_Memory.m_pMemory[i]->Dump();
    }
}

void CSharedObjectTypeCache::EnsureCapacity(int32_t num) {
    if (m_vecObjects.m_Memory.m_nAllocationCount >= num)
        return;
    uint32_t nFlags = static_cast<uint32_t>(m_vecObjects.m_Memory.m_nGrowSize) & 0xC0000000u;
    if ((nFlags & 0x7FFFFFFFu) != 0)
        return;
    m_vecObjects.m_Memory.m_pMemory = static_cast<CSharedObject**>(UtlMemoryGrowRealloc(
        m_vecObjects.m_Memory.m_pMemory,
        nFlags == 0,
        static_cast<size_t>(num) * sizeof(CSharedObject*),
        static_cast<size_t>(m_vecObjects.m_Memory.m_nAllocationCount) * sizeof(CSharedObject*)));
    if ((m_vecObjects.m_Memory.m_nGrowSize & 0xC0000000) != 0) {
        m_vecObjects.m_Memory.m_nGrowSize &= 0x3FFFFFFF;
    }
    m_vecObjects.m_Memory.m_nAllocationCount = num;
}

bool CGCPingJob::BRunFromPacket(::IMsgNetPacket* pPacket) {
    CProtoBufMsg<CMsgGCClientPing> msg;
    msg.m_pBody = static_cast<CMsgGCClientPing*>(AllocPingMsgBody());
    if (!msg.BInitFromNetPacket(pPacket))
        return false;
    return BYieldingRunJobFromMsg(msg);
}

bool CGCPingJob::BYieldingRunJobFromMsg(CProtoBufMsg<CMsgGCClientPing>& msg) {
    CProtoBufMsg<CMsgGCClientPing> msgOut(0xbba);
    msgOut.m_pBody->CopyFrom(*msg.m_pBody);
    uint64_t ulJobSrc = static_cast<CMsgProtoBufHeader*>(msg.m_pHdrRef)->job_id_source();
    if (ulJobSrc != 0xffffffffffffffffULL) {
        static_cast<CMsgProtoBufHeader*>(msgOut.m_pHdrRef)->set_job_id_target(ulJobSrc);
    }
    CProtoBufGCClientSendHandler handler(m_pGCClient);
    SendProtoBufMsgBase(&msgOut, handler);
    return true;
}

bool CGCSOCacheUnsubscribedJob::BYieldingRunJobFromMsg(CProtoBufMsg<CMsgSOCacheUnsubscribed>& msg) {
    if (msg.m_pBody->has_owner_soid()) {
        CSOID owner;
        CSOIDProtoHelper::InitFromProto(&owner, msg.m_pBody->owner_soid());
        if (LoggingSystem_IsChannelEnabled(g_nLogGCClientChannel, static_cast<LoggingSeverity_t>(1))) {
            char szBuf[128];
            const char* pszOwner = CSOIDProtoHelper::Render(szBuf, owner);
            LoggingSystem_Log(g_nLogGCClientChannel, static_cast<LoggingSeverity_t>(1), "CGCSOCacheUnsubscribedJob(owner=%s)\n", pszOwner);
        }
        m_pGCClient->RemoveSOCache(owner);
    }
    return true;
}

bool CGCSODestroyJob::BYieldingRunJobFromMsg(CProtoBufMsg<CMsgSOSingleObject>& msg) {
    if (msg.m_pBody->has_owner_soid()) {
        CSOID owner;
        CSOIDProtoHelper::InitFromProto(&owner, msg.m_pBody->owner_soid());
        if (m_pGCClient->BCheckSOCacheUpdate(owner, msg.m_pBody->service_id(), 0x17, msg.m_pBody)) {
            m_pGCClient->OnSODestroyed(msg.m_pBody);
        }
    }
    return true;
}

bool CGCSOUpdateJob::BYieldingRunJobFromMsg(CProtoBufMsg<CMsgSOSingleObject>& msg) {
    if (msg.m_pBody->has_owner_soid()) {
        CSOID owner;
        CSOIDProtoHelper::InitFromProto(&owner, msg.m_pBody->owner_soid());
        if (m_pGCClient->BCheckSOCacheUpdate(owner, msg.m_pBody->service_id(), 0x16, msg.m_pBody)) {
            m_pGCClient->OnSOUpdated(msg.m_pBody);
        }
    }
    return true;
}

} // namespace GCSDK
