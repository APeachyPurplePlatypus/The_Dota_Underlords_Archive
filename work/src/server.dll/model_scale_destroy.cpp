#include "source2/entity_data_instantiator.h"

struct ModelScale; // src: RTTI - server.dll:0x76ac00, slot 3

// src: guess - release the entity's model scale data and erase its table entry.
template <>
void CEntityDataInstantiator<ModelScale>::DestroyData(CBaseEntity* entity)
{
    // The creation slot allocates 0x10 bytes at server.dll:0x76acaa.
    constexpr size_t allocationSize = 0x10;
    int i = m_Data.Find(entity);
    if (m_Data.IsValidHandle(i)) {
        ::operator delete(m_Data.m_table[i].m_Data, allocationSize);
        m_Data.RemoveAt(i);
    }
}
