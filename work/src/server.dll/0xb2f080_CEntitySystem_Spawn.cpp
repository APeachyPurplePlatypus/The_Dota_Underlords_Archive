// src: RTTI CEntitySystem slot 17, server.dll:0xb2f080 / client.dll:0xa5c990 (838 B x2, 5 chunks);
//      mac552 "virtual void CGameEntitySystem::Spawn(int, const EntitySpawnInfo_t *)"
// Canonical recipe: tier1 --toolset 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_entities.h"
#include "source2/entity_spawner.h"
#include "source2/interfaces/iresourcesystem.h"

static inline const char* GetEntityIdentityName(const CEntityIdentity* pIdentity) {
    return pIdentity->m_name ? pIdentity->m_name : "";
}

extern bool g_bBaseSpawnCalled; // src: server.dll:0x12537f4 / client.dll:0x11258e4 (set by CEntityInstance::Spawn)
extern void CEntityClass_BindComponents(void* pEntityClass, CBaseEntity* pEntity); // src: guess - server.dll:0xb32c70 / client.dll:0xa5e8d0

void CEntitySystem::Spawn(int nCount, const EntitySpawnInfo_t* pInfo) {
    bool bTrackResources = g_pResourceSystem && g_pResourceSystem->GetResourceEventTracker()->IsTrackingEnabled();
    int32_t nPrevSpawnGroup = m_nEntityAllocCounter;

    for (int i = 0; i < nCount; ++i) {
        CEntityIdentity* pIdentity = pInfo[i].m_pEntity;
        const CEntityKeyValues* pKeyValues = pInfo[i].m_pKeyValues;
        CBaseEntity* pEntity = !pIdentity ? nullptr : pIdentity->m_pInstance;

        CEntityClass_BindComponents(pIdentity->m_pClass, pEntity);

        bool bPrevBaseSpawnCalled = g_bBaseSpawnCalled;
        g_bBaseSpawnCalled = false;

        m_nEntityAllocCounter = pIdentity->m_nFlagsHigh;

        if (bTrackResources) {
            IResourceEventTracker* pTracker = g_pResourceSystem->GetResourceEventTracker();
            pTracker->RegisterEntity(
                GetEntityRefEHandle(pEntity).m_Index,
                GetEntityIdentityName(pIdentity),
                pEntity->m_pEntity->GetClassname());
            g_pResourceSystem->GetResourceEventTracker()->RecordEntityEvent(
                GetEntityRefEHandle(pEntity).m_Index, 19, 1);
            pEntity->Spawn(pKeyValues);
            g_pResourceSystem->GetResourceEventTracker()->RecordEntityEvent(
                GetEntityRefEHandle(pEntity).m_Index, 19, 2);
        } else {
            pEntity->Spawn(pKeyValues);
        }

        g_bBaseSpawnCalled = bPrevBaseSpawnCalled;
    }

    m_nEntityAllocCounter = nPrevSpawnGroup;

    if (!m_OnPostSpawn.empty()) {
        m_OnPostSpawn(nCount, pInfo);
    }

    for (int64_t i = 0; i < nCount; ++i) {
        if (pInfo[i].m_pEntity->m_pInstance) {
            pInfo[i].m_pEntity->m_flags &= ~2u;
        }
        CEntityKeyValues* pKV = const_cast<CEntityKeyValues*>(pInfo[i].m_pKeyValues);
        if (pKV) {
            --pKV->m_nLockCount;
            pKV->Release();
        }
    }
}
