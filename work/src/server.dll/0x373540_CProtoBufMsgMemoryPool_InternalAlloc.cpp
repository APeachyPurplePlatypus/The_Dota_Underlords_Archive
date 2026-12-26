// src: RTTI - GCSDK::CProtoBufMsgMemoryPool<CMsgGCToServerAllocateForMatchResponse>, slot 2
#include "source2/gcsdk_mempool.h"
// Generated with work/protos/split_initdefaults.py on gen/dac_gcmessages_server.pb.cc alone.
// The server calls InitDefaults out of line in pb_initdefaults_non_gl.cpp.
#include "../../protos/split/dac_gcmessages_server.pb.cc"

namespace GCSDK {

// slot 2, called by CProtoBufMsgMemoryPoolBase::Alloc when the free list is empty
template <typename T>
google::protobuf::Message* CProtoBufMsgMemoryPool<T>::InternalAlloc() {
    return new (g_pMemAlloc->Alloc(sizeof(T))) T;
}

template google::protobuf::Message* CProtoBufMsgMemoryPool<CMsgGCToServerAllocateForMatchResponse>::InternalAlloc();

} // namespace GCSDK
