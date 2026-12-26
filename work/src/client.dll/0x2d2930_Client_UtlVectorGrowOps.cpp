// src: disasm (client.dll:0x2d2930, 0x6b1e70)
// Client CUtlVector AppendDefaultRecord and indirect AddToTail helpers.

#include "source2/client_utlvector_grow_ops.h"

ClientVecRecord12_t* CClientRecord12Vector::AppendDefaultRecord() {
    int32_t nElem = AddToTail();
    return &Element(nElem);
}

void CClientIndirectPtrVecOwner::AppendFromIndirectRef(void* pUnused, void* const* ppItem) {
    (void)pUnused;
    void* pItem = *ppItem;
    m_pTargetVector->AddToTail(pItem);
}
