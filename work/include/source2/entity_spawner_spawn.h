#pragma once
// CEntitySpawner<T>::Spawn and the two virtual functions of its base. src: str "CEntitySpawner<class CBaseEntity>::Spawn" (__FUNCTION__ of the member template), "Server
//      Simulation" / "Client Simulation"; server.dll:0x1f7910 and its 39 instances.
// Included by the two sources that record the instances. Code that builds a spawner calls Spawn out of line and slot 0
// through the vtable (server.dll:0x85c680), so it sees the declarations only.

#include "source2/entity_spawner.h"
#include "source2/tier0/vprof.h"

#ifdef CLIENT_DLL
#define VPROF_BUDGETGROUP_SIMULATION "Client Simulation" // guess: macro name
#else
#define VPROF_BUDGETGROUP_SIMULATION "Server Simulation" // guess: macro name
#endif

template <typename T>
void CEntitySpawnerBase<T>::CreateKeyValues()
{
    m_pEntityKeyValues = new CEntityKeyValues;
    m_pEntityKeyValues->AddRef();
    m_ArenaScope.Set(m_pEntityKeyValues);
    for (EntitySpawnerKeyValuesNode_t* pNode = m_pKeyValuesNodes; pNode; pNode = pNode->m_pNext) {
        m_pEntityKeyValues->CopyFrom(&pNode->m_KeyValues, false);
    }
}

template <typename T>
void CEntitySpawnerBase<T>::OnEntitySpawned(CEntityInstance* pEntity)
{
}

template <typename T>
CHandle<T> CEntitySpawner<T>::Spawn() {
    const uint32_t nClassnameKey = 0xc61b1c62u; // string token of the class name key

    if (!this->m_pEntityKeyValues) {
        return CHandle<T>();
    }

    VPROF_BUDGET(__FUNCTION__, VPROF_BUDGETGROUP_SIMULATION);

    if (!this->m_pEntityKeyValues->HasKey(nClassnameKey)) {
        const char* pszClassName = this->m_pClassInfo->m_pDescriptor->m_pszName;
        if (pszClassName) {
            this->m_pEntityKeyValues->SetString(nClassnameKey, pszClassName);
        }
    }

    this->m_ArenaScope.Clear();

    CEntityInstance* pEntity = g_pEntitySystem->CreateEntityByName(
        this->m_hSpawnGroup,
        this->m_pClassInfo,
        this->m_sEntityName.Get(),
        this->m_nNetworkMode,
        this->m_nForcedEntityIndex,
        -1,
        nullptr,
        false);
    if (!pEntity) {
        return CHandle<T>();
    }

    CEntityHandle hEntity = GetEntityRefEHandle(pEntity);

    EntitySpawnInfo_t spawnInfo;
    spawnInfo.m_pEntity = pEntity->m_pEntity;
    spawnInfo.m_pKeyValues = this->m_pEntityKeyValues;
    g_pGameResourceService->PrecacheEntitiesAndConfirmResourcesAreLoaded(this->m_hSpawnGroup, 1, &spawnInfo, &this->m_mWorldOffset);

    g_pEntitySystem->AddEntityToSpawnQueue(pEntity, this->m_pEntityKeyValues);
    if (!this->m_pDeferredCreation) {
        g_pEntitySystem->ExecuteQueuedCreation();
    }

    CEntityKeyValues* pKeyValues = this->m_pEntityKeyValues;
    for (EntitySpawnerKeyValuesNode_t* pNode = this->m_pKeyValuesNodes; pNode != nullptr; pNode = pNode->m_pNext) {
        if (pNode->m_OnSpawned.IsBound()) {
            pNode->m_OnSpawned.m_pfnSpawned(pNode->m_OnSpawned.m_pObject, pEntity, pKeyValues);
        }
    }

    this->OnEntitySpawned(pEntity);
    return CHandle<T>(hEntity);
}
