// src: kv3lib CKV3TreeIterator::CKV3TreeIterator(KeyValues3*) (host.dll:0x27d9c0, 282 B chained; 34 callers in kv3format_manager.cpp).
#include "source2/tier1/kv3.h"

CKV3TreeIterator::CKV3TreeIterator(KeyValues3* pRoot) : m_vecStack() {
    m_vecStack.m_Size = 0;
    if (pRoot) {
        int idx = m_vecStack.m_Size;
        if (idx == m_vecStack.m_Memory.NumAllocated()) {
            m_vecStack.m_Memory.CUtlMemoryKV3<CKV3TreeIterEntry>::Grow(1);
        }
        ++m_vecStack.m_Size;
        CKV3TreeIterEntry& e = m_vecStack.m_Memory.m_pMemory[idx];
        e.m_nIndex = -1;
        e.m_pKV = pRoot;
    }
}
