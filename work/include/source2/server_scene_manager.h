#pragma once
// src: RTTI (.?AV?$CGameSystemReallocatingFactory@VCSceneManager@@V1@@@ in server.dll);
//      reads entity_common.h read-only (CBaseGameSystem & CGameSystemReallocatingFactory).
// Standalone Source 2 server CSceneManager header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

// ---- CSceneManager (sizeof 0x48, inherits frozen CBaseGameSystem 0x18) ----
class CSceneManager : public CBaseGameSystem {
public:
    bool Init() override;
    void PostInit() override;
    void Shutdown() override;
    void GameInit(const EventGameInit_t& msg) override;
    void GameShutdown(const EventGameShutdown_t& msg) override;
    void GamePostInit(const EventGamePostInit_t& msg) override;
    void GamePreShutdown(const EventGamePreShutdown_t& msg) override;
    void BuildGameSessionManifest(const EventBuildGameSessionManifest_t& msg) override;
    void GameActivate(const EventGameActivate_t& msg) override;
    void ClientFullySignedOn(const EventClientFullySignedOn_t& msg) override;
    void ClientDisconnect(const EventClientDisconnect_t& msg) override;
    void GameDeactivate(const EventGameDeactivate_t& msg) override;
    void SpawnGroupPrecache(const EventSpawnGroupPrecache_t& msg) override;
    void SpawnGroupUncache(const EventSpawnGroupUncache_t& msg) override;
    void PreSpawnGroupLoad(const EventPreSpawnGroupLoad_t& msg) override;
    void PostSpawnGroupLoad(const EventPostSpawnGroupLoad_t& msg) override;
    void PreSpawnGroupUnload(const EventPreSpawnGroupUnload_t& msg) override;
    void PostSpawnGroupUnload(const EventPostSpawnGroupUnload_t& msg) override;
    void ActiveSpawnGroupChanged(const EventActiveSpawnGroupChanged_t& msg) override; void v19() override; void v20() override; void v21() override;
    void v22() override; void v23() override; void v24() override; void v25() override;
    void v26() override; void v27() override; void v28() override; void v29() override;
    void v30() override; void v31() override; void v32() override; void v33() override;
    const char* GetName() override;
    void SetGameSystemGlobal(IGameSystem* pSystem) override;
    void v36() override; void v37() override;

    void QueueActorsScenesToResume(CBaseFlex* pActor, bool bInstancedOnly); // inlined at server.dll:0x943ee5 (public Source SDK name)
    void RemoveSceneEntity(CSceneEntity* pScene); // server.dll:0x946180 (public Source SDK name)

private:
    CUtlVector<CHandle<CSceneEntity>> m_ActiveScenes; // +0x18 (public Source SDK name)
    CUtlVector<void*> m_QueuedSceneSounds;            // +0x30 guess: SDK name; element type not evidenced
};
static_assert(sizeof(CSceneManager) == 0x48, "CSceneManager size");

extern CSceneManager* g_pSceneManager; // src: server.dll:0x12bb080
inline CSceneManager* GetSceneManager() { return g_pSceneManager; }
