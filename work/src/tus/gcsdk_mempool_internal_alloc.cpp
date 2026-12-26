// src: RTTI .?AV?$CProtoBufMsgMemoryPool@V...@@@GCSDK@@, slot 2 of each vtable (47 B each); messages from gcsdk_gcmessages.proto
#include "source2/gcsdk_mempool.h"
#include "source2/tier1/utlmemory.h"
#include "gcsdk_gcmessages.pb.h"

namespace GCSDK {

// slot 2, called by CProtoBufMsgMemoryPoolBase::Alloc when the free list is empty
template <typename T>
google::protobuf::Message* CProtoBufMsgMemoryPool<T>::InternalAlloc() {
    T* pMsg = static_cast<T*>(g_pMemAlloc->Alloc(sizeof(T)));
    Construct(pMsg);
    return pMsg;
}

template google::protobuf::Message* CProtoBufMsgMemoryPool<CGCMsgCompressedMsgToClient>::InternalAlloc();      // client.dll:0xa8f450
template google::protobuf::Message* CProtoBufMsgMemoryPool<CMsgGCToClientPollConvarRequest>::InternalAlloc();  // client.dll:0xa8f510
template google::protobuf::Message* CProtoBufMsgMemoryPool<CMsgGCToClientPollConvarResponse>::InternalAlloc(); // client.dll:0xa8f540
template google::protobuf::Message* CProtoBufMsgMemoryPool<CMsgSOCacheSubscriptionRefresh>::InternalAlloc();   // client.dll:0xa8f5d0
template google::protobuf::Message* CProtoBufMsgMemoryPool<CMsgSOCacheUnsubscribed>::InternalAlloc();          // client.dll:0xa8f600

} // namespace GCSDK
