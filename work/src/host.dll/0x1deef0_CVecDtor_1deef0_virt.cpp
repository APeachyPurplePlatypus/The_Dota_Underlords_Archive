// Compiler: MSVC 14.29.30037 (--toolset 14.29.30037, /Ob3)
// src: FUN_1deef0 (generated: vector-purge destructor; 8 members)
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
class CLvl1_1deef0 {
public:
    virtual ~CLvl1_1deef0() {}

};
class __declspec(novtable) CVecDtor_1deef0 : public CLvl1_1deef0 {
public:
    virtual ~CVecDtor_1deef0();
    uint8_t m_aGap0[80];
    CUtlVectorRaw m_v58;
    CUtlVectorRaw m_v70;
    CUtlVectorRaw m_v88;
    CUtlVectorRaw m_va0;
    CUtlVectorRaw m_vb8;
    CUtlVectorRaw m_vd0;
    uint8_t m_aGap1[40];
    CUtlVectorRaw m_v110;
    CUtlVectorRaw m_v128;
};
CVecDtor_1deef0::~CVecDtor_1deef0() {}
