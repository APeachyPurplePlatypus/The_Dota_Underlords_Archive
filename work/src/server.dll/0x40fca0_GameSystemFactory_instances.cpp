// src: RTTI CGameSystemReallocatingFactory<T, T> instances for the game systems whose constructors are out of line (server.dll).
// Canonical recipe: area=game (14.29.30037, --profile valve).

#include "../../include/source2/entity_common.h"

#define DECLARE_GAMESYSTEM_OVERRIDES     bool Init() override; void PostInit() override; void Shutdown() override;     void GameInit(const EventGameInit_t& msg) override; void GameShutdown(const EventGameShutdown_t& msg) override; void GamePostInit(const EventGamePostInit_t& msg) override;     void GamePreShutdown(const EventGamePreShutdown_t& msg) override; void BuildGameSessionManifest(const EventBuildGameSessionManifest_t& msg) override; void GameActivate(const EventGameActivate_t& msg) override;     void ClientFullySignedOn(const EventClientFullySignedOn_t& msg) override; void ClientDisconnect(const EventClientDisconnect_t& msg) override;     void GameDeactivate(const EventGameDeactivate_t& msg) override; void SpawnGroupPrecache(const EventSpawnGroupPrecache_t& msg) override; void SpawnGroupUncache(const EventSpawnGroupUncache_t& msg) override;     void PreSpawnGroupLoad(const EventPreSpawnGroupLoad_t& msg) override; void PostSpawnGroupLoad(const EventPostSpawnGroupLoad_t& msg) override; void PreSpawnGroupUnload(const EventPreSpawnGroupUnload_t& msg) override; void PostSpawnGroupUnload(const EventPostSpawnGroupUnload_t& msg) override;     void ActiveSpawnGroupChanged(const EventActiveSpawnGroupChanged_t& msg) override; void v19() override; void v20() override; void v21() override;     void v22() override; void v23() override; void v24() override; void v25() override;     void v26() override; void v27() override; void v28() override; void v29() override;     void v30() override; void v31() override; void v32() override; void v33() override;     const char* GetName() override; void v36() override; void v37() override;

class CSoundOpGameSystem : public CBaseGameSystem {
public:
    CSoundOpGameSystem();
    DECLARE_GAMESYSTEM_OVERRIDES
    void SetGameSystemGlobal(IGameSystem* pSystem) override;
    ~CSoundOpGameSystem() override;
    uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8; uint64_t unkd0; uint64_t unkd8; uint64_t unke0; uint64_t unke8; uint64_t unkf0; uint64_t unkf8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1a0; uint64_t unk1a8; uint64_t unk1b0; uint64_t unk1b8; uint64_t unk1c0; uint64_t unk1c8; uint64_t unk1d0; uint64_t unk1d8; uint64_t unk1e0; uint64_t unk1e8; uint64_t unk1f0; uint64_t unk1f8; uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298; uint64_t unk2a0; uint64_t unk2a8; uint64_t unk2b0; uint64_t unk2b8; uint64_t unk2c0; uint64_t unk2c8; uint64_t unk2d0; uint64_t unk2d8; uint64_t unk2e0; uint64_t unk2e8; uint64_t unk2f0; uint64_t unk2f8; uint64_t unk300; uint64_t unk308; uint64_t unk310; uint64_t unk318; uint64_t unk320; uint64_t unk328; uint64_t unk330; uint64_t unk338; uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358; uint64_t unk360; uint64_t unk368; uint64_t unk370; uint64_t unk378; uint64_t unk380; uint64_t unk388; uint64_t unk390;
};
static_assert(sizeof(CSoundOpGameSystem) == 0x398, "size");

class CPhysicsGameSystem : public CBaseGameSystem {
public:
    CPhysicsGameSystem();
    DECLARE_GAMESYSTEM_OVERRIDES
    void SetGameSystemGlobal(IGameSystem* pSystem) override;
    ~CPhysicsGameSystem() override;
    uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8; uint64_t unkd0; uint64_t unkd8; uint64_t unke0; uint64_t unke8; uint64_t unkf0; uint64_t unkf8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198;
};
static_assert(sizeof(CPhysicsGameSystem) == 0x1a0, "size");

template class CGameSystemReallocatingFactory<CSoundOpGameSystem, CSoundOpGameSystem>; // src: RTTI (server.dll:0x40fca0)
template class CGameSystemReallocatingFactory<CPhysicsGameSystem, CPhysicsGameSystem>; // src: RTTI (server.dll:0x40fe20)
