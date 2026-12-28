#pragma once
// src: RTTI (.?AVCSpawnGroupCompletionCallbackGameSystem@@, .?AVIGameSystem@@ in server.dll & client.dll);
//      disasm server.dll:0x7426a0 / client.dll:0x701870 (211 B / 5ch x 2 = 10 open rows, exact-refs).
// Standalone Source 2 CSpawnGroupCompletionCallbackGameSystem header (reads frozen entity_common.h & tier1/utlvector.h read-only).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "source2/entity_common.h"
#include "source2/tier1/utldelegate.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

template <typename T>
struct CSpawnGroupUtlMemory {
    enum {
        EXTERNAL_FLAGS = 0xC0000000u
    };

    T* m_pMemory;
    int m_nAllocationCount;
    uint32_t m_nGrowSize;

    // forceinline: CUtlMemory::~CUtlMemory expanded inline inside CSpawnGroupCompletionCallbackGameSystem::??_G (server.dll:0x7426a0, client.dll:0x701870)
    __forceinline ~CSpawnGroupUtlMemory() { Purge(); }

    // forceinline: CUtlMemory::Purge expanded inline inside CSpawnGroupCompletionCallbackGameSystem::??_G
    __forceinline void Purge() {
        if ((m_nGrowSize & EXTERNAL_FLAGS) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

template <typename T>
struct CSpawnGroupUtlVector {
    int m_Size;
    CSpawnGroupUtlMemory<T> m_Memory;

    // forceinline: CUtlVector::~CUtlVector expanded inline inside CSpawnGroupCompletionCallbackGameSystem::??_G
    __forceinline ~CSpawnGroupUtlVector() {
        for (int i = m_Size; --i >= 0;) {
            m_Memory.m_pMemory[i].~T();
        }
        m_Size = 0;
        m_Memory.Purge();
    }

    T& operator[](int i) { return m_Memory.m_pMemory[i]; }
    int Count() const { return m_Size; }

    // src: public SDK tier1/utlvector.h CUtlVector::FastRemove
    void FastRemove(int elem) {
        m_Memory.m_pMemory[elem].~T();
        if (m_Size > 0) {
            if (elem != m_Size - 1)
                memcpy(&m_Memory.m_pMemory[elem], &m_Memory.m_pMemory[m_Size - 1], sizeof(T));
            --m_Size;
        }
    }
};

typedef uint32_t SpawnGroupHandle_t; // src: public Source 2 name
class CEntityKeyValues;

// "PostSpawnGroupLoad" of the game systems (slot 15). guess: struct and member names, as EventPostSpawnGroupUnload_t of physics_game_system.h
struct EventPostSpawnGroupLoad_t {
    CUtlString m_sSpawnGroupName;             // +0x00
    CUtlString m_sLandmarkName;               // +0x08
    SpawnGroupHandle_t m_hSpawnGroup;         // +0x10
    CUtlVector<CEntityHandle> m_vecEntities;  // +0x18 the entities that the group has spawned
};
static_assert(offsetof(EventPostSpawnGroupLoad_t, m_vecEntities) == 0x18, "EventPostSpawnGroupLoad_t::m_vecEntities offset");

// Called once a spawn group and its children are loaded. An owner handle that was never set means that there is no owner to check.
struct CSpawnGroupCompletionCallback {
    CEntityHandle m_hOwner; // +0x00
    CUtlDelegate<void(SpawnGroupHandle_t, const CUtlVector<CEntityHandle>&)> m_Callback; // +0x08
    uint32_t m_nCallbackId; // +0x18 guess: name (assigned from m_nNextCallbackId++ in server.dll:0x742190)
};
static_assert(sizeof(CSpawnGroupCompletionCallback) == 0x20, "CSpawnGroupCompletionCallback size");

// Called for one entity of the group, if it is among the spawned ones.
struct CSpawnGroupEntityCallback {
    CEntityHandle m_hOwner;         // +0x00
    CBaseEntity* m_pEntity;         // +0x08
    CEntityKeyValues* m_pKeyValues; // +0x10 one reference is held
    CUtlDelegate<void(CBaseEntity*, CEntityKeyValues*)> m_Callback; // +0x18
    uint32_t m_nCallbackId;         // +0x28 guess: name (assigned from m_nNextCallbackId++ in server.dll:0x742330)
};
static_assert(sizeof(CSpawnGroupEntityCallback) == 0x30, "CSpawnGroupEntityCallback size");

// guess: all member names; src: server.dll:0x741db0
struct CSpawnGroupCallbackEntry {
    SpawnGroupHandle_t m_hSpawnGroup;                               // +0x00
    CUtlVector<CSpawnGroupCompletionCallback> m_vecGroupCallbacks;  // +0x08
    CUtlVector<CSpawnGroupEntityCallback> m_vecEntityCallbacks;     // +0x20
    CUtlVector<CEntityHandle> m_vecEntities;                        // +0x38 collected from the children
    int m_nPendingChildren;                                         // +0x50
    ~CSpawnGroupCallbackEntry(); // server:0x771a10 / client:0x72a610
};
static_assert(sizeof(CSpawnGroupCallbackEntry) == 0x58, "CSpawnGroupCallbackEntry size");

class CSpawnGroupCompletionCallbackGameSystem : public CBaseGameSystem {
public:
    CSpawnGroupCompletionCallbackGameSystem() {}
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
    void PostSpawnGroupLoad(const EventPostSpawnGroupLoad_t& event) override; // slot 15, server.dll:0x741db0 void PreSpawnGroupUnload(const EventPreSpawnGroupUnload_t& msg) override; void PostSpawnGroupUnload(const EventPostSpawnGroupUnload_t& msg) override;
    void ActiveSpawnGroupChanged(const EventActiveSpawnGroupChanged_t& msg) override; void v19() override; void v20() override; void v21() override;
    void v22() override; void v23() override; void v24() override; void v25() override;
    void v26() override; void v27() override; void v28() override; void v29() override;
    void v30() override; void v31() override; void v32() override; void v33() override;
    const char* GetName() override;
    void SetGameSystemGlobal(IGameSystem* pSystem) override;
    void v36() override; void v37() override;

    int FindOrAddGroup(SpawnGroupHandle_t hSpawnGroup); // server.dll:0x742540, client.dll:0x701710; guess: name

    // These two work on g_pSpawnGroupCompletionCallbackGameSystem and do not read `this`; their callers leave rcx unset.
    // guess: names
    uint32_t AddSpawnGroupCompletionCallback(
        SpawnGroupHandle_t hSpawnGroup,
        CEntityInstance* pOwner,
        const CUtlDelegate<void(SpawnGroupHandle_t, const CUtlVector<CEntityHandle>&)>& callback); // server.dll:0x742190, client.dll:0x701360
    uint32_t AddSpawnGroupEntityCallback(
        SpawnGroupHandle_t hSpawnGroup,
        CBaseEntity* pEntity,
        CEntityKeyValues* pKeyValues,
        CEntityInstance* pOwner,
        const CUtlDelegate<void(CBaseEntity*, CEntityKeyValues*)>& callback); // server.dll:0x742330, client.dll:0x701500

    CSpawnGroupUtlVector<CSpawnGroupCallbackEntry> m_Callbacks; // +0x18..+0x30
    uint32_t m_nNextCallbackId;                                 // +0x30 guess: name
};
static_assert(offsetof(CSpawnGroupCompletionCallbackGameSystem, m_Callbacks) == 0x18, "m_Callbacks offset");
static_assert(offsetof(CSpawnGroupCompletionCallbackGameSystem, m_nNextCallbackId) == 0x30, "m_nNextCallbackId offset");
static_assert(sizeof(CSpawnGroupCompletionCallbackGameSystem) == 0x38, "CSpawnGroupCompletionCallbackGameSystem size");

extern CSpawnGroupCompletionCallbackGameSystem* g_pSpawnGroupCompletionCallbackGameSystem; // src: server.dll:0x1289b88, client.dll:0x11621b8; guess: name
