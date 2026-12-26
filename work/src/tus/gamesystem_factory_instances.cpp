// src: RTTI (all 52 shipped CGameSystemReallocatingFactory<T, TBase> CreateGameSystem/DestroyGameSystem
//            across client.dll [28] + server.dll [24]); disasm client.dll:0x2cf040 (76 B) / 0x2ceee0 (62 B).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include; read-only entity_common.h).

#include "source2/entity_common.h"

#define DECLARE_GAMESYSTEM_OVERRIDES     bool Init() override; void PostInit() override; void Shutdown() override;     void GameInit(const EventGameInit_t& msg) override; void GameShutdown(const EventGameShutdown_t& msg) override; void GamePostInit(const EventGamePostInit_t& msg) override;     void GamePreShutdown(const EventGamePreShutdown_t& msg) override; void BuildGameSessionManifest(const EventBuildGameSessionManifest_t& msg) override; void GameActivate(const EventGameActivate_t& msg) override;     void ClientFullySignedOn(const EventClientFullySignedOn_t& msg) override; void ClientDisconnect(const EventClientDisconnect_t& msg) override;     void GameDeactivate(const EventGameDeactivate_t& msg) override; void SpawnGroupPrecache(const EventSpawnGroupPrecache_t& msg) override; void SpawnGroupUncache(const EventSpawnGroupUncache_t& msg) override;     void PreSpawnGroupLoad(const EventPreSpawnGroupLoad_t& msg) override; void PostSpawnGroupLoad(const EventPostSpawnGroupLoad_t& msg) override; void PreSpawnGroupUnload(const EventPreSpawnGroupUnload_t& msg) override; void PostSpawnGroupUnload(const EventPostSpawnGroupUnload_t& msg) override;     void ActiveSpawnGroupChanged(const EventActiveSpawnGroupChanged_t& msg) override; void v19() override; void v20() override; void v21() override;     void v22() override; void v23() override; void v24() override; void v25() override;     void v26() override; void v27() override; void v28() override; void v29() override;     void v30() override; void v31() override; void v32() override; void v33() override;     const char* GetName() override; void v36() override; void v37() override;


class CDOTA_GlobalLight : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~CDOTA_GlobalLight() override; };
class CStepSimulationHook : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~CStepSimulationHook() override; };
class CSimThinkHook : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~CSimThinkHook() override; };
class GameToolEventToolEvent_SFMRecordingStateChanged_tHookupGameSystem : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~GameToolEventToolEvent_SFMRecordingStateChanged_tHookupGameSystem() override; };
class CVoxManager : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~CVoxManager() override; };
class C_CDACGameRulesHookupGameSystem : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~C_CDACGameRulesHookupGameSystem() override; };
class GameEvent_RegisterHookupGameSystem : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~GameEvent_RegisterHookupGameSystem() override; };
class CSource2EntitySystemDeallocator : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~CSource2EntitySystemDeallocator() override; };
class CSource2EntitySystem : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~CSource2EntitySystem() override; };
class GameToolEventToolTraceRayResult_tHookupGameSystem : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~GameToolEventToolTraceRayResult_tHookupGameSystem() override; };
class GameToolEventTraceRayServerToolEvent_tHookupGameSystem : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~GameToolEventTraceRayServerToolEvent_tHookupGameSystem() override; };
class GameToolEventDestroyAllEntitiesToolEvent_tHookupGameSystem : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~GameToolEventDestroyAllEntitiesToolEvent_tHookupGameSystem() override; };
class GameToolEventRestartMapToolEvent_tHookupGameSystem : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~GameToolEventRestartMapToolEvent_tHookupGameSystem() override; };
class GameToolEventDestroyEntityToolEvent_tHookupGameSystem : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~GameToolEventDestroyEntityToolEvent_tHookupGameSystem() override; };
class GameToolEventSpawnEntityToolEventResult_tHookupGameSystem : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~GameToolEventSpawnEntityToolEventResult_tHookupGameSystem() override; };
class GameToolEventSpawnEntityToolEvent_tHookupGameSystem : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~GameToolEventSpawnEntityToolEvent_tHookupGameSystem() override; };
class GameToolEventToolEvent_SFMToolActiveStateChanged_tHookupGameSystem : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~GameToolEventToolEvent_SFMToolActiveStateChanged_tHookupGameSystem() override; };
class GameToolEventToolEvent_FireEntityInput_tHookupGameSystem : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~GameToolEventToolEvent_FireEntityInput_tHookupGameSystem() override; };
class GameToolEventToolEvent_GetEntityInputsResult_tHookupGameSystem : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~GameToolEventToolEvent_GetEntityInputsResult_tHookupGameSystem() override; };
class GameToolEventToolEvent_GetEntityInputs_tHookupGameSystem : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~GameToolEventToolEvent_GetEntityInputs_tHookupGameSystem() override; };
class GameToolEventToolEvent_GetEntityInfoResult_tHookupGameSystem : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~GameToolEventToolEvent_GetEntityInfoResult_tHookupGameSystem() override; };
class GameToolEventToolEvent_GetEntityInfo_tHookupGameSystem : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~GameToolEventToolEvent_GetEntityInfo_tHookupGameSystem() override; };
class C_GameInstructorGameSystem : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~C_GameInstructorGameSystem() override; };
class CClientModeGameSystem : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~CClientModeGameSystem() override; };
class CGameRulesGameSystem : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~CGameRulesGameSystem() override; };
class CPrecacheRegister : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~CPrecacheRegister() override; };
class CPhysicsSystem : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~CPhysicsSystem() override; };
class CViewEffectsGameSystem : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~CViewEffectsGameSystem() override; };
class CNavGameSystem : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~CNavGameSystem() override; };
class CDACGameRulesHookupGameSystem : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~CDACGameRulesHookupGameSystem() override; };
class CClientPrecacheGameSystem : public CBaseGameSystem { public: DECLARE_GAMESYSTEM_OVERRIDES void SetGameSystemGlobal(IGameSystem* pSystem) override; ~CClientPrecacheGameSystem() override; };

template class CGameSystemReallocatingFactory<CDOTA_GlobalLight, CDOTA_GlobalLight>; // src: RTTI (client.dll:0x2ceee0)
template class CGameSystemReallocatingFactory<CStepSimulationHook, CStepSimulationHook>; // src: RTTI (client.dll:0x2cf040, server.dll:0x40fb90)
template class CGameSystemReallocatingFactory<CSimThinkHook, CSimThinkHook>; // src: RTTI (client.dll:0x2cf230, server.dll:0x40fd00)
template class CGameSystemReallocatingFactory<GameToolEventToolEvent_SFMRecordingStateChanged_tHookupGameSystem, GameToolEventToolEvent_SFMRecordingStateChanged_tHookupGameSystem>; // src: RTTI (client.dll:0x2cf280, server.dll:0x40fd50)
template class CGameSystemReallocatingFactory<CVoxManager, CVoxManager>; // src: RTTI (client.dll:0x65f870)
template class CGameSystemReallocatingFactory<C_CDACGameRulesHookupGameSystem, C_CDACGameRulesHookupGameSystem>; // src: RTTI (client.dll:0x6a8a30)
template class CGameSystemReallocatingFactory<GameEvent_RegisterHookupGameSystem, GameEvent_RegisterHookupGameSystem>; // src: RTTI (client.dll:0x71c420, server.dll:0x769bb0)
template class CGameSystemReallocatingFactory<CSource2EntitySystemDeallocator, CSource2EntitySystemDeallocator>; // src: RTTI (client.dll:0x71c680, server.dll:0x769eb0)
template class CGameSystemReallocatingFactory<CSource2EntitySystem, CSource2EntitySystem>; // src: RTTI (client.dll:0x71c6e0, server.dll:0x769f10)
template class CGameSystemReallocatingFactory<GameToolEventToolTraceRayResult_tHookupGameSystem, GameToolEventToolTraceRayResult_tHookupGameSystem>; // src: RTTI (client.dll:0x7781a0, server.dll:0x768110)
template class CGameSystemReallocatingFactory<GameToolEventTraceRayServerToolEvent_tHookupGameSystem, GameToolEventTraceRayServerToolEvent_tHookupGameSystem>; // src: RTTI (client.dll:0x778210, server.dll:0x768180)
template class CGameSystemReallocatingFactory<GameToolEventDestroyAllEntitiesToolEvent_tHookupGameSystem, GameToolEventDestroyAllEntitiesToolEvent_tHookupGameSystem>; // src: RTTI (client.dll:0x778280, server.dll:0x7681f0)
template class CGameSystemReallocatingFactory<GameToolEventRestartMapToolEvent_tHookupGameSystem, GameToolEventRestartMapToolEvent_tHookupGameSystem>; // src: RTTI (client.dll:0x7782f0, server.dll:0x768260)
template class CGameSystemReallocatingFactory<GameToolEventDestroyEntityToolEvent_tHookupGameSystem, GameToolEventDestroyEntityToolEvent_tHookupGameSystem>; // src: RTTI (client.dll:0x778360, server.dll:0x7682d0)
template class CGameSystemReallocatingFactory<GameToolEventSpawnEntityToolEventResult_tHookupGameSystem, GameToolEventSpawnEntityToolEventResult_tHookupGameSystem>; // src: RTTI (client.dll:0x7783d0, server.dll:0x768340)
template class CGameSystemReallocatingFactory<GameToolEventSpawnEntityToolEvent_tHookupGameSystem, GameToolEventSpawnEntityToolEvent_tHookupGameSystem>; // src: RTTI (client.dll:0x778440, server.dll:0x7683b0)
template class CGameSystemReallocatingFactory<GameToolEventToolEvent_SFMToolActiveStateChanged_tHookupGameSystem, GameToolEventToolEvent_SFMToolActiveStateChanged_tHookupGameSystem>; // src: RTTI (client.dll:0x7784b0, server.dll:0x768420)
template class CGameSystemReallocatingFactory<GameToolEventToolEvent_FireEntityInput_tHookupGameSystem, GameToolEventToolEvent_FireEntityInput_tHookupGameSystem>; // src: RTTI (client.dll:0x778520, server.dll:0x768490)
template class CGameSystemReallocatingFactory<GameToolEventToolEvent_GetEntityInputsResult_tHookupGameSystem, GameToolEventToolEvent_GetEntityInputsResult_tHookupGameSystem>; // src: RTTI (client.dll:0x778590, server.dll:0x768500)
template class CGameSystemReallocatingFactory<GameToolEventToolEvent_GetEntityInputs_tHookupGameSystem, GameToolEventToolEvent_GetEntityInputs_tHookupGameSystem>; // src: RTTI (client.dll:0x778600, server.dll:0x768570)
template class CGameSystemReallocatingFactory<GameToolEventToolEvent_GetEntityInfoResult_tHookupGameSystem, GameToolEventToolEvent_GetEntityInfoResult_tHookupGameSystem>; // src: RTTI (client.dll:0x778670, server.dll:0x7685e0)
template class CGameSystemReallocatingFactory<GameToolEventToolEvent_GetEntityInfo_tHookupGameSystem, GameToolEventToolEvent_GetEntityInfo_tHookupGameSystem>; // src: RTTI (client.dll:0x7786e0, server.dll:0x768650)
template class CGameSystemReallocatingFactory<C_GameInstructorGameSystem, C_GameInstructorGameSystem>; // src: RTTI (client.dll:0x7fb880)
template class CGameSystemReallocatingFactory<CClientModeGameSystem, CClientModeGameSystem>; // src: RTTI (client.dll:0x834f60)
template class CGameSystemReallocatingFactory<CGameRulesGameSystem, CGameRulesGameSystem>; // src: RTTI (client.dll:0x868e80, server.dll:0x867c10)
template class CGameSystemReallocatingFactory<CPrecacheRegister, CPrecacheRegister>; // src: RTTI (client.dll:0x8836c0, server.dll:0x933b20)
template class CGameSystemReallocatingFactory<CPhysicsSystem, CPhysicsSystem>; // src: RTTI (client.dll:0x8837a0)
template class CGameSystemReallocatingFactory<CViewEffectsGameSystem, CViewEffectsGameSystem>; // src: RTTI (client.dll:0x8abc90)
template class CGameSystemReallocatingFactory<CNavGameSystem, CNavGameSystem>; // src: RTTI (server.dll:0x09a080)
template class CGameSystemReallocatingFactory<CDACGameRulesHookupGameSystem, CDACGameRulesHookupGameSystem>; // src: RTTI (server.dll:0x1dd1e0)
template class CGameSystemReallocatingFactory<CClientPrecacheGameSystem, CClientPrecacheGameSystem>; // src: RTTI (server.dll:0x813730)
