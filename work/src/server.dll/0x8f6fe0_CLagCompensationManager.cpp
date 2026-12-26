// src: RTTI (.?AVCLagCompensationManager@@ in server.dll:0x8f6fe0, 135 B)
//      server.dll:0x8cd980, server.dll:0x09a860, imp:tier0.dll!g_pMemAlloc
// Canonical Source 2 CLagCompensationManager scalar deleting dtor (size 0x98).

#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void* pMem) = 0; // +0x28
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;

template <typename T>
struct CUtlMemorySimple {
    T* m_pMemory;           // +0x00
    int m_nAllocationCount; // +0x08
    int m_nGrowSize;        // +0x0c

    ~CUtlMemorySimple() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct LagCompVec20 {
    int m_Size;                      // +0x00
    int m_nFlags;                    // +0x04
    CUtlMemorySimple<uint64_t> m_Mem;// +0x08
    void PurgeElements();            // src: server.dll:0x09a860
    ~LagCompVec20() {
        PurgeElements();
    }
};

struct LagCompVec70 {
    uint8_t m_aData[0x28]; // RULE-EXCEPTION: filler-member, opaque lag comp state
    ~LagCompVec70();       // src: server.dll:0x8cd980
};

class IGameSystem {
public:
    virtual ~IGameSystem() {}
    uint8_t m_aBase[0x18]; // +0x08..+0x20 // RULE-EXCEPTION: filler-member, opaque base fields
};

class CLagCompensationManager : public IGameSystem {
public:
    LagCompVec20 m_Vec20;  // +0x20
    uint8_t m_aMid[0x38];  // +0x38..+0x70 // RULE-EXCEPTION: filler-member, opaque manager fields
    LagCompVec70 m_Vec70;  // +0x70

    CLagCompensationManager();
    ~CLagCompensationManager() override = default;
};
static_assert(offsetof(CLagCompensationManager, m_Vec20) == 0x20, "m_Vec20");
static_assert(offsetof(CLagCompensationManager, m_Vec70) == 0x70, "m_Vec70");
static_assert(sizeof(CLagCompensationManager) == 0x98, "CLagCompensationManager size");

// Emit implicit scalar deleting dtor (server.dll:0x8f6fe0, 135 B)
CLagCompensationManager::CLagCompensationManager() {}
