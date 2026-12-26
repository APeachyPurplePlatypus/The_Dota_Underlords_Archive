#pragma once
// src: RTTI (.?AVCAnimGraphGameSystem@@ in server.dll, COL off=0x0);
//      imp (tier0.dll!??1CThreadMutex@@QEAA@XZ, tier0.dll!g_pMemAlloc);
//      reads entity_common.h & tier0_threadtools.h read-only.
// Standalone Source 2 server CAnimGraphGameSystem header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "entity_common.h"
#include "tier0_threadtools.h"

void operator delete(void* pMem, size_t nSize) noexcept; // src: server.dll:0xb7f090

namespace AnimGraphGameSystemDetail {

struct CAnimGraphPendingList {
    uint16_t m_nCount;     // +0x00
    uint16_t m_nCapacity;  // +0x02
    void* m_pElements;     // +0x08

    // forceinline: CUtlLeanVector::Purge()
    inline void Purge() {
        m_nCount = 0;
        if (static_cast<int16_t>(m_nCapacity) > 0) {
            g_pMemAlloc->Free(m_pElements);
            m_pElements = nullptr;
        }
        m_nCapacity = 0;
    }

    inline ~CAnimGraphPendingList() {
        Purge();
    }
};
static_assert(sizeof(CAnimGraphPendingList) == 0x10, "CAnimGraphPendingList size");

} // namespace AnimGraphGameSystemDetail

// ---- CAnimGraphGameSystem (sizeof 0x60, inherits frozen CBaseGameSystem 0x18 & CThreadMutex 0x30) ----
class CAnimGraphGameSystem : public CBaseGameSystem {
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
    ~CAnimGraphGameSystem() override = default; // server.dll:0x7b60c0 (118 B, ??_GCAnimGraphGameSystem)

    AnimGraphGameSystemDetail::CAnimGraphPendingList m_vecPending; // +0x18..+0x28
    CThreadMutex m_Mutex;                                          // +0x28..+0x58
    uint64_t m_nMutexExtraFlags;                                   // +0x58..+0x60 (tail of tier0 0x38-byte mutex storage)
};
static_assert(offsetof(CAnimGraphGameSystem, m_vecPending) == 0x18, "CAnimGraphGameSystem::m_vecPending");
static_assert(offsetof(CAnimGraphGameSystem, m_Mutex) == 0x28, "CAnimGraphGameSystem::m_Mutex");
static_assert(sizeof(CAnimGraphGameSystem) == 0x60, "CAnimGraphGameSystem size");
