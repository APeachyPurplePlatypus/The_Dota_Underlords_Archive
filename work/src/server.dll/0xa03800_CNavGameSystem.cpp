// src: RTTI (.?AVCNavGameSystem@@ in server.dll:0xa03800, 162 B)
//      RTTI base (.?AVIGameSystem@@, vtable server.dll:0xc8c950)
//      server.dll:0xba78b0 (SetActiveNavSystem)
//      server.dll:0x09a860 (CUtlOrderedSet::Purge)
// Canonical Source 2 CNavGameSystem scalar deleting dtor (size 0x48).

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

extern void SetActiveNavSystem(void* pSys); // src: server.dll:0xba78b0

struct CUtlMemoryRaw {
    void* m_pMemory;            // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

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

struct NavOrderedSetBase {
    uint8_t m_aHead[0x08]; // +0x00..+0x08 // RULE-EXCEPTION: filler-member, opaque set header
    CUtlMemoryRaw m_Mem;   // +0x08..+0x18
};

class CNavOrderedSet : public NavOrderedSetBase {
public:
    void Purge(); // src: server.dll:0x09a860
    ~CNavOrderedSet() { Purge(); }
};

class INavMesh {
public:
    virtual ~INavMesh() {}
};

class IGameSystem {
public:
    virtual ~IGameSystem() {}
};

class CNavGameSystem : public IGameSystem {
public:
    uint8_t m_aHead08[0x10]; // +0x08..+0x18 // RULE-EXCEPTION: filler-member, opaque base fields
    CNavOrderedSet m_Set18;  // +0x18..+0x30
    uint8_t m_aMid30[0x10];  // +0x30..+0x40 // RULE-EXCEPTION: filler-member, opaque scalar fields
    INavMesh* m_pNavMesh;    // +0x40

    CNavGameSystem();
    ~CNavGameSystem() override {
        delete m_pNavMesh;
        SetActiveNavSystem(nullptr);
    }
};
static_assert(offsetof(CNavGameSystem, m_Set18) == 0x18, "m_Set18");
static_assert(offsetof(CNavGameSystem, m_pNavMesh) == 0x40, "m_pNavMesh");
static_assert(sizeof(CNavGameSystem) == 0x48, "CNavGameSystem size");

// Emit implicit scalar deleting dtor (server.dll:0xa03800, 162 B)
CNavGameSystem::CNavGameSystem() {}
