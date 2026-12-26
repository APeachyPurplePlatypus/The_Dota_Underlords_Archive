#include "source2/entity_data_instantiator.h"

// src: guess - release the entity's physics update data and erase the table entry.
template <>
void CEntityDataInstantiator<vphysicsupdateai_t>::DestroyData(CBaseEntity* entity)
{
    // Allocation size from server.dll:0x76a6a6. The record's fields remain unknown.
    constexpr size_t allocationSize = 12;
    int i = m_Data.Find(entity);
    if (m_Data.IsValidHandle(i)) {
        ::operator delete(m_Data.m_table[i].m_Data, allocationSize);
        m_Data.RemoveAt(i);
    }
}
