// src: RTTI (.?AVCServerAchievementManager@@, .?AVIAchievementMgr@@, .?AVCGameEventListener@@,
//            .?AVIGameEventListener2@@, .?AVIGameSystem@@ in server.dll);
//      imp:tier0.dll!g_pMemAlloc;
//      reuses work/include/source2/tier0_memalloc.h read-only.
// Reconstructed Source 2 server CServerAchievementManager scalar deleting destructor (server.dll:0x097930, 222 B).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/tier0_memalloc.h"

class IGameEventListener2;

class IGameEventManager2 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void RemoveListener(IGameEventListener2* pListener); // slot 5 (+0x28)
};

extern IGameEventManager2* g_pGameEventManager; // src: server.dll:0x12b3870

struct CAchievementTreeMem {
    ~CAchievementTreeMem() {
        Purge();
    }

    void Purge() {
        if ((m_nGrowSize & 0xC0000000u) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    void* m_pMemory;            // +0x00
    int32_t m_nAllocationCount; // +0x08
    uint32_t m_nGrowSize;       // +0x0c
};
static_assert(sizeof(CAchievementTreeMem) == 0x10, "CAchievementTreeMem size");

struct CAchievementRBTree {
    void RemoveAll(); // src: server.dll:0x09a860

    ~CAchievementRBTree() {
        RemoveAll();
    }

    uint64_t m_pLessFunc;          // +0x00
    CAchievementTreeMem m_Memory;  // +0x08..+0x18
    uint16_t m_Root;               // +0x18
    uint16_t m_NumElements;        // +0x1a
    uint16_t m_FirstFree;          // +0x1c
    uint16_t m_LastAlloc;          // +0x1e
    void* m_pElements;             // +0x20
};
static_assert(offsetof(CAchievementRBTree, m_Memory) == 0x08, "CAchievementRBTree::m_Memory");
static_assert(sizeof(CAchievementRBTree) == 0x28, "CAchievementRBTree size");

class IGameSystem {
public:
    virtual ~IGameSystem() {}
    const char* m_pszName; // +0x08
};
static_assert(sizeof(IGameSystem) == 0x10, "IGameSystem size");

class IGameEventListener2 {
public:
    virtual ~IGameEventListener2() {}
};

class CGameEventListener : public IGameEventListener2 {
public:
    ~CGameEventListener() override {
        if (m_bRegisteredForEvents) {
            if (g_pGameEventManager) {
                g_pGameEventManager->RemoveListener(this);
            }
            m_bRegisteredForEvents = false;
        }
    }

    bool m_bRegisteredForEvents; // +0x08
};
static_assert(sizeof(CGameEventListener) == 0x10, "CGameEventListener size");

class IAchievementMgr {
public:
    virtual void ResetAchievements() {}

    uint64_t m_nReserved08;                // +0x08
    CAchievementRBTree m_mapAchievement;   // +0x10..+0x38
};
static_assert(sizeof(IAchievementMgr) == 0x38, "IAchievementMgr size");

class CServerAchievementManager
    : public IGameSystem
    , public CGameEventListener
    , public IAchievementMgr {
public:
    ~CServerAchievementManager() override;
    void ResetAchievements() override;

    uint64_t m_aRest[0x110 / 8]; // +0x58..+0x168
};
static_assert(sizeof(CServerAchievementManager) == 0x168, "CServerAchievementManager size");

// server.dll:0x097930 (scalar deleting dtor, 222 B)
CServerAchievementManager::~CServerAchievementManager() = default;
