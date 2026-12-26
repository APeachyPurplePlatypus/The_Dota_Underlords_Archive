// src: FUN_001f8890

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
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc; // src: imp:tier0.dll!g_pMemAlloc

struct CUtlMemoryRaw {
    void* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;
    void Purge() {
        if ((m_nGrowSize & 0xC0000000) == 0) {
            if (m_pMemory) { g_pMemAlloc->Free(m_pMemory); m_pMemory = nullptr; }
            m_nAllocationCount = 0;
        }
    }
    ~CUtlMemoryRaw() { Purge(); }
};
struct CUtlVectorRaw {
    int32_t m_Size;
    CUtlMemoryRaw m_Memory;
    ~CUtlVectorRaw() { m_Size = 0; m_Memory.Purge(); }
};

class CDAC_Modifier { public: virtual ~CDAC_Modifier(); uint64_t m_aModifierBase[0x840 / 8 - 1]; };
class __declspec(novtable) CDAC_Modifier_Vecs6 : public CDAC_Modifier {
public:
    virtual ~CDAC_Modifier_Vecs6();
    CUtlVectorRaw m_v0, m_v1, m_v2, m_v3, m_v4, m_v5;
};
static_assert(sizeof(CDAC_Modifier_Vecs6) == 0x8d0, "size");
CDAC_Modifier_Vecs6::~CDAC_Modifier_Vecs6() {}
