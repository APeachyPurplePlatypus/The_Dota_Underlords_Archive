// src: RTTI .?AVCProtoBufMsgMemoryPoolBase@GCSDK@@ (vtable server.dll:0xc720d0 stored by this constructor);
//      str "CTSQueue<class google::protobuf::Message *,0>::CTSQueue" -- server.dll:0xb52760 (415 B).
//      gcsdk area recipe: 14.29.30037 valve, no extra flags. CTSListBase / CTSQueue constructors inline (include/w203_tslist.h).
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w203_tslist.h"

#include "../../include/source2/gcsdk_mempool.h"

namespace GCSDK {

CProtoBufMsgMemoryPoolBase::CProtoBufMsgMemoryPoolBase(uint32_t unTargetLow, uint32_t unTargetHigh)
    : m_unTargetLow(unTargetLow), m_unTargetHigh(unTargetHigh) {
    m_nFreeCount = 0;
    m_unAllocMissCount = 0;
    m_unAllocCount = 0;
    m_pTSQueueFreeObjects = new CTSQueue<google::protobuf::Message*>;
}

} // namespace GCSDK
