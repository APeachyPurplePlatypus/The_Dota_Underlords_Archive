// src: RTTI .?AVCProtoBufMsgBase@GCSDK@@ (vtable server.dll:0xc720b8 stored by this constructor), .?AVCProtoBufMsgMemoryPoolBase@GCSDK@@;
//      member roles from the pool constructor server.dll:0xb52760; the same inlined Alloc is in CProtoBufNetPacket::CProtoBufNetPacket
//      server.dll:0xb52900. Pool class: gcsdk_mempool.h.
#include "source2/gcsdk_p19.h"
#include "source2/gcsdk_mempool_alloc.h"

namespace GCSDK {

// server.dll:0xb52670 (201 B)
CProtoBufMsgBase::CProtoBufMsgBase(uint32_t eMsg) : m_pHdr(nullptr), m_pHdrRef(nullptr), m_eMsg(eMsg) {
    m_pHdrRef = GetProtoBufHeaderPool()->Alloc();
}

} // namespace GCSDK
