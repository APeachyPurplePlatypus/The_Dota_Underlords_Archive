// src: RTTI, two game systems of client.dll that own one vector
//   CUtilRemoveDeferralGameSystem : CAutoGameSystem   object 0x10b2f38   atexit destructor client.dll:0xc78b40 (137 B, .text$yd)
//   CColorCorrectionMgr : IGameSystem                 object 0x10bda90   client.dll:0xc7f350 (137 B)
// Each shipped object sits in its own source file; they are kept together here because only the destructors are rebuilt.

#include "../../include/source2/entity_common.h"

class CUtilRemoveDeferralGameSystem : public CAutoGameSystem {
private:
    void* m_pUnknown10;                                // +0x10 not recovered
    CUtlVector<CHandle<CBaseEntity> > m_DeferredRemoves; // +0x18 (work/src/client.dll/0x706160_CUtilRemoveDeferralGameSystem.cpp)
};

static CUtilRemoveDeferralGameSystem g_UtilRemoveDeferralGameSystem; // guess: name

// Derives from IGameSystem directly (RTTI), so it implements the whole interface itself; names and order are IGameSystem's.
class CColorCorrectionMgr : public IGameSystem {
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

private:
    uint64_t m_nUnknown10;                 // +0x10 not recovered
    uint64_t m_nUnknown18;                 // +0x18 not recovered
    CUtlVector<void*> m_vecCorrections;    // +0x20 guess: name and element type
};

static CColorCorrectionMgr s_ColorCorrectionMgr; // public SDK name
