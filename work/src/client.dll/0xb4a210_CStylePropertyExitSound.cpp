// src: RTTI (.?AVCStylePropertyExitSound@panorama@@ in client.dll:0xb4a210, 195 B)
//      client.dll:0xaf4d00 (CUtlString::Purge), imp:tier0.dll!g_pMemAlloc
// Canonical Source 2 CStylePropertyExitSound scalar deleting dtor (size 0x28).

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

struct CUtlStringSimple {
    char* m_pString;
    void Purge(); // src: client.dll:0xaf4d00
    ~CUtlStringSimple() {
        if (m_pString) {
            Purge();
        }
    }
};

template <typename T>
struct CUtlMemorySimple {
    T* m_pMemory;           // +0x00
    int m_nAllocationCount; // +0x08
    int m_nGrowSize;        // +0x0c

    void Purge() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
    ~CUtlMemorySimple() {
        Purge();
    }
};

template <typename T>
struct CUtlVectorSimple {
    int m_Size;                  // +0x00
    int m_nFlags;                // +0x04
    CUtlMemorySimple<T> m_Mem;   // +0x08

    ~CUtlVectorSimple() {
        for (int i = m_Size - 1; i >= 0; --i) {
            m_Mem.m_pMemory[i].~T();
        }
        m_Size = 0;
        m_Mem.Purge();
    }
};

namespace panorama {

class CStyleProperty {
public:
    virtual ~CStyleProperty() {}
    uint8_t m_aBase[0x08]; // +0x08..+0x10 // RULE-EXCEPTION: filler-member, opaque base field
};

class CStylePropertyExitSound : public CStyleProperty {
public:
    CUtlVectorSimple<CUtlStringSimple> m_VecSounds; // +0x10

    CStylePropertyExitSound();
    ~CStylePropertyExitSound() override = default;
};
static_assert(offsetof(CStylePropertyExitSound, m_VecSounds) == 0x10, "m_VecSounds");
static_assert(sizeof(CStylePropertyExitSound) == 0x28, "CStylePropertyExitSound size");

} // namespace panorama

// Emit implicit scalar deleting dtor (client.dll:0xb4a210, 195 B)
panorama::CStylePropertyExitSound::CStylePropertyExitSound() {}
