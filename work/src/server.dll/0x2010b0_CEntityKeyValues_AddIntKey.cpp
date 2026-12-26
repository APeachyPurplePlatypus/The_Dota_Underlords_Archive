// src: guess - appends a new integer entry (FIELD_INT32 == 5) to CEntityKeyValues::m_Keys and m_Values
//      and returns the new index (server.dll:0x2010b0, 220 B; sibling of 0x1fc8a0_CEntityKeyValues_SetEHandle.cpp).
#include "source2/entity_common.h"
#include "source2/fieldtype.h"

using KeyVector = CUtlLeanVectorFixedGrowable<uint32_t, 9, short>::BaseClass;
using ValueVector = CUtlLeanVectorImpl<CUtlLeanVectorBase<CEntityKeyValues::KeyValueInfo_t, short>,
                                       CEntityKeyValues::KeyValueInfo_t, short>;
extern template short KeyVector::AddToTail();   // server.dll:0x209f10
extern template short ValueVector::AddToTail(); // server.dll:0x20a600

static CEntityKeyValues::KeyValueInfo_t* ValueBase(ValueVector& values) {
    if (!values.m_nAllocated)
        return nullptr;
    return values.m_pElements;
}

static void AssignInt(CEntityKeyValues::KeyValueInfo_t& entry, int32_t nValue) {
    if (entry.m_nFlags & 1)
        entry.m_nFlags &= ~1;
    entry.m_nValue64 = 0;
    entry.m_nType = FIELD_INT32;
    entry.m_nValue = nValue;
}

// server.dll:0x2010b0 (220 B)
int CEntityKeyValues_AddIntKey(CEntityKeyValues* pKV, CUtlStringToken key, const int32_t& nValue, const char* pszKeyName) {
    int index = pKV->m_Keys.KeyVector::AddToTail();
    pKV->m_Keys[index] = key.m_nHashCode;
    pKV->m_Values.AddToTail();
    AssignInt(ValueBase(pKV->m_Values)[index], nValue);
    ValueBase(pKV->m_Values)[index].m_pszKeyName = pszKeyName;
    return index;
}
