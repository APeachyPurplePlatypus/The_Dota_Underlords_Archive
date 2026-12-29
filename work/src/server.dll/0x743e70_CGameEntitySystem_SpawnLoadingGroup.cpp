// src: RTTI .?AVCLoadingEntityListener@@ (server.dll:0xef2ed0, client.dll:0xe513a8),
//      .?AVCGameEntitySystem@@, .?AVCLoadingSpawnGroup@@ (server.dll:0x743e70, client.dll:0x703060, 481 B)

#include "source2/gameentitysystem.h"
#include "source2/loading_spawn_group.h"

class CLoadingEntityListener : public IEntityListener {
public:
    explicit CLoadingEntityListener(CUtlVector<CEntityHandle>* pSpawnedEntities)
        : m_pSpawnedEntities(pSpawnedEntities) {}

    void OnEntityCreated(CEntityInstance* pEntity) override {}
    void OnEntitySpawned(CEntityInstance* pEntity) override; // src: server.dll:0x743d50, client.dll:0x702f40
    void OnEntityDeleted(CEntityInstance* pEntity) override {}
    void OnEntityParentChanged(CEntityInstance* pEntity, CEntityInstance* pNewParent) override {}

    CUtlVector<CEntityHandle>* m_pSpawnedEntities; // +0x08
};

// src: guess - registers CLoadingEntityListener around CLoadingSpawnGroup::SpawnEntities
void CGameEntitySystem::SpawnLoadingGroup(CLoadingSpawnGroup* pGroup, CUtlVector<CEntityHandle>* pSpawnedEntities) {
    CLoadingEntityListener listener(pSpawnedEntities);
    if (pSpawnedEntities) {
        AddListenerEntity(&listener);
    }
    if (pGroup) {
        pGroup->SpawnEntities();
    }
    if (pSpawnedEntities) {
        RemoveListenerEntity(&listener);
    }
}
