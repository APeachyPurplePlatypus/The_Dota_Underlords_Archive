// src: imp:tier0.dll!g_pMemAlloc;
//      verified against server.dll:0xbf5110, 0xbed120, 0xc000e0 &
//                       client.dll:0xc0ff10, 0xc068d0, 0xc241c0.
// Canonical recipe: 14.29.30037 --profile valve -- /Iwork/include.

#include "source2/tier1_queue_table_p27.h"

// 1. CHashTableItemOps::ClearAll (server:0xbf5110 / client:0xc0ff10, 3ch 103 B x2)
void CHashTableItemOps::ClearAll() {
    for (int32_t i = 0; i < m_nCount; ++i) {
        if (IsSlotOccupied(i)) {
            ReleaseHashTableItem(m_pSlots[i].m_pItem);
        }
    }
}

// 2. CLockFreeQueueDrainOps::DrainOneIfClosing (server:0xbed120 / client:0xc068d0, 3ch 142 B x2)
void CLockFreeQueueDrainOps::DrainOneIfClosing() {
    ReleaseQueueLock();
    if (m_nQueueState != 3) {
        return;
    }
    void** pHeadSlot = &m_pHeadNext;
    CQueueDrainNode* pNode = static_cast<CQueueDrainNode*>(_InterlockedExchangePointer(pHeadSlot, nullptr));
    while (!pNode) {
        if (m_pTail == pHeadSlot) {
            return;
        }
        pNode = static_cast<CQueueDrainNode*>(_InterlockedExchangePointer(pHeadSlot, nullptr));
    }
    if (_InterlockedCompareExchangePointer(&m_pTail, pHeadSlot, pNode) != pNode) {
        do {
            void* pNext = pNode->m_pNext;
            if (pNext) {
                pNode->m_pNext = nullptr;
                *pHeadSlot = pNext;
                break;
            }
        } while (pNode != m_pTail || _InterlockedCompareExchangePointer(&m_pTail, pHeadSlot, pNode) != pNode);
    }
    delete pNode;
}

// 4. COwnedSubObjectHolder::ResetEntry (server:0xc000e0 / client:0xc241c0, 1ch 81 B x2)
void COwnedSubObjectHolder::ResetEntry() {
    delete m_pOwnedEntry;
    m_pOwnedEntry = nullptr;
}
