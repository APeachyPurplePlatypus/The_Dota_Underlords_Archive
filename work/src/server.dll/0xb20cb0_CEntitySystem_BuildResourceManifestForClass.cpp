// src: guess - CEntitySystem::BuildResourceManifestForClass (server.dll:0xb20cb0 / client.dll:0xa4ed90, 513 B x 2 = 1,026 B, 1CH)
// Builds a resource manifest for a single entity classname by allocating temporary CEntityKeyValues,
// instantiating a precache entity, invoking Precache, and freeing the entity and key values.
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/entity_common.h"
#include "source2/entity_precache_context.h"
#include "source2/entity_spawner.h"
#include "source2/entity_spawner_key_values.h"
#include "source2/server_entities.h"

extern bool g_bPrecachingEntity; // src: server.dll:0x12537f3, client.dll:0x111b1e3 guess: name

void CEntitySystem::BuildResourceManifestForClass(
    const char* pszClassName,
    IEntityPrecacheConfiguration* pConfig,
    IEntityResourceManifest* pManifest) {
    CEntityKeyValues* pKV = new CEntityKeyValues();
    pKV->AddRef();

    CEntityKeyValuesArenaScope arenaScope(pKV);
    GetSpawnerKeyValues(pKV)->SetCStringValue(CUtlStringToken(0xc61b1c62u), pszClassName);
    arenaScope.Clear();

    IEntityResourceManifest* pOldManifest = m_pCurrentManifest;
    m_pCurrentManifest = pManifest;

    EntitySpawnInfo_t spawnInfo;
    spawnInfo.m_pEntity = nullptr;
    spawnInfo.m_pKeyValues = pKV;
    EntitySpawnInfo_t prevSpawnInfo = pManifest->SetCurrentSpawnInfo(spawnInfo);

    CEntityInstance* pEntity = CreateEntityForPrecache(pKV);
    if (pEntity) {
        pEntity->m_pEntity->m_nFlagsHigh = 0;
        CEntityPrecacheContext ctx;
        ctx.m_pKeyValues = pKV;
        ctx.m_pConfiguration = pConfig;
        ctx.m_pManifest = pManifest;

        bool bOldPrecache = g_bPrecachingEntity;
        g_bPrecachingEntity = false;
        static_cast<CBaseEntity*>(pEntity)->Precache(&ctx);
        FreeEntity(pEntity);
        g_bPrecachingEntity = bOldPrecache;
    }

    pManifest->SetCurrentSpawnInfo(prevSpawnInfo);
    m_pCurrentManifest = pOldManifest;
    pKV->Release();
}
