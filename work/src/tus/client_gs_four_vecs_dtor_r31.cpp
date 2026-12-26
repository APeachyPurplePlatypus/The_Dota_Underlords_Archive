// src: RTTI (.?AVIGameSystem@@ vftable client.dll:0xd08e00)
// client.dll:0x8382b0 (264 B, build 552) - guess: CGameSystemFourVecsDtor::~CGameSystemFourVecsDtor

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"

template <class T>
struct GsUtlMemory {
    enum { EXTERNAL_FLAGS = 0xC0000000u };

    T* m_pMemory;           // +0x00
    int m_nAllocationCount; // +0x08
    int m_nGrowSize;        // +0x0c

    ~GsUtlMemory() { Purge(); }

    void Purge() {
        if ((m_nGrowSize & EXTERNAL_FLAGS) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

template <class T>
struct GsUtlVector {
    int m_Size;               // +0x00
    GsUtlMemory<T> m_Memory;  // +0x08

    ~GsUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(GsUtlVector<void*>) == 0x18, "GsUtlVector");

class IGameSystem {
public:
    virtual ~IGameSystem() {}
};

class __declspec(novtable) CGameSystemFourVecsDtor : public IGameSystem {
public:
    ~CGameSystemFourVecsDtor() override;

    uint64_t m_nField08;            // +0x08
    uint64_t m_nField10;            // +0x10
    GsUtlVector<void*> m_Vec18;     // +0x18
    GsUtlVector<void*> m_Vecs30[4]; // +0x30..+0x8f
};
static_assert(offsetof(CGameSystemFourVecsDtor, m_Vec18) == 0x18, "m_Vec18");
static_assert(offsetof(CGameSystemFourVecsDtor, m_Vecs30) == 0x30, "m_Vecs30");
static_assert(sizeof(CGameSystemFourVecsDtor) == 0x90, "CGameSystemFourVecsDtor");

CGameSystemFourVecsDtor::~CGameSystemFourVecsDtor() {
}
