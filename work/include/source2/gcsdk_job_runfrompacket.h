#pragma once
// src: RTTI (GCSDK::CGCClientProtoJob<T> base of CGCToClientPollConvarJob, CGCSOCacheSubscribedJob,
//            CGCSOCacheSubscribedJobUpToDate, CGCSOCacheUnsubscribedJob, CGCSOUpdateMultipleJob,
//            CGCSOUpdateJob; client.dll + server.dll);
//      vtable server.dll:0xc70c58 (slot 11 +0x58 = BRunFromPacket, slot 12 +0x60 = BYieldingRunJobFromMsg);
//      str "C:\buildworker\dac_rel_win64\build\src\public\gcsdk\msgprotobuf.h" (line 0x161).
// Keeps gcsdk_job.h read-only; reuses unified CProtoBufMsg<T> & CProtoBufMsgMemoryPool<T> from gcsdk_protobufmsg.h.

#include "source2/gcsdk_protobufmsg.h"

namespace GCSDK {

class CGCClientProtoJobBase {
public:
    virtual void v00(); // +0x00
    virtual void v01(); // +0x08
    virtual void v02(); // +0x10
    virtual void v03(); // +0x18
    virtual void v04(); // +0x20
    virtual void v05(); // +0x28
    virtual ~CGCClientProtoJobBase(); // +0x30 (slot 6)
    virtual void v07(); // +0x38
    virtual void v08(); // +0x40
    virtual void v09(); // +0x48
    virtual void v10(); // +0x50
    virtual bool BRunFromPacket(IMsgNetPacket* pPacket) = 0; // +0x58 (slot 11)
};

template <typename PB_OBJECT_TYPE>
class CGCClientProtoJob : public CGCClientProtoJobBase {
public:
    virtual bool BRunFromPacket(IMsgNetPacket* pPacket) override {
        CProtoBufMsg<PB_OBJECT_TYPE> msg;
        if (!CProtoBufMsg<PB_OBJECT_TYPE>::s_bPoolInit) {
            g_ProtoBufPoolMutex.Lock("C:\\buildworker\\dac_rel_win64\\build\\src\\public\\gcsdk\\msgprotobuf.h", 0x161);
            if (!CProtoBufMsg<PB_OBJECT_TYPE>::s_bPoolInit) {
                CProtoBufMsgMemoryPool<PB_OBJECT_TYPE>* pPool = new CProtoBufMsgMemoryPool<PB_OBJECT_TYPE>();
                CProtoBufMsg<PB_OBJECT_TYPE>::s_pPool = pPool;
                GetProtoBufPoolMgr()->RegisterPool(pPool);
                CProtoBufMsg<PB_OBJECT_TYPE>::s_bPoolInit = true;
            }
            g_ProtoBufPoolMutex.Unlock();
        }
        msg.m_pBody = static_cast<PB_OBJECT_TYPE*>(static_cast<void*>(CProtoBufMsg<PB_OBJECT_TYPE>::s_pPool->Alloc()));
        if (!msg.BInitFromNetPacket(pPacket))
            return false;
        return BYieldingRunJobFromMsg(msg);
    }

    virtual bool BYieldingRunJobFromMsg(CProtoBufMsg<PB_OBJECT_TYPE>& msg) = 0; // +0x60 (slot 12)
};

} // namespace GCSDK
