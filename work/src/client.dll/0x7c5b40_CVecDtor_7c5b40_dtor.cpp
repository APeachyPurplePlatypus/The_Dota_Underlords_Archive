// src: FUN_7c5b40 (generated: vector-purge destructor; 7 vectors)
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
struct CSub_7e1820_24 { uint8_t m_aData[24]; ~CSub_7e1820_24(); };
struct CVecDtor_7c5b40 {
    CUtlVectorRaw m_v0;
    CUtlVectorRaw m_v18;
    CUtlVectorRaw m_v30;
    CSub_7e1820_24 m_Sub_48;
    CUtlVectorRaw m_v60;
    CUtlVectorRaw m_v78;
    CUtlVectorRaw m_v90;
    CUtlVectorRaw m_va8;
    ~CVecDtor_7c5b40();
};
CVecDtor_7c5b40::~CVecDtor_7c5b40() {}
