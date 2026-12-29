#pragma once
// src: RTTI .?AVCSceneListManager@@; schema (work/schemas/server.dll.json: CSceneListManager 0x518 [3 fields], base
//      CLogicalEntity 0x440); SDK sceneentity.cpp CSceneListManager; schema class ops server.dll:0x947ad0.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

#define SCENE_LIST_MANAGER_MAX_SCENES 16 // src: SDK sceneentity.cpp; 128 B of symbols / 64 B of handles in the schema

extern int LOG_CHOREO; // src: server.dll:0x1286438 (choreo logging channel)
const char* EntityIdentityGetDebugName(CEntityIdentity* pIdentity); // src: server.dll:0xb155d0; guess: name
void SceneEntity_AddListManager(CSceneEntity* pScene, class CSceneListManager* pManager); // src: server.dll:0x9433e0; public Source SDK sceneentity.cpp CSceneEntity::AddListManager

class CSceneListManager : public CLogicalEntity {
public:
    CSceneListManager(); // server.dll:0x947c20 (schema class ops 0x947ad0)
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    void Activate(int nActivateType) override;       // slot 9 (+0x48): server.dll:0x946b70 (795 B); public Source SDK sceneentity.cpp
    void AddListManager(CSceneListManager* pManager); // server.dll:0x947080; public Source SDK sceneentity.cpp
    void SceneStarted(CBaseEntity* pSceneOrManager); // server.dll:0x946e90; public Source SDK sceneentity.cpp
    void ShutdownList();                             // server.dll:0x9472a0; public Source SDK sceneentity.cpp
    void RemoveScene(int iIndex);                    // inlined into SceneStarted; public Source SDK sceneentity.cpp
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // guess: name (inlined into op 0 of the class ops)

    CUtlVector<CHandle<CSceneListManager> > m_hListManagers;          // +0x440
    CUtlSymbolLarge m_iszScenes[SCENE_LIST_MANAGER_MAX_SCENES];       // +0x458
    CHandle<CBaseEntity> m_hScenes[SCENE_LIST_MANAGER_MAX_SCENES];    // +0x4d8
};
static_assert(offsetof(CSceneListManager, m_iszScenes) == 0x458, "CSceneListManager::m_iszScenes");
static_assert(offsetof(CSceneListManager, m_hScenes) == 0x4d8, "CSceneListManager::m_hScenes");
static_assert(sizeof(CSceneListManager) == 0x518, "CSceneListManager size");
