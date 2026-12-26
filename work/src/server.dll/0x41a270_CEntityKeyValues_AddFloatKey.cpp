// src: disasm server.dll:0x41a270 (216 B); calls CUtlLeanVectorFixedGrowable<uint32_t,9,short>::AddToTail (0x209f10)
//      and CUtlLeanVectorBase<CEntityKeyValues::KeyValueInfo_t,short>::AddToTail (0x20a600); called from server.dll:0xb359b1.
#include "source2/entity_common.h"
#include "source2/fieldtype.h"

using KeyVector = CUtlLeanVectorFixedGrowable<uint32_t, 9, short>::BaseClass;
using ValueVector = CUtlLeanVectorImpl<CUtlLeanVectorBase<CEntityKeyValues::KeyValueInfo_t, short>,
                                       CEntityKeyValues::KeyValueInfo_t, short>;
extern template short KeyVector::AddToTail();   // server.dll:0x209f10
extern template short ValueVector::AddToTail(); // server.dll:0x20a600

// src: guess - heap-only value vector base pointer
static CEntityKeyValues::KeyValueInfo_t* ValueBase(ValueVector& values) {
    if (!values.m_nAllocated)
        return nullptr;
    return values.m_pElements;
}

// src: guess - clear flag and store float value into a KeyValueInfo_t slot
static void AssignFloat(CEntityKeyValues::KeyValueInfo_t& entry, const float& flValue) {
    float val = flValue;
    if (entry.m_nFlags & 1)
        entry.m_nFlags &= ~1;
    entry.m_nValue64 = 0;
    entry.m_nType = FIELD_FLOAT32;
    entry.m_flValue = val;
}

class CEntityKeyValuesFloatExt : public CEntityKeyValues {
public:
    // src: guess - append a float key-value pair and return its index (server.dll:0x41a270)
    int AddFloatKeyValue(CUtlStringToken key, const float& flValue, const char* pszKeyName);
};
static_assert(sizeof(CEntityKeyValuesFloatExt) == sizeof(CEntityKeyValues), "CEntityKeyValuesFloatExt size");

int CEntityKeyValuesFloatExt::AddFloatKeyValue(CUtlStringToken key, const float& flValue, const char* pszKeyName) {
    int index = m_Keys.KeyVector::AddToTail();
    m_Keys[index] = key.m_nHashCode;
    m_Values.AddToTail();
    AssignFloat(ValueBase(m_Values)[index], flValue);
    ValueBase(m_Values)[index].m_pszKeyName = pszKeyName;
    return index;
}
