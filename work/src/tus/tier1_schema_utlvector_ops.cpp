// src: public/schemasystem/schemaclassbinding.h (CSchemaUtlVectorManipulator::{SetCount, RemoveMultiple});
//      client.dll:0x97e200 (106 B), client.dll:0x5bbf20 (249 B, 5 chunks),
//      server.dll:0x6d9810 (249 B, 5 chunks), server.dll:0x433e40 (310 B, 5 chunks),
//      server.dll:0x0c25b0 (309 B, 5 chunks).
#include "source2/tier1/schema_utlvector_ops.h"

void CSchemaUtlVectorByteOps::SetCount(void* pVec, int nCount) {
    CUtlVectorByteExt* v = static_cast<CUtlVectorByteExt*>(pVec);
    int delta = nCount - v->Count();
    if (delta > 0) {
        int elem = v->Count();
        v->GrowVectorOut(delta);
        int numToMove = v->m_Size - elem - delta;
        if ((numToMove > 0) && (delta > 0)) {
            memmove(&v->Element(elem + delta), &v->Element(elem), numToMove);
        }
    } else if (delta < 0) {
        v->m_Size = nCount;
    }
}

template class CSchemaUtlVectorRemoveOps<SosEditItemInfo_t>;
template class CSchemaUtlVectorRemoveOps<CUtlVectorSchemaOwned<uint32_t>>;
template class CSchemaUtlVectorRemoveOps<DACItemChoiceReward>;
