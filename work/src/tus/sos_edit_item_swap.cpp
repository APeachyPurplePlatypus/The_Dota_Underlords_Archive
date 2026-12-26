// src: schema (work/schemas/server.dll.json & client.dll.json: SosEditItemInfo_t, sizeof 0x30);
//      RTTI (.?AV?$CSchemaUtlVectorManipulator@V?$CUtlVector@USosEditItemInfo_t@@V?$CUtlMemory@USosEditItemInfo_t@@H@@@@@@);
//      disasm server.dll:0x6d9920 / client.dll:0x5bc030 (426 B x2).
// Reconstructed Source 2 CSchemaUtlVectorManipulator<CUtlVector<SosEditItemInfo_t>>::SwapElements.

#include "../../include/source2/sos_edit_item.h"

template <typename TVector>
void CSchemaUtlVectorManipulator<TVector>::SwapElements(void* pVec, int i, int j) {
    TVector* pTypedVec = static_cast<TVector*>(pVec);
    typename TVector::ElemType_t tmp;
    tmp = pTypedVec->m_Memory.m_pMemory[i];
    pTypedVec->m_Memory.m_pMemory[i] = pTypedVec->m_Memory.m_pMemory[j];
    pTypedVec->m_Memory.m_pMemory[j] = tmp;
}

template class CSchemaUtlVectorManipulator<CUtlVector<SosEditItemInfo_t>>;
