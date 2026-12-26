// src: RTTI .?AV?$CProtoBufMsgMemoryPool@VCMsgGCClientPing@@@GCSDK@@ (vtable client.dll:0xcb4e88, stored by the function);
//      str "C:\\buildworker\\dac_rel_win64\\build\\src\\public\\gcsdk\\msgprotobuf.h" (line 353). guess: name of the function.
#include "source2/gcsdk_protobufmsg.h"
#include "source2/gcsdk_mempool_ctor.h"
#include "gcsdk_gcmessages.pb.h"

namespace GCSDK {

// Lazy thread-safe protobuf body pool initializer & allocator (msgprotobuf.h:353).
template <typename PB_OBJECT_TYPE>
void* AllocProtoBufMsgBody() {
    if (!CProtoBufMsg<PB_OBJECT_TYPE>::s_bPoolInit) {
        g_ProtoBufPoolMutex.Lock("C:\\buildworker\\dac_rel_win64\\build\\src\\public\\gcsdk\\msgprotobuf.h", 353);
        if (!CProtoBufMsg<PB_OBJECT_TYPE>::s_bPoolInit) {
            CProtoBufMsg<PB_OBJECT_TYPE>::s_pPool = new CProtoBufMsgMemoryPool<PB_OBJECT_TYPE>();
            GetProtoBufPoolMgr()->RegisterPool(CProtoBufMsg<PB_OBJECT_TYPE>::s_pPool);
            CProtoBufMsg<PB_OBJECT_TYPE>::s_bPoolInit = true;
        }
        g_ProtoBufPoolMutex.Unlock();
    }
    return CProtoBufMsg<PB_OBJECT_TYPE>::s_pPool->Alloc();
}

template void* AllocProtoBufMsgBody<CMsgGCClientPing>(); // src: client.dll:0xa8bf50, server.dll:0xb43de0

} // namespace GCSDK
