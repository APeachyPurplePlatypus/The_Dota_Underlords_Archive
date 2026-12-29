// src: RTTI CNavObstacleSplit2Mgr (teardown server.dll:0xa22860 calls 0xa41270, 0xa41430, 0xa415f0);
//      disasm server.dll:0xa41270 (436 B, 5 chunks, exact-refs), 0xa41430 (442 B, 5 chunks, exact-refs),
//      0xa415f0 (436 B, 5 chunks, exact-refs), 0xa42080 (626 B), 0xa42300 (645 B), 0xa42590 (626 B).
//      Callers: polygon splitting and 2D convex hull routines (server.dll:0xa28250, 0xa29d30, 0xa417c0).
// Reconstructed Source 2 Translation Unit: chunked pool allocator for fixed-capacity nav polygon vectors
// (CUtlVectorFixed<int32_t, 14> edge IDs, CUtlVectorFixed<Vector, 14> 3D vertices, CUtlVectorFixed<Vector2D, 14> 2D vertices).
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, flags=["/Ob3", "/d2OptimizeMagicStatics-", "/fp:fast", "/Iwork/include"]).

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/mathlib_types.h"
#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlvector.h"

static_assert(sizeof(CUtlVectorFixed<int32_t, 14>) == 0x3c, "CUtlVectorFixed<int32_t, 14> size");
static_assert(sizeof(CUtlVectorFixed<Vector, 14>) == 0xac, "CUtlVectorFixed<Vector, 14> size");
static_assert(sizeof(CUtlVectorFixed<Vector2D, 14>) == 0x74, "CUtlVectorFixed<Vector2D, 14> size");

// guess: class and method names CNavFixedVectorPool, AllocBlock
// src: server.dll:0xa41270/0xa41430/0xa415f0 (~CNavFixedVectorPool), 0xa42080/0xa42300/0xa42590 (AllocBlock)
template <typename T>
class CNavFixedVectorPool {
public:
    CUtlVector<T*> m_vecFree;               // +0x00
    CUtlVector<CUtlVector<T>*> m_vecBlocks; // +0x18

    ~CNavFixedVectorPool() {
        for (CUtlVector<T>* pBlock : m_vecBlocks) {
            delete pBlock;
        }
    }

    void AllocBlock();
};

template <typename T>
void CNavFixedVectorPool<T>::AllocBlock() {
    CUtlVector<T>* pBlock = new CUtlVector<T>();
    m_vecBlocks.AddToTail(pBlock);
    pBlock->SetCountNonDestructively(32);
    m_vecFree.EnsureCapacity(m_vecFree.Count() + 32);
    for (int i = 0; i < 32; ++i) {
        m_vecFree.AddToTail(&(*pBlock)[i]);
    }
}

template CNavFixedVectorPool<CUtlVectorFixed<int32_t, 14>>::~CNavFixedVectorPool();   // server.dll:0xa41270 (436 B, 5 chunks, exact-refs)
template CNavFixedVectorPool<CUtlVectorFixed<Vector, 14>>::~CNavFixedVectorPool();    // server.dll:0xa41430 (442 B, 5 chunks, exact-refs)
template CNavFixedVectorPool<CUtlVectorFixed<Vector2D, 14>>::~CNavFixedVectorPool();  // server.dll:0xa415f0 (436 B, 5 chunks, exact-refs)
template void CNavFixedVectorPool<CUtlVectorFixed<int32_t, 14>>::AllocBlock();        // server.dll:0xa42080 (626 B)
template void CNavFixedVectorPool<CUtlVectorFixed<Vector, 14>>::AllocBlock();         // server.dll:0xa42300 (645 B)
template void CNavFixedVectorPool<CUtlVectorFixed<Vector2D, 14>>::AllocBlock();       // server.dll:0xa42590 (626 B)
