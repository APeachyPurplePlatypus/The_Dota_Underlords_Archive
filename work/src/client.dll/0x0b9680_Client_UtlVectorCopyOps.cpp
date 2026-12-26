// src: RTTI (.?AVCSkeletonAnimationHistoryContext@@ in client.dll)
//      disasm (client.dll:0x0b9680, 0x323c80, 0x763380, 0x322330)
// Client CUtlVector copy-assignment, tagged-string copy, history append, and recursive ancestor collection.

#include "source2/client_utlvector_copy_ops.h"

CClientInt32VectorOps& CClientInt32VectorOps::CopyAssign(const CClientInt32VectorOps& other) {
    if (&other != this) {
        int32_t nNewCount = other.m_Size;
        int32_t nDelta = nNewCount - m_Size;
        if (nDelta > 0) {
            InsertRangeAt(m_Size, nDelta);
        } else if (nDelta < 0) {
            m_Size = nNewCount;
        }
        for (int32_t i = 0; i < nNewCount; ++i) {
            m_Memory[i] = other.m_Memory[i];
        }
    }
    return *this;
}

void CClientTaggedStringVector::CopyFromOther(const CClientTaggedStringVector& other) {
    if (&other == this) {
        return;
    }
    int32_t nNewCount = other.m_Size;
    int32_t nDelta = nNewCount - m_Size;
    if (nDelta > 0) {
        InsertEntriesAt(m_Size, nDelta);
    } else if (nDelta < 0) {
        int32_t nRemove = -nDelta;
        for (int32_t i = m_Size - nRemove; i < m_Size; ++i) {
            Destruct(&m_Memory[i]);
        }
        m_Size -= nRemove;
    }
    for (int32_t i = 0; i < nNewCount; ++i) {
        m_Memory[i] = other.m_Memory[i];
    }
}

void CClientSkelAnimHistoryList::AddHistoryRecord(void* pRecord) {
    m_HistoryEntries.AddToTail(pRecord);
}

void CClientHierarchyChainNode::CollectAncestorChain(CUtlVector<CClientHierarchyChainNode*>& outChain) {
    if (m_pParentNode) {
        m_pParentNode->CollectAncestorChain(outChain);
    }
    outChain.AddToTail(this);
}
