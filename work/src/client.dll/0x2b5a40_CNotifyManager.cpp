// src: RTTI (.?AVCNotifyManager@@ in client.dll & server.dll; base .?AVIGameSystem@@ @ 0xd08e00;
//      imp:tier0.dll!g_pMemAlloc)
// Reconstructed Source 2 CNotifyManager straight-line methods (3 RVAs in client.dll + 3 exact 1:1 twins in server.dll):
//   LevelShutdownPreEntity (0x2b5bd0 / 0x3f4fc0, 205 B),
//   OnEntityDeleted (0x2b5d80 / 0x3f5170, 70 B),
//   ??_GCNotifyManager (0x2d4460 / 0x413270, 157 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "../../include/source2/entity_common.h"

class INotify;

struct NotifyEvent_t {
    INotify* m_pNotify;         // +0x00
    CEntityInstance* m_pEntity; // +0x08
};
static_assert(sizeof(NotifyEvent_t) == 0x10, "NotifyEvent_t size");

template <typename T>
class CNotifyUtlMemory {
public:
    T* m_pMemory;              // +0x00
    int32_t m_nAllocationCount;// +0x08
    int32_t m_nGrowSize;       // +0x0c

    bool IsExternallyAllocated() const {
        return (m_nGrowSize & static_cast<int32_t>(0xC0000000u)) != 0;
    }

    void Purge() {
        if (!IsExternallyAllocated()) {
            if (m_pMemory != nullptr) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CNotifyUtlMemory() {
        Purge();
    }
};
static_assert(sizeof(CNotifyUtlMemory<NotifyEvent_t>) == 0x10, "CNotifyUtlMemory size");

template <typename T>
class CNotifyUtlVector {
public:
    int32_t m_Size;               // +0x00
    CNotifyUtlMemory<T> m_Memory; // +0x08

    void Remove(int32_t elem) {
        int32_t numMoved = m_Size - elem - 1;
        if (numMoved > 0) {
            memmove(&m_Memory.m_pMemory[elem], &m_Memory.m_pMemory[elem + 1], static_cast<size_t>(numMoved) * sizeof(T));
        }
        --m_Size;
    }

    int32_t Find(const T& src) const {
        for (int32_t i = 0; i < m_Size; ++i) {
            if (m_Memory.m_pMemory[i] == src) {
                return i;
            }
        }
        return -1;
    }

    void FindAndRemove(const T& src) {
        int32_t elem = Find(src);
        if (elem != -1) {
            Remove(elem);
        }
    }

    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }

    ~CNotifyUtlVector() {
        Purge();
    }
};
static_assert(sizeof(CNotifyUtlVector<NotifyEvent_t>) == 0x18, "CNotifyUtlVector size");

class INotifyEntityListener {
public:
    virtual void OnEntityCreated(CEntityInstance* pEntity);
    virtual void OnEntitySpawned(CEntityInstance* pEntity);
    virtual void OnEntityDeleted(CEntityInstance* pEntity);
};

class CNotifyEntitySystem {
public:
    uint8_t m_OpaqueEntitySystemHeader[0x20a0]; // RULE-EXCEPTION: filler-member, opaque non-schema CGameEntitySystem prefix before m_EntityListeners (+0x20a0)
    CNotifyUtlVector<INotifyEntityListener*> m_EntityListeners; // +0x20a0
};
static_assert(offsetof(CNotifyEntitySystem, m_EntityListeners) == 0x20a0, "m_EntityListeners offset");

extern CNotifyEntitySystem* g_pNotifyEntitySystem; // src: client.dll:0x118d6b0

struct NotifyDestroyParams_t {
    uint8_t m_nEventFlags;
};

class CAutoGameSystemStub : public IGameSystem {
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

};
static_assert(sizeof(CAutoGameSystemStub) == 0x10, "CAutoGameSystemStub size");

class INotify {
public:
    virtual void AddEvent(INotify* pNotify, CEntityInstance* pEntity);                            // slot 0 (+0x00)
    virtual void RemoveEvent(INotify* pNotify, CEntityInstance* pEntity);                         // slot 1 (+0x08)
    virtual void ReportNamedEvent(CEntityInstance* pEntity, const char* pszEventName);            // slot 2 (+0x10)
    virtual void ReportSystemEvent(CEntityInstance* pEntity, int32_t nEventType, void* pParams);  // slot 3 (+0x18)
    virtual void ClearEntity(CEntityInstance* pEntity);                                           // slot 4 (+0x20)
};

class CNotifyManager : public CAutoGameSystemStub, public INotify, public INotifyEntityListener {
public:
    CNotifyManager();
    void LevelShutdownPreEntity();
    virtual void OnEntityDeleted(CEntityInstance* pEntity) override;

    void ReportDestroyEvent(CEntityInstance* pEntity) {
        NotifyDestroyParams_t* pParamPtr;
        NotifyDestroyParams_t params;
        pParamPtr = &params;
        ReportSystemEvent(pEntity, 2, &pParamPtr);
    }

    void* m_pActiveDispatch;                      // +0x20
    CNotifyUtlVector<NotifyEvent_t> m_NotifyList; // +0x28..+0x40
};
static_assert(offsetof(CNotifyManager, m_NotifyList) == 0x28, "CNotifyManager::m_NotifyList offset");
static_assert(sizeof(CNotifyManager) == 0x40, "CNotifyManager size");

// Force implicit ~CNotifyManager scalar deleting destructor emission (client.dll:0x2d4460, 157 B)
CNotifyManager::CNotifyManager() : m_pActiveDispatch(nullptr) {}

// client.dll:0x2b5bd0 (205 B), server.dll:0x3f4fc0 (205 B)
void CNotifyManager::LevelShutdownPreEntity() {
    g_pNotifyEntitySystem->m_EntityListeners.FindAndRemove(static_cast<INotifyEntityListener*>(this));
    m_NotifyList.Purge();
}

// client.dll:0x2b5d80 (70 B), server.dll:0x3f5170 (70 B)
void CNotifyManager::OnEntityDeleted(CEntityInstance* pEntity) {
    ReportDestroyEvent(pEntity);
    ClearEntity(pEntity);
}
