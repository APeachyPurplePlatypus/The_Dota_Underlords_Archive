// src: guess - destructor releasing 13 CStrongHandle resources, a CResourceSubTree member, and a CUtlVector (host.dll:0x1c1350, 1373 B)
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/GL` LTCG, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).
#include <stddef.h>
#include <stdint.h>
#include "source2/resource_strong_handle.h"
#include "source2/tier1/utlvector.h"

struct CResourceSubTree {
    uint64_t m_pComparator;
    uint64_t m_pMemory;
    int32_t m_nAllocCount;
    int32_t m_nGrowSize;
    int32_t m_nRoot;
    int32_t m_nNumElements;
    int32_t m_nFirstFree;
    uint32_t m_nFlags;
    uint64_t m_pLastAlloc;
    uint64_t m_pExtra0;
    uint64_t m_pExtra1;
    uint64_t m_pExtra2;

    ~CResourceSubTree(); // src: host.dll:0x1c5100
};
static_assert(sizeof(CResourceSubTree) == 0x48, "CResourceSubTree size");

struct CResourceHandleBundle {
    uint64_t m_pOwner;
    CUtlVector<int> m_vecEntries;
    uint64_t m_nVersion;
    CResourceSubTree m_tree;
    CStrongHandle<void> m_hRes0;
    CStrongHandle<void> m_hRes1;
    CStrongHandle<void> m_hRes2;
    CStrongHandle<void> m_hRes3;
    CStrongHandle<void> m_hRes4;
    CStrongHandle<void> m_hRes5;
    CStrongHandle<void> m_hRes6;
    CStrongHandle<void> m_hRes7;
    CStrongHandle<void> m_hRes8;
    CStrongHandle<void> m_hRes9;
    CStrongHandle<void> m_hRes10;
    CStrongHandle<void> m_hRes11;
    CStrongHandle<void> m_hRes12;

    ~CResourceHandleBundle() = default;
};
static_assert(offsetof(CResourceHandleBundle, m_tree) == 0x28, "m_tree offset");
static_assert(offsetof(CResourceHandleBundle, m_hRes0) == 0x70, "m_hRes0 offset");
static_assert(sizeof(CResourceHandleBundle) == 0xd8, "CResourceHandleBundle size");

void DestroyResourceHandleBundle(CResourceHandleBundle* pBundle) {
    pBundle->~CResourceHandleBundle();
}
