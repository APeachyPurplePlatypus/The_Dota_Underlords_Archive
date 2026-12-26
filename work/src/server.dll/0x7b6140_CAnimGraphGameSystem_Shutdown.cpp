// src: RTTI (.?AVCAnimGraphGameSystem@@ in server.dll);
//      str ("C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\animgraph_gamesystem.cpp" at server.dll:0xefb3c0);
//      imp:tier0.dll!?Lock@CThreadMutex@@QEAAXPEBDH@Z, imp:tier0.dll!?Unlock@CThreadMutex@@QEAAXPEBDH@Z, g_pMemAlloc;
//      reuses work/include/source2/entity_common.h read-only.
// Reconstructed Source 2 server CAnimGraphGameSystem::LevelShutdownPreEntity (server.dll:0x7b6140, 113 B).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/entity_common.h"
#include "../../include/source2/tier0_threadtools.h"

struct CAnimGraphPendingList {
    uint16_t m_nCount;     // +0x00
    uint16_t m_nCapacity;  // +0x02
    void* m_pElements;     // +0x08

    inline void Purge() {
        m_nCount = 0;
        if (static_cast<int16_t>(m_nCapacity) > 0) {
            g_pMemAlloc->Free(m_pElements);
            m_pElements = nullptr;
        }
        m_nCapacity = 0;
    }
};

class CAnimGraphGameSystem : public CBaseGameSystem {
public:
    void Shutdown() override; // server.dll:0x7b6140

    CAnimGraphPendingList m_vecPending; // +0x18..+0x28
    CThreadMutex m_Mutex;               // +0x28..+0x58
    uint64_t m_nMutexExtraFlags;        // +0x58..+0x60
};
static_assert(offsetof(CAnimGraphGameSystem, m_vecPending) == 0x18, "CAnimGraphGameSystem::m_vecPending");
static_assert(offsetof(CAnimGraphGameSystem, m_Mutex) == 0x28, "CAnimGraphGameSystem::m_Mutex");
static_assert(sizeof(CAnimGraphGameSystem) == 0x60, "CAnimGraphGameSystem size");

// server.dll:0x7b6140 (113 B)
void CAnimGraphGameSystem::Shutdown() {
    m_Mutex.Lock("C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\animgraph_gamesystem.cpp", 90);
    m_vecPending.Purge();
    m_Mutex.Unlock(nullptr, -1);
}
