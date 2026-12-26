#pragma once
// src: inlined in the CProtoBufMsgBase constructor server.dll:0xb52670 and in the CProtoBufNetPacket constructor server.dll:0xb52900.
//      Separate from gcsdk_mempool.h because it needs the complete CTSQueue.
#include "source2/gcsdk_mempool.h"
#include "../../src/server.dll/include/w203_tslist.h"

namespace GCSDK {

inline bool CProtoBufMsgMemoryPoolBase::PopItem(google::protobuf::Message** ppMsg) {
    return m_pTSQueueFreeObjects->PopItem(ppMsg) && *ppMsg;
}

inline google::protobuf::Message* CProtoBufMsgMemoryPoolBase::Alloc() {
    google::protobuf::Message* pMsg;
    if (PopItem(&pMsg)) {
        ++m_nFreeCount;
        uint32_t unQueued = m_pTSQueueFreeObjects->Count();
        if (unQueued > m_unTargetHigh || (unQueued > m_unTargetLow && m_nFreeCount % 6 == 0)) {
            google::protobuf::Message* pExtra;
            if (PopItem(&pExtra)) {
                InternalFree(pExtra);
            }
        }
    } else {
        ++m_unAllocMissCount;
        pMsg = InternalAlloc();
    }
    ++m_unAllocCount;
    return pMsg;
}

} // namespace GCSDK
