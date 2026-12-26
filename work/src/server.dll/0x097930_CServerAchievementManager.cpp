// src: RTTI (.?AVCServerAchievementManager@@ in server.dll:0x097930, 222 B)
//      RTTI base (.?AVIGameEventListener2@@, vtable server.dll:0xc8cc08)
//      RTTI base (.?AVCGameEventListener@@, vtable server.dll:0xc8cc20)
//      server.dll:0x09a860 (member dtor)
// Canonical Source 2 CServerAchievementManager scalar deleting dtor (size 0x168).

#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void* pMem) = 0; // +0x28
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc; // src: imp:tier0.dll!g_pMemAlloc

class IGameEventManager2 {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void RemoveListener(void* pListener) = 0; // +0x28
};
extern IGameEventManager2* gameeventmanager; // src: server.dll:0x12b3870

struct CUtlMemoryRaw {
    void* m_pMemory;            // +0x00 (+0x38)
    int32_t m_nAllocationCount; // +0x08 (+0x40)
    int32_t m_nGrowSize;        // +0x0c (+0x44)

    ~CUtlMemoryRaw() {
        if (!(m_nGrowSize & 0xC0000000)) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct CAchievementVecBase {
    uint8_t m_aHead[0x08]; // +0x00..+0x08 // RULE-EXCEPTION: filler-member, opaque vector header
    CUtlMemoryRaw m_Mem;   // +0x08..+0x18
};

class CAchievementVec : public CAchievementVecBase {
public:
    uint8_t m_aTail[0x120]; // +0x18..+0x138 // RULE-EXCEPTION: filler-member, opaque manager body

    void Destroy(); // src: server.dll:0x09a860
    ~CAchievementVec() { Destroy(); }
};

class IGameSystem {
public:
    virtual ~IGameSystem() {}
    uint8_t m_aPad[0x08]; // +0x08..+0x10 // RULE-EXCEPTION: filler-member, opaque base field
};

class IGameEventListener2 {
public:
    virtual ~IGameEventListener2() {}
};

class CGameEventListener : public IGameEventListener2 {
public:
    bool m_bRegisteredForEvents; // +0x08

    ~CGameEventListener() override {
        if (m_bRegisteredForEvents) {
            if (gameeventmanager) {
                gameeventmanager->RemoveListener(this);
            }
            m_bRegisteredForEvents = false;
        }
    }
};
static_assert(sizeof(CGameEventListener) == 0x10, "CGameEventListener size");

class IAchievementMgr {
public:
    virtual void Slot0() = 0;
    uint8_t m_aPad[0x08]; // +0x08..+0x10 // RULE-EXCEPTION: filler-member, opaque base field
};

class CServerAchievementManager : public IGameSystem, public CGameEventListener, public IAchievementMgr {
public:
    CAchievementVec m_Vec; // +0x30..+0x168

    void Slot0() override {}
    CServerAchievementManager();
    ~CServerAchievementManager() override {}
};
static_assert(offsetof(CServerAchievementManager, m_Vec) == 0x30, "m_Vec");
static_assert(sizeof(CServerAchievementManager) == 0x168, "CServerAchievementManager size");

// Emit implicit scalar deleting dtor (server.dll:0x097930, 222 B)
CServerAchievementManager::CServerAchievementManager() {}
