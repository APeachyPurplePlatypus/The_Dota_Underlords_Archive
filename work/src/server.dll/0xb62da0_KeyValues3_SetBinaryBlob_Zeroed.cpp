// src: server.dll:0xb62da0 (153 B) KeyValues3::SetBinaryBlob(int): zero-filled binary blob of nBytes, the sibling of
//      SetBinaryBlob(const void*, int) (server.dll:0xb62c50, recorded); the blob is an 8-byte size header + payload.
//      kv3lib KeyValues3 core, server.dll 0xb5bc80-0xb64000.
// Canonical recipe: area=tier1 (14.29.30037, --profile valve, /fp:fast).

#include "../host.dll/kv3_core_common.h"

void KeyValues3::SetBinaryBlob(int nBytes) {
    SetTypeEx(7);
    if (nBytes == 0) {
        m_nValue = 0;
    } else {
        size_t nSize = (size_t)nBytes;
        uint64_t* pBuf = (uint64_t*)g_pMemAlloc->Alloc(nSize + 8);
        *pBuf = nSize;
        memset(pBuf + 1, 0, nSize);
        m_nValue = (uint64_t)pBuf;
    }
}
