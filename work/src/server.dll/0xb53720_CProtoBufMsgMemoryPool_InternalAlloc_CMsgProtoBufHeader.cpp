// src: RTTI .?AV?$CProtoBufMsgMemoryPool@VCMsgProtoBufHeader@@@GCSDK@@, slot 2 (server.dll:0xb53720, 47 B)
#include "source2/gcsdk_mempool.h"
#include "source2/tier1/utlmemory.h"
#include "steammessages.pb.h"

namespace GCSDK {

// slot 2, called by CProtoBufMsgMemoryPoolBase::Alloc when the free list is empty
template <typename T>
google::protobuf::Message* CProtoBufMsgMemoryPool<T>::InternalAlloc() {
    T* pMsg = static_cast<T*>(g_pMemAlloc->Alloc(sizeof(T)));
    Construct(pMsg);
    return pMsg;
}

template google::protobuf::Message* CProtoBufMsgMemoryPool<CMsgProtoBufHeader>::InternalAlloc();

} // namespace GCSDK
