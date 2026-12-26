// src: RTTI (`CDAC_Modifier_EnnoAirBrawlTarget::scalar deleting destructor` 0x111d60 [52 B]
//            & `CDAC_Modifier_Granny_Lizard_Bazooka::scalar deleting destructor` 0x1f7e70 [182 B])
// Verified byte-identical under MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`):
//   - `server.dll:0x111d60`: 52/52 B, 16/16 insns `match: true` (315 twins across server/client/host)
//   - `server.dll:0x1f7e70`: 182/182 B, 45/45 insns `match: true` (26 `CUtlVector` dtor twins across server/client)

#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void* Realloc_Debug(void* pMem, size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void Free_Debug(void* pMem, const char* pFileName, int nLine) = 0;
    virtual void Free(void* pMem) = 0;
};

__declspec(dllimport) extern IMemAlloc* g_pMemAlloc;

void operator delete(void* pMem, size_t nSize) noexcept;

struct CUtlMemoryRaw {
    void* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;

    bool IsExternallyAllocated() const {
        return (m_nGrowSize & 0xC0000000) != 0;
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

    ~CUtlMemoryRaw() {
        Purge();
    }
};

struct CUtlVectorRaw {
    int32_t m_Size;
    CUtlMemoryRaw m_Memory;

    ~CUtlVectorRaw() {
        m_Size = 0;
        m_Memory.Purge();
    }
};

class CDAC_Modifier {
public:
    virtual ~CDAC_Modifier();
    uint64_t m_aModifierBase[0x840 / 8 - 1];
};

static_assert(sizeof(CDAC_Modifier) == 0x840, "CDAC_Modifier size mismatch");

class CDAC_Modifier_EnnoAirBrawlTarget : public CDAC_Modifier {
public:
    uint64_t m_aState[7];
    virtual void OnTick() {}
};

static_assert(sizeof(CDAC_Modifier_EnnoAirBrawlTarget) == 0x878, "CDAC_Modifier_EnnoAirBrawlTarget size mismatch");

class CDAC_Modifier_Granny_Lizard_Bazooka : public CDAC_Modifier {
public:
    uint64_t m_nField840;
    uint64_t m_nField848;
    uint64_t m_nField850;
    uint64_t m_nField858;
    CUtlVectorRaw m_vecProjectiles; // +0x860
    uint64_t m_nField878;
    uint64_t m_nField880;
    uint64_t m_nField888;
    uint64_t m_nField890;
    uint64_t m_nField898;
    virtual void OnTick() {}
};

static_assert(sizeof(CDAC_Modifier_Granny_Lizard_Bazooka) == 0x8a0, "CDAC_Modifier_Granny_Lizard_Bazooka size mismatch");

CDAC_Modifier_EnnoAirBrawlTarget g_ModifierEnno;
CDAC_Modifier_Granny_Lizard_Bazooka g_ModifierGranny;
