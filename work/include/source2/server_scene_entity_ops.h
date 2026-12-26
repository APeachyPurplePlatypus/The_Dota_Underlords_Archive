#pragma once
// CSceneEntity methods that server_entities.h does not declare, and the scene manager they report to.
// src: public Source SDK game/server/sceneentity.cpp.
#include "server_entities.h"

class CSceneManager;

class CSceneEntityOps : public CSceneEntity {
public:
    void Activate(int nActivateType);                                             // server.dll:0x93ba20 (186 B, slot 9 of .?AVCSceneEntity@@)
    CChoreoScene* GenerateSceneForSound(CBaseEntity* pActor, const char* pszSound); // src: server.dll:0x93b730
};
static_assert(sizeof(CSceneEntityOps) == sizeof(CSceneEntity), "CSceneEntityOps adds no fields");

class CSceneManager {
public:
    void AddSceneEntity(CSceneEntity* pScene); // src: server.dll:0x945fb0
};
extern CSceneManager* g_pSceneManager; // src: server.dll:0x12bb080
inline CSceneManager* GetSceneManager() { return g_pSceneManager; }
