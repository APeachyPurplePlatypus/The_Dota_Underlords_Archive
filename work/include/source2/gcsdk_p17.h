#pragma once
// src: RTTI (.?AVCSharedObjectCache@GCSDK@@, .?AV?$CProtoBufMsgMemoryPool@VCMsgProtoBufHeader@@@GCSDK@@,
//            .?AV?$CProtoBufMsgMemoryPool@VCMsgGCClientPing@@@GCSDK@@ in client.dll & server.dll);
//      str "C:\buildworker\dac_rel_win64\build\src\public\gcsdk\msgprotobuf.h" (line 353 / 0x161);
//      disasm client.dll:0xa96070 / server.dll:0xb545d0 (CSharedObjectCache::??_G, 282 B, 7ch, exact-refs),
//             client.dll:0xa97c80 / server.dll:0xb52dc0 (CProtoBufMsgMemoryPool<CMsgProtoBufHeader>::??_G, 167 B, 5ch),
//             client.dll:0xa98bc0 / server.dll:0xb53d00 (CProtoBufMsgMemoryPoolMgr::RegisterPool, 228 B, 5ch; singleton server:0xb53290),
// Phase 17 Track B standalone GCSDK header (reads tier0_memalloc.h, gcsdk_shared_object_cache.h,
// gcsdk_protobufmsg.h, and tier1/utlvector.h 100% read-only; zero frozen-header edits).

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/tier0_memalloc.h"
#include "source2/gcsdk_shared_object_cache.h"
#include "source2/gcsdk_protobufmsg.h"
#include "source2/tier1/utlvector.h"

namespace GCSDK {

// Minimal virtual interface for CSharedObjectCache::m_vecTypeCaches elements deleted via slot 0.
class ISharedObjectTypeCacheBase {
public:
    virtual ~ISharedObjectTypeCacheBase() = 0;
};

// Free-list queue at CProtoBufMsgMemoryPoolBase::m_pTSQueueFreeObjects (+0x08) for CMsgProtoBufHeader pool.
struct CProtoBufHeaderFreeList {
    bool PopItem(void** ppItem); // src: server.dll:0xb53870, client.dll:0xa98730
};

// Singleton pool manager returned by GetProtoBufPoolMgr() (server.dll:0xb53290):
// inherits CProtoBufMsgMemoryPoolBase (sizeof 0x28) and stores registered pools at +0x28..+0x40.
class CProtoBufMsgMemoryPoolMgr : public CProtoBufMsgMemoryPoolBase {
public:
    void RegisterPool(CProtoBufMsgMemoryPoolBase* pPool); // src: client.dll:0xa98bc0, server.dll:0xb53d00 (228 B, 5ch)

    CUtlVector<CProtoBufMsgMemoryPoolBase*> m_vecPools; // +0x28..+0x40
};
static_assert(offsetof(CProtoBufMsgMemoryPoolMgr, m_vecPools) == 0x28, "CProtoBufMsgMemoryPoolMgr::m_vecPools offset");
static_assert(sizeof(CProtoBufMsgMemoryPoolMgr) == 0x40, "CProtoBufMsgMemoryPoolMgr size");

} // namespace GCSDK
