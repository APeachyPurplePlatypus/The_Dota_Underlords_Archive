// src: RTTI (.?AVCStylePropertyExitSound@panorama@@, .?AVCStyleProperty@panorama@@, client.dll:0xb4a210, 195 B);
//      imp (tier0.dll!g_pMemAlloc); uses shared source2/panorama_style_border.h & source2/panorama_style_opacitymask.h.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama_style_border.h"
#include "source2/panorama_style_opacitymask.h"

class IMemAlloc {
public:
    virtual void* Alloc(size_t nSize) = 0;                                   // slot 0
    virtual void* Realloc(void* pMem, size_t nSize) = 0;                     // slot 1
    virtual void* AllocNamed(size_t nSize, const char* pFileName, int nLine) = 0; // slot 2
    virtual void* ReallocNamed(void* pMem, size_t nSize, const char* pFileName, int nLine) = 0; // slot 3
    virtual void FreeNamed(void* pMem, const char* pFileName, int nLine) = 0; // slot 4
    virtual void Free(void* pMem) = 0;                                       // slot 5 (+0x28)
};

extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc; // src: tier0.dll!g_pMemAlloc

void operator delete(void* pMem, size_t nSize) noexcept; // src: client.dll:0xacbeb0

namespace panorama {

struct CStyleExitSoundMemory {
    CStyleImageString* m_pMemory; // +0x00
    int32_t m_nAllocationCount;   // +0x08
    int32_t m_nGrowSize;          // +0x0c

    bool IsExternallyAllocated() const {
        return (m_nGrowSize & 0xc0000000) != 0;
    }

    void Purge() {
        if (!IsExternallyAllocated()) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CStyleExitSoundMemory() {
        Purge();
    }
};
static_assert(sizeof(CStyleExitSoundMemory) == 0x10, "CStyleExitSoundMemory size");

struct CStyleExitSoundVector {
    int32_t m_Size;                 // +0x00
    CStyleExitSoundMemory m_Memory; // +0x08

    void Purge() {
        for (int32_t i = m_Size - 1; i >= 0; --i) {
            m_Memory.m_pMemory[i].~CStyleImageString();
        }
        m_Size = 0;
        m_Memory.Purge();
    }

    ~CStyleExitSoundVector() {
        Purge();
    }
};
static_assert(sizeof(CStyleExitSoundVector) == 0x18, "CStyleExitSoundVector size");

class CStylePropertyExitSound : public CStyleProperty {
public:
    static void* operator new(size_t nSize);

    CStyleExitSoundVector m_vecSounds; // +0x10..+0x28
};
static_assert(offsetof(CStylePropertyExitSound, m_vecSounds) == 0x10, "CStylePropertyExitSound::m_vecSounds");
static_assert(sizeof(CStylePropertyExitSound) == 0x28, "CStylePropertyExitSound size");

CStylePropertyExitSound* CreateExitSound() {
    return new CStylePropertyExitSound();
}

} // namespace panorama
