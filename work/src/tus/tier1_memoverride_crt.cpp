// src: public/tier0/memoverride.cpp; imp:tier0.dll!g_pMemAlloc;
//      host.dll:0x1ee380 (66B), 0x1ee3d0 (117B), server.dll:0x9934b0/0x993500, client.dll:0x8d90f0/0x8d9140 (exact-refs).
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`).

#include <string.h>
#include "source2/tier1/tier1_memoverride_crt.h"

void* MemAlloc_Calloc(size_t count, size_t size) {
    size_t nBytes = count * size;
    void* p = g_pMemAlloc->Alloc(nBytes);
    memset(p, 0, nBytes);
    return p;
}

void* MemAlloc_Recalloc(void* pMem, size_t count, size_t size) {
    size_t nBytes = count * size;
    size_t nOldSize = static_cast<IMemAllocExtended*>(g_pMemAlloc)->GetSize(pMem);
    void* pNew = g_pMemAlloc->Realloc(pMem, nBytes);
    if (nBytes > nOldSize) {
        memset(static_cast<char*>(pNew) + nOldSize, 0, nBytes - nOldSize);
    }
    return pNew;
}
