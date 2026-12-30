// src: guess - server.dll:0xa23270 resolves a navigation obstacle key through an entity index.
// The provider returns CEntityIndex by hidden pointer at virtual slot 1.
#include "source2/server_entity_index_lookup.h"
#include "source2/tier1/utlhashtable.h"

class INavObstacleEntityProvider {
public:
    virtual void Slot0() = 0;
    virtual CEntityIndex GetEntityIndex() const = 0;
};

struct NavObstacleBinding_t {
    INavObstacleEntityProvider* m_pProvider;
};

// src: public SDK tier1/generichash.h, HashInt64
static inline uint32_t HashInt64(uint64_t key) {
    key = (~key) + (key << 21);
    key = key ^ (key >> 24);
    key = (key + (key << 3)) + (key << 8);
    key = key ^ (key >> 14);
    key = (key + (key << 2)) + (key << 4);
    key = key ^ (key >> 28);
    key = key + (key << 31);
    return static_cast<uint32_t>(key);
}

class CNavObstacleEntityMap : public CUtlHashtable<uint64_t, NavObstacleBinding_t*> {
public:
    CBaseEntity* FindEntityByObstacleKey(uint64_t obstacleKey) const;
};

CBaseEntity* CNavObstacleEntityMap::FindEntityByObstacleKey(uint64_t obstacleKey) const {
    int slot = LookupKey(obstacleKey, HashInt64(obstacleKey));
    if (slot == -1)
        return nullptr;

    INavObstacleEntityProvider* provider = m_table.m_pMemory[slot].m_KV.m_Data->m_pProvider;
    if (!provider)
        return nullptr;

    CEntityIndex index(provider->GetEntityIndex().Get());
    CBaseEntity* entity = nullptr;
    if (index.Get() > 0)
        entity = EntityByIndex(&g_pWorldEntitySystem->m_EntityList, index);
    return entity;
}
