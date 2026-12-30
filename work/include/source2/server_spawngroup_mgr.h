#pragma once

#include "entity_common.h"
#include "gameeventmanager.h" // CThreadFastMutex
#include "concommand_member_accessor.h"
#include "spawngroup_entry.h"
#include "tier1/convar.h"
#include "tier1/utlmap.h"
#include "tier1/utlvector.h"

struct SaveRestoreDataHandle_t;
struct SaveGameParams_t;

// src: RTTI - server.dll 0xe35a10, 18 slots before the next COL.
class IGameSpawnGroupMgr {
public:
    virtual void AllocateSpawnGroup(SpawnGroupHandle_t hSpawnGroup, IGameSpawnGroup* pSpawnGroup); // name: str at server.dll:0xe324b0
    virtual void v01();
    virtual void SpawnGroupInit(SpawnGroupHandle_t hSpawnGroup, IEntityResourceManifest* pManifest, void* pPrerequisites, void* pConfig); // slot 2 (+0x10): str "%s:  SpawnGroupInit\n" (server.dll:0x408470)
    virtual void v03();
    virtual void v04();
    virtual void SpawnGroupSpawnEntities(SpawnGroupHandle_t hSpawnGroup); // slot 5 (+0x28): str "%s:  SpawnGroupSpawnEntities\n" (server.dll:0x408ba0)
    virtual void v06(); 
    virtual void ActivateSpawnGroup(SpawnGroupHandle_t hSpawnGroup); // slot 7 (+0x38); guess: name, from "spawn_group_activate" (server.dll:0x40c400)
    virtual void UnloadSpawnGroup(SpawnGroupHandle_t hSpawnGroup); // slot 8 (+0x40): str "CSpawnGroupMgrGameSystem::UnloadSpawnGroup" (server.dll:0x40b870)
    // guess: both names, from the caller server.dll:0x741db0; bodies 0x40cf50 and 0x40cf80 ask the spawn group
    virtual SpawnGroupHandle_t GetParentSpawnGroup(SpawnGroupHandle_t hSpawnGroup); // slot 9 (+0x48), 0 at the root
    virtual int GetChildSpawnGroupCount(SpawnGroupHandle_t hSpawnGroup);            // slot 10 (+0x50)
    virtual SaveRestoreDataHandle_t* SaveGame_Start(const SaveGameParams_t& params); // slot 11 (+0x58): str "ET:  SaveGame_Start" (server.dll:0x40a930)
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
};

// src: RTTI - server.dll 0xe35a10 and 0xe35aa8, CAutoGameSystem at +8.
class CSpawnGroupMgrGameSystem : public IGameSpawnGroupMgr, public CAutoGameSystem {
public:
    CSpawnGroupMgrGameSystem(); // 0x407990
    void AllocateSpawnGroup(SpawnGroupHandle_t hSpawnGroup, IGameSpawnGroup* pSpawnGroup) override; // server.dll:0x407f50
    void SpawnGroupInit(SpawnGroupHandle_t hSpawnGroup, IEntityResourceManifest* pManifest, void* pPrerequisites, void* pConfig) override; // server.dll:0x408470
    void SpawnGroupSpawnEntities(SpawnGroupHandle_t hSpawnGroup) override; // server.dll:0x408ba0
    void UnloadSpawnGroup(SpawnGroupHandle_t hSpawnGroup) override; // server.dll:0x40b870
    SaveRestoreDataHandle_t* SaveGame_Start(const SaveGameParams_t& params) override; // server.dll:0x40a930
    void GameInit(const EventGameInit_t& msg) override;
    void GameShutdown(const EventGameShutdown_t& msg) override;
    void PreSpawnGroupLoad(const EventPreSpawnGroupLoad_t& msg) override;
    void v29() override;
    void SetGameSystemGlobal(IGameSystem*) override;
    void v37() override;
    // The destructor (server.dll:0x407ca0) is the implicit one: it stores no vtable of this class.

    // The console commands and their completions, bound by the constructor. guess: names, from the command names
    void OnActivateCommand(const CCommandContext& context, const CCommand& args); // server.dll:0x40c400
    void OnLoadCommand(const CCommandContext& context, const CCommand& args);     // server.dll:0x40ca30
    void OnUnloadCommand(const CCommandContext& context, const CCommand& args);   // server.dll:0x40cd70
    void OnListCommand(const CCommandContext& context, const CCommand& args);     // server.dll:0x40bd30
    int CompleteActivate(const char* pszPartial, CUtlVector<CUtlString>& commands); // server.dll:0x40c050
    int CompleteLoad(const char* pszPartial, CUtlVector<CUtlString>& commands);     // server.dll:0x40c490
    int CompleteUnload(const char* pszPartial, CUtlVector<CUtlString>& commands);   // server.dll:0x40c710

    // guess: names
    SpawnGroupEntry_t* FindSpawnGroup(SpawnGroupHandle_t hSpawnGroup); // server.dll:0x40a500
    void SpawnGroupSpawnEntitiesInternal(SpawnGroupHandle_t hSpawnGroup); // server.dll:0x408dc0
    const char* GetSpawnGroupName(SpawnGroupHandle_t hSpawnGroup) {
        SpawnGroupEntry_t* pEntry = FindSpawnGroup(hSpawnGroup);
        return pEntry ? pEntry->m_pSpawnGroup->GetName() : "";
    }
    SpawnGroupHandle_t FindSpawnGroupHandleByName(const char* pszName); // server.dll:0x40a760
    // These three work on g_pSpawnGroupMgr and do not read `this`; their callers leave the register unset.
    SpawnGroupEntry_t* FindSpawnGroupByName(const char* pszName);       // server.dll:0x40a5d0
    void ForwardToSlot10(SpawnGroupHandle_t hSpawnGroup, void* pArgument); // server.dll:0x408ab0
    void ForwardToSlot23(SpawnGroupHandle_t hSpawnGroup, int nArgument);   // server.dll:0x40ce60

    uint64_t m_unk18;
    // src: str - 0x407990 constructs four spawn_group_* commands.
    CConCommandMemberAccessor<CSpawnGroupMgrGameSystem> m_Activate;
    CConCommandMemberAccessor<CSpawnGroupMgrGameSystem> m_Load;
    CConCommandMemberAccessor<CSpawnGroupMgrGameSystem> m_Unload;
    CConCommandMemberAccessor<CSpawnGroupMgrGameSystem> m_List;

    CUtlVector<SpawnGroupHandle_t> m_vecGroups; // +0x280 guess: name; deferred spawn group handles (server.dll:0x408bc7)
    bool m_bDeferSpawnEntities; // +0x298 read at server.dll:0x408bba; guess: name
    CUtlMap<SpawnGroupHandle_t, SpawnGroupEntry_t*> m_mapGroups; // src: server.dll:0x40a500, searched by handle
    CThreadFastMutex m_Mutex; // +0x2c8 locked by AllocateSpawnGroup; guess: name
    CUtlVector<SpawnGroupHandle_t> m_vecPendingGroups; // +0x2d8 guess: name; entries compared with a handle at server.dll:0x40b8a0
};
static_assert(offsetof(CSpawnGroupMgrGameSystem, m_Activate) == 0x20, "command offset");
static_assert(offsetof(CSpawnGroupMgrGameSystem, m_mapGroups) == 0x2a0, "group tree");
static_assert(sizeof(CSpawnGroupMgrGameSystem) == 0x2f0, "server spawn group system");

// src: RTTI - server.dll 0xe356a0. Both template arguments are the concrete
// type, but slot 3 returns the secondary IGameSystem interface.
template <typename TBase>
class CGameSystemReallocatingFactory<CSpawnGroupMgrGameSystem, TBase> {
public:
    virtual bool Init();
    virtual void PostInit();
    virtual void Shutdown();
    virtual IGameSystem* CreateGameSystem();
    virtual void DestroyGameSystem(IGameSystem*);
};

extern CSpawnGroupMgrGameSystem* g_pSpawnGroupMgr; // src: server.dll:0x12a9778
