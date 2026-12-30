#pragma once
#include "spawngroup_entry.h"
#include "tier1/utlmap.h"
#include "tier1/utlrbtree.h"

#include "client_fake_spawn_group.h"
#include "entity_common.h"
#include "world_group_id.h"

// src: RTTI - client.dll 0xd78cb0, 18 slots before the next COL.
class IGameSpawnGroupMgr {
public:
    virtual void AllocateSpawnGroup(SpawnGroupHandle_t hSpawnGroup, ISpawnGroup* pSpawnGroup); // name: str at client.dll:0xd7e220
    virtual void ReleaseSpawnGroup(SpawnGroupHandle_t hSpawnGroup);                            // name: str at client.dll:0xd7e280
    virtual void v02(); virtual void v03();
    virtual void v04();
    virtual void SpawnGroupSpawnEntities(SpawnGroupHandle_t hSpawnGroup); // slot 5 (+0x28): str "%s:  SpawnGroupSpawnEntities\n" (client.dll:0x2c8ab0)
    virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
};

// 0x2c7f80 and 0x2c81c0 lock the first 8 bytes as a CThreadFastMutex; the constructor clears them with one store. guess: names
struct SpawnGroupMgrLock_t {
    SpawnGroupMgrLock_t() : m_nMutex(0), m_unk8(0) {}
    uint64_t m_nMutex;
    uint64_t m_unk8;
};

// src: guess - client.dll 0x86d10 compares unsigned dword keys by reference.
extern bool SpawnGroupHandleLess(const uint32_t&, const uint32_t&);

// src: RTTI - complete client object. The older spawngroup_mgr.h uses
// offsets relative to the secondary CAutoGameSystem for GameShutdown.
class CSpawnGroupMgrGameSystem : public IGameSpawnGroupMgr, public CAutoGameSystem {
public:
    CSpawnGroupMgrGameSystem();
    void AllocateSpawnGroup(SpawnGroupHandle_t hSpawnGroup, ISpawnGroup* pSpawnGroup) override; // client.dll:0x2c7f80
    void ReleaseSpawnGroup(SpawnGroupHandle_t hSpawnGroup) override;                            // client.dll:0x2c81c0
    void SpawnGroupSpawnEntities(SpawnGroupHandle_t hSpawnGroup) override;                      // client.dll:0x2c8ab0
    void SpawnGroupSpawnEntitiesInternal(SpawnGroupHandle_t hSpawnGroup);                       // client.dll:0x2c8d20; guess: name
    void GameShutdown(const EventGameShutdown_t& msg) override;
    void v29() override;
    void SetGameSystemGlobal(IGameSystem*) override;
    void v37() override;
    ~CSpawnGroupMgrGameSystem() override;

    // Works on g_pSpawnGroupMgr and does not read `this` (as the server twin 0x40a760); its caller 0x70813f leaves the register unset.
    SpawnGroupHandle_t FindSpawnGroupHandleByName(const char* pszName); // client.dll:0x2cacf0; guess: name

    // Works on g_pSpawnGroupMgr and does not read `this`: 0 without a group, else +0x70 of its description.
    WorldGroupId_t GetWorldGroupId(SpawnGroupHandle_t hSpawnGroup); // client.dll:0x2caba0; guess: name

    // Works on g_pSpawnGroupMgr and does not read `this`: slot 8 of the group, 0 without a group.
    int GetSpawnGroupWorldType(SpawnGroupHandle_t hSpawnGroup); // client.dll:0x2cc2b0; guess: name

    ClientSpawnGroupEntry_t* FindSpawnGroup(SpawnGroupHandle_t hSpawnGroup) const { // expanded in client.dll:0x2cabb6, 0x2c8976, 0x2c8ab0; server twin 0x40a500
        int i = m_Groups.FindKey(hSpawnGroup);
        if (i == m_Groups.InvalidIndex())
            return nullptr;
        return m_Groups[i];
    }

    // src: guess - client.dll 0x2cf13e..0x2cf198, unsigned key comparator.
    uint64_t m_unk18;
    CUtlMap<SpawnGroupHandle_t, ClientSpawnGroupEntry_t*> m_Groups; // client.dll:0x2cacf0
    SpawnGroupMgrLock_t m_Lock; // +0x48
    CUtlVector<void*> m_vecPendingGroups;
    CUtlVector<SpawnGroupHandle_t> m_vecQueueA;
    CUtlVector<void*> m_vecQueueB;
};
static_assert(offsetof(CSpawnGroupMgrGameSystem, m_Groups) == 0x20, "group tree");
static_assert(offsetof(CSpawnGroupMgrGameSystem, m_vecQueueA) == 0x70, "first queue");
static_assert(sizeof(CSpawnGroupMgrGameSystem) == 0xa0, "client spawn group system");

extern CSpawnGroupMgrGameSystem* g_pSpawnGroupMgr; // src: client.dll:0x1184170 (the factory record 0x10abd28 holds its address)
