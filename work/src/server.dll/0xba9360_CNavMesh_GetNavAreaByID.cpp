// src: RTTI CNavMesh (server.dll:0xba9360, 291 B, 1 chunk); public Source SDK CNavMesh::GetNavAreaByID.
//      navlib_volumes.h CNavMesh::GetNavAreaByID / m_AreaHashTable (+0xd0); tier1/utlstablehashtable.h CUtlHashtable.
// Recipe: tier1 area, 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include.

#include "source2/navlib_volumes.h"
#include "source2/tier1/utlstablehashtable.h"

// src: server.dll:0xba9360 (291 B, 1 chunk, 0 relocs)
CNavArea* CNavMesh::GetNavAreaByID(uint32_t nID) const {
    const CUtlHashtable<uint32_t, CNavArea*>* pTable =
        reinterpret_cast<const CUtlHashtable<uint32_t, CNavArea*>*>(&m_AreaHashTable);
    UtlHashHandle_t h = pTable->Find(nID);
    if (h == pTable->InvalidHandle()) {
        return nullptr;
    }
    CNavArea* const* ppArea = &pTable->m_table[h]->GetValue();
    return ppArea ? *ppArea : nullptr;
}
