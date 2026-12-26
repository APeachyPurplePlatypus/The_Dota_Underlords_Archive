// src: schema (parallel entity update job worker), server.dll:0x8cc110 (99 B)
#include <cstdint>
#include <intrin.h>

struct CUpdatableEntity_8cc110 {
    void** m_pVTable;

    void RunParallelUpdate() {
        typedef void (*Fn)(CUpdatableEntity_8cc110*);
        reinterpret_cast<Fn>(m_pVTable[0x768 / 8])(this);
    }
};

struct CEntityList_8cc110 {
    int32_t m_nCount;
    int32_t m_nReserved;
    CUpdatableEntity_8cc110** m_ppEntities;
};

struct CJobState_8cc110 {
    CEntityList_8cc110* m_pList;
    long* m_pNextIndex;
};

struct CJobHolder_8cc110 {
    uint8_t m_aPrefix[0x10];
    CJobState_8cc110* m_pState;
};

struct CJobOuter_8cc110 {
    uint8_t m_aPrefix[0x20];
    CJobHolder_8cc110* m_pHolder;
};

struct CJobContext_8cc110 {
    uint8_t m_aPrefix[0x10];
    CJobOuter_8cc110* m_pOuter;

    void ExecuteParallelUpdate();
};

void CJobContext_8cc110::ExecuteParallelUpdate() {
    CJobState_8cc110* pState = m_pOuter->m_pHolder->m_pState;
    int32_t nCount = pState->m_pList->m_nCount;
    for (;;) {
        int32_t nIndex = static_cast<int32_t>(_InterlockedExchangeAdd(pState->m_pNextIndex, 1));
        if (nIndex >= nCount) {
            break;
        }
        pState->m_pList->m_ppEntities[nIndex]->RunParallelUpdate();
    }
}
