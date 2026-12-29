#pragma once
// src: public SDK gcsdk/msgprotobuf.h (CProtoBufMsg<T>::CProtoBufMsg(MsgType_t));
//      str "CProtoBufMsg::CProtoBufMsg( MsgType_t )", "Networking",
//          "C:\buildworker\dac_rel_win64\build\src\public\gcsdk\msgprotobuf.h" (lines 0x161, 0x168);
//      verified in client.dll:0x8f2ec0 (CInventoryManager::SortBackpackBy).
// Kept out of gcsdk_protobufmsg.h so users that do not construct CProtoBufMsg(eMsg) do not pull in vprof.h or steammessages.pb.h.

#include "source2/gcsdk_mempool_ctor.h"
#include "source2/gcsdk_protobufmsg.h"
#include "source2/tier0/vprof.h"

namespace GCSDK {

template <typename PB_OBJECT_TYPE>
CProtoBufMsg<PB_OBJECT_TYPE>::CProtoBufMsg(uint32_t eMsg) : CProtoBufMsgBase(eMsg), m_pBody(nullptr) {
    VPROF_BUDGET("CProtoBufMsg::CProtoBufMsg( MsgType_t )", "Networking");
    if (!s_bPoolInit) {
        g_ProtoBufPoolMutex.Lock("C:\\buildworker\\dac_rel_win64\\build\\src\\public\\gcsdk\\msgprotobuf.h", 0x161);
        if (!s_bPoolInit) {
            CProtoBufMsgMemoryPool<PB_OBJECT_TYPE>* pPool = ::new CProtoBufMsgMemoryPool<PB_OBJECT_TYPE>();
            s_pPool = pPool;
            GetProtoBufPoolMgr()->RegisterPool(pPool);
            s_bPoolInit = true;
        }
        g_ProtoBufPoolMutex.Unlock("C:\\buildworker\\dac_rel_win64\\build\\src\\public\\gcsdk\\msgprotobuf.h", 0x168);
    }
    m_pBody = static_cast<PB_OBJECT_TYPE*>(static_cast<void*>(s_pPool->Alloc()));
}

} // namespace GCSDK
