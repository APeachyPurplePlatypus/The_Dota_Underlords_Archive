// src: RTTI (??_7CEntity2SaveRestore@@6B@) slot 25 (+0xc8); str "kv 0x%p AddRef refcount == %d\n"
//      server.dll:0x7309a0 (321 B), client.dll:0x6f3320 (321 B, with /DCLIENT_DLL)
#include "source2/entity2saverestore.h"
#include "source2/entity_spawner.h"

// src: guess - RAII guard swapping g_pCurrentSpawnScope to the save-restore scratch memory pool
struct CScopedSaveSpawnArena {
    explicit CScopedSaveSpawnArena(CEntitySpawnScope* pScope) {
        m_pPrevious = SetCurrentSpawnScope(pScope);
    }
    ~CScopedSaveSpawnArena() {
        SetCurrentSpawnScope(m_pPrevious);
    }
    CEntitySpawnScope* m_pPrevious;
};

// src: guess - clones spawn CEntityKeyValues onto each spawned entity inside the save-restore scratch arena
void CEntity2SaveRestore::SaveEntitySpawnKeyValues(int nCount, const EntitySpawnInfo_t* pEntities) {
    if (nCount <= 0) {
        return;
    }
    CScopedSaveSpawnArena scope(reinterpret_cast<CEntitySpawnScope*>(&m_ScratchBuffer));
    for (int64_t i = 0; i < nCount; ++i) {
        CEntityInstance* pEntity = nullptr;
        if (pEntities[i].m_pEntity) {
            pEntity = reinterpret_cast<CEntityInstance*>(pEntities[i].m_pEntity->m_pInstance);
        }
        CEntityKeyValues* pKeyValues = new CEntityKeyValues();
        pEntity->m_pWorldGroup = pKeyValues;
        pKeyValues->AddRef();
        CEntityKeyValuesArenaScope arenaScope(static_cast<CEntityKeyValues*>(pEntity->m_pWorldGroup));
        static_cast<CEntityKeyValues*>(pEntity->m_pWorldGroup)->CopyFrom(pEntities[i].m_pKeyValues, true);
    }
}
