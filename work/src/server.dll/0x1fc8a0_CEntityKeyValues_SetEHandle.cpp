// src: guess - set an entity handle by key hash, rejecting named attributes (server.dll:0x1fc8a0).
#include "source2/entity_common.h"
#include "source2/fieldtype.h"

extern "C" __declspec(dllimport) void Warning(const char* format, ...);

using KeyVector = CUtlLeanVectorFixedGrowable<uint32_t, 9, short>::BaseClass;
using ValueVector = CUtlLeanVectorImpl<CUtlLeanVectorBase<CEntityKeyValues::KeyValueInfo_t, short>,
                                     CEntityKeyValues::KeyValueInfo_t, short>;
extern template short KeyVector::AddToTail();   // server.dll:0x209f10
extern template short ValueVector::AddToTail(); // server.dll:0x20a600

// src: guess - heap-only value vector, with the early return also used by its const Base().
static CEntityKeyValues::KeyValueInfo_t* ValueBase(ValueVector& values) {
    if (!values.m_nAllocated)
        return nullptr;
    return values.m_pElements;
}

// src: guess - clear the old value's flag and reset storage before assigning the handle.
static void AssignHandle(CEntityKeyValues::KeyValueInfo_t& entry, CBaseHandle handle) {
    if (entry.m_nFlags & 1)
        entry.m_nFlags &= ~1;
    entry.m_nValue64 = 0;
    entry.m_nType = FIELD_EHANDLE;
    entry.m_nValue = handle.m_Index;
}

void CEntityKeyValues::SetEHandle(CUtlStringToken key, const CBaseHandle& handle) {
    if (m_nLockCount > 0)
        return;

    int index = -1;
    for (int i = 0; i < m_Keys.Count(); ++i) {
        if (m_Keys[i] == key.m_nHashCode) {
            index = i;
            break;
        }
    }
    if (index >= 0) {
        if (ValueBase(m_Values)[index].m_pszKeyName) {
            Warning("Attempted to set attribute %s as if it was a non-attribute key!\n",
                    ValueBase(m_Values)[index].m_pszKeyName);
            return;
        }
        AssignHandle(ValueBase(m_Values)[index], handle);
    } else {
        index = m_Keys.KeyVector::AddToTail();
        m_Keys[index] = key.m_nHashCode;
        m_Values.AddToTail();
        AssignHandle(ValueBase(m_Values)[index], handle);
        ValueBase(m_Values)[index].m_pszKeyName = nullptr;
    }
}
