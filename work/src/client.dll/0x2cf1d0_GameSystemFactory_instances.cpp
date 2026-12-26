// src: RTTI CGameSystemReallocatingFactory<T, T> instances for the game systems whose constructors are out of line (client.dll).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include).

#include "../../include/source2/entity_common.h"

#define DECLARE_GAMESYSTEM_OVERRIDES     bool Init() override; void PostInit() override; void Shutdown() override;     void GameInit(const EventGameInit_t& msg) override; void GameShutdown(const EventGameShutdown_t& msg) override; void GamePostInit(const EventGamePostInit_t& msg) override;     void GamePreShutdown(const EventGamePreShutdown_t& msg) override; void BuildGameSessionManifest(const EventBuildGameSessionManifest_t& msg) override; void GameActivate(const EventGameActivate_t& msg) override;     void ClientFullySignedOn(const EventClientFullySignedOn_t& msg) override; void ClientDisconnect(const EventClientDisconnect_t& msg) override;     void GameDeactivate(const EventGameDeactivate_t& msg) override; void SpawnGroupPrecache(const EventSpawnGroupPrecache_t& msg) override; void SpawnGroupUncache(const EventSpawnGroupUncache_t& msg) override;     void PreSpawnGroupLoad(const EventPreSpawnGroupLoad_t& msg) override; void PostSpawnGroupLoad(const EventPostSpawnGroupLoad_t& msg) override; void PreSpawnGroupUnload(const EventPreSpawnGroupUnload_t& msg) override; void PostSpawnGroupUnload(const EventPostSpawnGroupUnload_t& msg) override;     void ActiveSpawnGroupChanged(const EventActiveSpawnGroupChanged_t& msg) override; void v19() override; void v20() override; void v21() override;     void v22() override; void v23() override; void v24() override; void v25() override;     void v26() override; void v27() override; void v28() override; void v29() override;     void v30() override; void v31() override; void v32() override; void v33() override;     const char* GetName() override; void v36() override; void v37() override;

class CSoundOpGameSystem : public CBaseGameSystem {
public:
    CSoundOpGameSystem();
    DECLARE_GAMESYSTEM_OVERRIDES
    void SetGameSystemGlobal(IGameSystem* pSystem) override;
    ~CSoundOpGameSystem() override;
    uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8; uint64_t unkd0; uint64_t unkd8; uint64_t unke0; uint64_t unke8; uint64_t unkf0; uint64_t unkf8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1a0; uint64_t unk1a8; uint64_t unk1b0; uint64_t unk1b8; uint64_t unk1c0; uint64_t unk1c8; uint64_t unk1d0; uint64_t unk1d8; uint64_t unk1e0; uint64_t unk1e8; uint64_t unk1f0; uint64_t unk1f8; uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298; uint64_t unk2a0; uint64_t unk2a8; uint64_t unk2b0; uint64_t unk2b8; uint64_t unk2c0; uint64_t unk2c8;
};
static_assert(sizeof(CSoundOpGameSystem) == 0x2d0, "size");

class CPhysicsGameSystem : public CBaseGameSystem {
public:
    CPhysicsGameSystem();
    DECLARE_GAMESYSTEM_OVERRIDES
    void SetGameSystemGlobal(IGameSystem* pSystem) override;
    ~CPhysicsGameSystem() override;
    uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8; uint64_t unkd0; uint64_t unkd8; uint64_t unke0; uint64_t unke8; uint64_t unkf0; uint64_t unkf8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1a0; uint64_t unk1a8;
};
static_assert(sizeof(CPhysicsGameSystem) == 0x1b0, "size");

class CDecalGameSystem : public CBaseGameSystem {
public:
    CDecalGameSystem();
    DECLARE_GAMESYSTEM_OVERRIDES
    void SetGameSystemGlobal(IGameSystem* pSystem) override;
    ~CDecalGameSystem() override;
    uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8; uint64_t unkd0; uint64_t unkd8; uint64_t unke0; uint64_t unke8; uint64_t unkf0; uint64_t unkf8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1a0; uint64_t unk1a8; uint64_t unk1b0; uint64_t unk1b8; uint64_t unk1c0; uint64_t unk1c8; uint64_t unk1d0; uint64_t unk1d8; uint64_t unk1e0; uint64_t unk1e8; uint64_t unk1f0; uint64_t unk1f8; uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298; uint64_t unk2a0; uint64_t unk2a8; uint64_t unk2b0; uint64_t unk2b8; uint64_t unk2c0; uint64_t unk2c8; uint64_t unk2d0; uint64_t unk2d8; uint64_t unk2e0; uint64_t unk2e8; uint64_t unk2f0; uint64_t unk2f8; uint64_t unk300; uint64_t unk308; uint64_t unk310; uint64_t unk318; uint64_t unk320; uint64_t unk328; uint64_t unk330; uint64_t unk338; uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358; uint64_t unk360; uint64_t unk368; uint64_t unk370; uint64_t unk378; uint64_t unk380; uint64_t unk388; uint64_t unk390; uint64_t unk398; uint64_t unk3a0; uint64_t unk3a8; uint64_t unk3b0; uint64_t unk3b8; uint64_t unk3c0; uint64_t unk3c8; uint64_t unk3d0; uint64_t unk3d8; uint64_t unk3e0; uint64_t unk3e8; uint64_t unk3f0; uint64_t unk3f8; uint64_t unk400; uint64_t unk408; uint64_t unk410; uint64_t unk418; uint64_t unk420; uint64_t unk428; uint64_t unk430; uint64_t unk438; uint64_t unk440; uint64_t unk448; uint64_t unk450; uint64_t unk458; uint64_t unk460; uint64_t unk468; uint64_t unk470; uint64_t unk478; uint64_t unk480; uint64_t unk488; uint64_t unk490; uint64_t unk498; uint64_t unk4a0; uint64_t unk4a8; uint64_t unk4b0; uint64_t unk4b8; uint64_t unk4c0; uint64_t unk4c8; uint64_t unk4d0; uint64_t unk4d8; uint64_t unk4e0; uint64_t unk4e8; uint64_t unk4f0; uint64_t unk4f8; uint64_t unk500; uint64_t unk508; uint64_t unk510; uint64_t unk518; uint64_t unk520; uint64_t unk528; uint64_t unk530; uint64_t unk538; uint64_t unk540; uint64_t unk548; uint64_t unk550; uint64_t unk558; uint64_t unk560; uint64_t unk568; uint64_t unk570; uint64_t unk578; uint64_t unk580; uint64_t unk588; uint64_t unk590; uint64_t unk598; uint64_t unk5a0; uint64_t unk5a8; uint64_t unk5b0; uint64_t unk5b8; uint64_t unk5c0; uint64_t unk5c8; uint64_t unk5d0; uint64_t unk5d8; uint64_t unk5e0; uint64_t unk5e8; uint64_t unk5f0; uint64_t unk5f8; uint64_t unk600; uint64_t unk608; uint64_t unk610;
};
static_assert(sizeof(CDecalGameSystem) == 0x618, "size");

class CVoiceStatus : public CBaseGameSystem {
public:
    CVoiceStatus();
    DECLARE_GAMESYSTEM_OVERRIDES
    void SetGameSystemGlobal(IGameSystem* pSystem) override;
    ~CVoiceStatus() override;
    uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8; uint64_t unkd0; uint64_t unkd8;
};
static_assert(sizeof(CVoiceStatus) == 0xe0, "size");

template class CGameSystemReallocatingFactory<CSoundOpGameSystem, CSoundOpGameSystem>; // src: RTTI (client.dll:0x2cf1d0)
template class CGameSystemReallocatingFactory<CPhysicsGameSystem, CPhysicsGameSystem>; // src: RTTI (client.dll:0x2cf350)
template class CGameSystemReallocatingFactory<CDecalGameSystem, CDecalGameSystem>; // src: RTTI (client.dll:0x8513b0)
template class CGameSystemReallocatingFactory<CVoiceStatus, CVoiceStatus>; // src: RTTI (client.dll:0x8b03b0)
