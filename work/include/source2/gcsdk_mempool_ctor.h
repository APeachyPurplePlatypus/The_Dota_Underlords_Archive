#pragma once
// src: disasm server.dll:0xb445e0 (the constructor is expanded there): the two sizes come from the options of the message, 0x9b91e0 = ExtensionSet::GetInt32 in client.dll.
//      The extensions are those of steammessages.proto, client.dll:0x10ae2c0 (msgpool_soft_limit) and 0x10ae2b8 (msgpool_hard_limit).
// Needs /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src; kept out of gcsdk_mempool.h, which most users include without the generated messages.
#include "source2/gcsdk_mempool.h"
#include "steammessages.pb.h"

namespace GCSDK {

template <typename PB_OBJECT_TYPE>
CProtoBufMsgMemoryPool<PB_OBJECT_TYPE>::CProtoBufMsgMemoryPool()
    : CProtoBufMsgMemoryPoolBase(PB_OBJECT_TYPE::descriptor()->options().GetExtension(msgpool_soft_limit),
                                 PB_OBJECT_TYPE::descriptor()->options().GetExtension(msgpool_hard_limit)) {}

} // namespace GCSDK
