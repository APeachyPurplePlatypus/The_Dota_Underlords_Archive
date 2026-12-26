#include "source2/entity_data_instantiator.h"

struct groundlink_t; // src: RTTI - server.dll:0x76aff0, slot 3

// src: guess - slot 2 allocates from this same pool at server.dll:0x76b093.
class CUtlMemoryPool {
public:
    void Free(void* block); // src: server.dll:0xbee110
};

extern CUtlMemoryPool g_GroundLinkPool; // src: server.dll:0x1282b98

// src: guess - return the ground link to its pool before erasing the entity key.
template <>
void CEntityDataInstantiator<groundlink_t>::DestroyData(CBaseEntity* entity)
{
    int i = m_Data.Find(entity);
    if (m_Data.IsValidHandle(i)) {
        g_GroundLinkPool.Free(m_Data.m_table[i].m_Data);
        auto& entry = m_Data.m_table[i];
        m_Data.DoRemove(entry.m_Key, entry.m_nFlagsAndHash & 0x3FFFFFFFu);
    }
}
