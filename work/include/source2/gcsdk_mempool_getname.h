#pragma once
// src: slot 1 of the CProtoBufMsgMemoryPool<T> vtables, one body per message (client.dll:0x1219d0, server.dll:0x372e40, ...).
//      Separate from gcsdk_mempool.h because it needs the complete CUtlString. The name goes through the default instance of the
//      generated message; its once check is inlined, so these functions are built together with the message objects (/GL).
#include "source2/gcsdk_mempool.h"
#include "source2/tier1/utlstring.h"

namespace GCSDK {

template <typename PB_OBJECT_TYPE>
CUtlString CProtoBufMsgMemoryPool<PB_OBJECT_TYPE>::GetName() {
    return CUtlString(PB_OBJECT_TYPE::default_instance().GetTypeName().c_str());
}

} // namespace GCSDK
