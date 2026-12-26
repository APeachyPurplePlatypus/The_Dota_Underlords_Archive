// src: guess - remove element at index from CUtlVector<ElemBase*> member and return removed pointer (client.dll:0xa96cd0, server.dll:0xb55230)
#include "source2/tier1/utlvector.h"

struct ElemBase;

struct ElemPtrVectorOwner {
    void* m_pOwner;
    CUtlVector<ElemBase*> m_Elements;
};

// src: guess - remove element at index, shifting tail down with memmove, and return removed pointer
ElemBase* PtrVector_RemoveAndReturn(ElemPtrVectorOwner* pOwner, int nElem) {
    ElemBase* pRemoved = pOwner->m_Elements[nElem];
    pOwner->m_Elements.Remove(nElem);
    return pRemoved;
}
