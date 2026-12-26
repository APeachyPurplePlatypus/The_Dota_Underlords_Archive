#include "source2/entity_data_instantiator.h"

struct physicspushlist_t; // src: RTTI - server.dll:0x76a780, slot 3

// src: guess - release the entity's physics push list and erase its table entry.
template <>
void CEntityDataInstantiator<physicspushlist_t>::DestroyData(CBaseEntity* entity)
{
    // The creation slot allocates 0x220 bytes at server.dll:0x76a82a.
    constexpr size_t allocationSize = 0x220;
    int i = m_Data.Find(entity);
    if (m_Data.IsValidHandle(i)) {
        ::operator delete(m_Data.m_table[i].m_Data, allocationSize);
        m_Data.RemoveAt(i);
    }
}
