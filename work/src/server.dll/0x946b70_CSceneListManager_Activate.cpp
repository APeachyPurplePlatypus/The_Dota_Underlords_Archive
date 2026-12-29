// src: RTTI (.?AVCSceneListManager@@ vtable 0xf80ef8 slot 9 +0x48 -> server.dll:0x946b70, 795 B chained);
//      schema (work/schemas/server.dll.json via work/include/source2/server_scene_list_manager.h);
//      str ("%s(%s) found an entity that wasn't a logic_choreographed_scene or logic_scene_list_manager in slot %d, named %s\n",
//           "%s(%s) could not find scene %d, named %s\n");
//      imp (tier0.dll!LoggingSystem_IsChannelEnabled, tier0.dll!LoggingSystem_Log);
//      public Source SDK game/server/sceneentity.cpp CSceneListManager::Activate.

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_scene_list_manager.h"
#include "source2/server_entity_name_search.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/entity_handle_set.h"

// src: public Source 2 SDK CConcreteEntityList::LookupEntity (ternary chunk guard matches server.dll:0x946c7f..0x946cc6)
static inline CEntityIdentity* SceneList_LookupIdentity(const CConcreteEntityListView* pList, const CBaseHandle& hEntity) {
    if (hEntity.m_Index > 0xFFFFFFFDu) {
        return nullptr;
    }
    int nEntry = HandleEntryIndex(hEntity);
    CEntityIdentity* pChunk = pList->m_pChunks[nEntry / 512];
    CEntityIdentity* pIdentity = pChunk ? &pChunk[nEntry % 512] : nullptr;
    if (!pIdentity || pIdentity->m_EHandle != hEntity.m_Index) {
        return nullptr;
    }
    return pIdentity;
}

static inline CBaseEntity* SceneList_LookupEntity(const CConcreteEntityListView* pList, const CBaseHandle& hEntity) {
    CEntityIdentity* pIdentity = SceneList_LookupIdentity(pList, hEntity);
    return pIdentity ? pIdentity->m_pInstance : nullptr;
}

// server.dll:0x946b70 (795 B = 34 B head + 752 B body + 9 B epilog)
void CSceneListManager::Activate(int nActivateType) {
    CBaseEntity::Activate(nActivateType);

    if (gpGlobals->m_eLoadType == MapLoad_LoadGame) {
        return;
    }

    for (int i = 0; i < SCENE_LIST_MANAGER_MAX_SCENES; i++) {
        if (m_iszScenes[i].m_pString != nullptr) {
            SetHandleFromEntity(m_hScenes[i], FindEntityByName(nullptr, m_iszScenes[i].m_pString, this));
            if (SceneList_LookupIdentity(g_pEntityList, m_hScenes[i]) != nullptr) {
                CSceneEntity* pScene = dynamic_cast<CSceneEntity*>(SceneList_LookupEntity(g_pEntityList, m_hScenes[i]));
                if (pScene) {
                    SceneEntity_AddListManager(pScene, this);
                } else {
                    CSceneListManager* pManager = dynamic_cast<CSceneListManager*>(SceneList_LookupEntity(g_pEntityList, m_hScenes[i]));
                    if (pManager) {
                        pManager->AddListManager(this);
                    } else {
                        if (LoggingSystem_IsChannelEnabled(LOG_CHOREO, LS_ASSERT)) {
                            const char* pszSceneName = m_iszScenes[i].m_pString ? m_iszScenes[i].m_pString : "";
                            const char* pszClassname = m_pEntity->m_designerName ? m_pEntity->m_designerName : "";
                            LoggingSystem_Log(LOG_CHOREO, LS_ASSERT,
                                "%s(%s) found an entity that wasn't a logic_choreographed_scene or logic_scene_list_manager in slot %d, named %s\n",
                                EntityIdentityGetDebugName(m_pEntity), pszClassname, i, pszSceneName);
                        }
                        m_hScenes[i].m_Index = CBaseHandle::INVALID_EHANDLE_INDEX;
                    }
                }
            } else {
                if (LoggingSystem_IsChannelEnabled(LOG_CHOREO, LS_ASSERT)) {
                    const char* pszSceneName = m_iszScenes[i].m_pString ? m_iszScenes[i].m_pString : "";
                    const char* pszClassname = m_pEntity->m_designerName ? m_pEntity->m_designerName : "";
                    LoggingSystem_Log(LOG_CHOREO, LS_ASSERT,
                        "%s(%s) could not find scene %d, named %s\n",
                        EntityIdentityGetDebugName(m_pEntity), pszClassname, i, pszSceneName);
                }
            }
        }
    }
}
