// src: FUN_a6e000 (generated: vector-purge destructor; 12 vectors)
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
struct CVecDtor_a6e000 {
    uint8_t m_aGapm0[8];
    CUtlVectorRaw m_v8;
    CUtlVectorRaw m_v20;
    CUtlVectorRaw m_v38;
    CUtlVectorRaw m_v50;
    CUtlVectorRaw m_v68;
    CUtlVectorRaw m_v80;
    CUtlVectorRaw m_v98;
    CUtlVectorRaw m_vb0;
    CUtlVectorRaw m_vc8;
    CUtlVectorRaw m_ve0;
    CUtlVectorRaw m_vf8;
    CUtlVectorRaw m_v110;
    ~CVecDtor_a6e000();
};
CVecDtor_a6e000::~CVecDtor_a6e000() {}
