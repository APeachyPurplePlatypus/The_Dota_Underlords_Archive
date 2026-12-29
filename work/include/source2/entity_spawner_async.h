#pragma once
// src: RTTI .?AV?$CEntitySpawnerAsync@VCBaseEntity@@@@ (server.dll:0xe35050),
//      .?AV?$CEntitySpawnerAsync@VC_ParticleSystem@@@@ (client.dll);
//      disasm server.dll:0x418870 / client.dll:0x1b70a0 (482 B, 3 chunks).
// Sources of client.dll define CLIENT_DLL before including this header.

#include "source2/entity_spawner.h"
#include "source2/loading_spawn_group.h"
#include "source2/spawn_group_entity_filter.h"
#include "source2/spawngroup_callback_g11.h"
#ifdef CLIENT_DLL
#include "source2/interfaces/ivengineclient2.h"
#else
#include "source2/interfaces/ivengineserver2.h"
#endif

template <typename T>
uint32_t CEntitySpawnerAsync<T>::SpawnAsync(
    CEntityInstance* pOwner,
    const CUtlDelegate<void(CBaseEntity*, CEntityKeyValues*)>& callback) {
    (void)pOwner;
    const uint32_t nClassnameKey = 0xc61b1c62u; // string token of "classname"

    if (!this->m_pEntityKeyValues) {
        return static_cast<uint32_t>(-1);
    }

    if (!this->m_pClassInfo) {
        if (!this->m_pEntityKeyValues->HasKey(nClassnameKey)) {
            return static_cast<uint32_t>(-1);
        }
        return static_cast<uint32_t>(-1);
    }

    if (!this->m_pEntityKeyValues->HasKey(nClassnameKey)) {
        const char* pszClassName = this->m_pClassInfo->m_pDescriptor->m_pszName;
        if (pszClassName) {
            this->m_pEntityKeyValues->SetString(nClassnameKey, pszClassName);
        }
    }

#ifdef CLIENT_DLL
    g_pEngineClient->SetSpawnGroupDescription(this->m_hSpawnGroup, this->m_pClassInfo->m_pDescriptor->m_pszName);
#else
    engine->SetSpawnGroupDescription(this->m_hSpawnGroup, this->m_pClassInfo->m_pDescriptor->m_pszName);
#endif
    this->m_ArenaScope.Clear();

    CEntityKeyValues* pKeyValues = this->m_pEntityKeyValues;
    if (this->m_pEntityFilter) {
        pKeyValues = this->m_pEntityFilter->FilterSingleEntity(this->m_hSpawnGroup, this->m_nAsyncMode == 2, pKeyValues);
        if (!pKeyValues) {
            return static_cast<uint32_t>(-1);
        }
    }

    uint32_t nCallbackId = static_cast<uint32_t>(-1);
    matrix3x4_t matIdentity;
    SetIdentityMatrix(matIdentity);

    CBaseEntity* pEntity = this->m_pLoadingSpawnGroup->SpawnSingleEntity(
        this->m_nSpawnFlags, &matIdentity, 1, pKeyValues, -1);
    if (pEntity) {
        if (!callback.empty()) {
            CUtlDelegate<void(CBaseEntity*, CEntityKeyValues*)> cb(callback);
            nCallbackId = g_pSpawnGroupCompletionCallbackGameSystem->AddSpawnGroupEntityCallback(
                this->m_hSpawnGroup, pEntity, pKeyValues, nullptr, cb);
        }

        SpawnGroupHandle_t hSpawnGroup = this->m_hSpawnGroup;
        for (EntitySpawnerKeyValuesNode_t* pNode = this->m_pKeyValuesNodes; pNode != nullptr; pNode = pNode->m_pNext) {
            const CUtlDelegate<void(CBaseEntity*, CEntityKeyValues*)>& nodeDelegate =
                *reinterpret_cast<const CUtlDelegate<void(CBaseEntity*, CEntityKeyValues*)>*>(&pNode->m_OnSpawned);
            if (!nodeDelegate.empty()) {
                CUtlDelegate<void(CBaseEntity*, CEntityKeyValues*)> nodeCb(nodeDelegate);
                g_pSpawnGroupCompletionCallbackGameSystem->AddSpawnGroupEntityCallback(
                    hSpawnGroup, pEntity, pKeyValues, static_cast<CEntityInstance*>(pNode->m_pOwner), nodeCb);
            }
        }
    }

    return nCallbackId;
}
