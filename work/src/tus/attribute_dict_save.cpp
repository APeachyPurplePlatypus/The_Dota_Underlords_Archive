// src: RTTI .?AVCAttributeDictSaveDataOps@@ (vtable client.dll:0xcaea70), server.dll:0xb14700 and 0xb14ad0; slots 0 and 2 beside Restore and Clear.
// guess: the method names.
#include "source2/saverestore_ops_p20.h"
#include "source2/tier1/utlvector.h"

// Appends the attributes of an entity in the order of the blocks. guess: name; expanded in both functions below.
inline void CAttributeDictList::CollectEntries(CUtlVector<AttrDictEntry_t>& vecEntries) const {
    for (AttrDictBlock_t* pBlock = m_pHead; pBlock; pBlock = pBlock->m_pNext) {
        for (int i = 0; i < m_nBlockCapacity; ++i) {
            const AttrDictEntry_t& entry = pBlock->m_aItems[i];
            if (entry.m_nKey != m_nEmptyKey && entry.m_nKey != m_nDeletedKey) {
                AttrDictEntry_t& copy = vecEntries[vecEntries.AddToTail()];
                copy.m_nKey = entry.m_nKey;
                copy.m_nValue = entry.m_nValue;
            }
        }
    }
}

// server.dll:0xb14700 / client.dll:0xa698f0 (652 B)
void CAttributeDictSaveDataOps::Save(const AttrSaveFieldInfo_t& fieldInfo, IAttrSave* pSave) {
    CAttributeDict* pDict = *static_cast<CAttributeDict**>(fieldInfo.m_pField);
    if (!pDict)
        return;

    CUtlVector<AttrDictEntry_t> vecEntries;
    pDict->m_List.CollectEntries(vecEntries);

    int32_t nCount = vecEntries.Count();
    pSave->WriteInt(&nCount, 1);
    pSave->StartBlock();
    for (int i = 0; i < vecEntries.Count(); ++i) {
        uint32_t nKey = vecEntries[i].m_nKey;
        uint32_t nVal = vecEntries[i].m_nValue;
        pSave->WriteUInt(&nKey, 1);
        if ((nKey & 0xf8000000u) == 0x10000000u) {
            uint32_t hEnt = nVal;
            pSave->WriteEHandle(&hEnt, 1);
        } else {
            pSave->WriteUInt(&nVal, 1);
        }
    }
    pSave->EndBlock();
}

// server.dll:0xb14ad0 / client.dll:0xa69cc0 (468 B)
bool CAttributeDictSaveDataOps::IsEmpty(const AttrSaveFieldInfo_t& fieldInfo) {
    CAttributeDict* pDict = *static_cast<CAttributeDict**>(fieldInfo.m_pField);
    if (!pDict)
        return true;

    CUtlVector<AttrDictEntry_t> vecEntries;
    pDict->m_List.CollectEntries(vecEntries);
    return vecEntries.Count() == 0;
}
