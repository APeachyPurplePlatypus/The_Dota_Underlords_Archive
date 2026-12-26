// src: host.dll:0x281f40 / server.dll:0xb5fb00 / client.dll:0xaac420 (152 B x3; KeyValues3 external binary blob setter,
//      KV3 typeEx 0x37; adjacent to KeyValues3::SetStringExternal at host.dll:0x281fe0;
//      called by host.dll:0x28a420 @ 0x28a728 and 0x28b590 @ 0x28b84f alongside KeyValues3::SetBinaryBlob 0x284ca0);
//      reuses work/src/host.dll/kv3_core_common.h read-only.
// Area: tier1 | canonical recipe 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include /Iwork/src/host.dll.

#define SOURCE2_NO_GLOBAL_NEW
#include "kv3_core_common.h"

struct KV3BinaryBlobExternal_t {
    size_t m_nSize;
    const void* m_pData;
};
static_assert(sizeof(KV3BinaryBlobExternal_t) == 0x10, "KV3BinaryBlobExternal_t size");

static inline KV3BinaryBlobExternal_t* AllocExternalBinaryBlob(const void* pData, int nBytes) {
    KV3BinaryBlobExternal_t* pBuf = static_cast<KV3BinaryBlobExternal_t*>(g_pMemAlloc->Alloc(sizeof(KV3BinaryBlobExternal_t)));
    pBuf->m_pData = pData;
    pBuf->m_nSize = static_cast<size_t>(nBytes);
    return pBuf;
}

// src: guess - KeyValues3::SetBinaryBlobExternal (0x281f40, typeEx 0x37 non-copying external binary blob)
struct KeyValues3ExternalBlobOps : public KeyValues3 {
    void SetBinaryBlobExternal(const void* pData, int nBytes);
};

// host.dll:0x281f40 / server.dll:0xb5fb00 / client.dll:0xaac420 (152 B x3)
void KeyValues3ExternalBlobOps::SetBinaryBlobExternal(const void* pData, int nBytes) {
    SetTypeEx(0x37);
    m_nValue = (nBytes == 0) ? 0 : reinterpret_cast<uint64_t>(AllocExternalBinaryBlob(pData, nBytes));
}
