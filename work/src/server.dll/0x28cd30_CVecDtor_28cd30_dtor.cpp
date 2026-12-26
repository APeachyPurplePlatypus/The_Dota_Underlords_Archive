// src: FUN_28cd30 (generated: vector-purge destructor; 9 vectors)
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
class CBase_28cd30 { public: virtual ~CBase_28cd30(); uint8_t m_aBase[1392]; };
class __declspec(novtable) CVecDtor_28cd30 : public CBase_28cd30 {
public:
    virtual ~CVecDtor_28cd30();
    CUtlVectorRaw m_v578;
    CUtlVectorRaw m_v590;
    CUtlVectorRaw m_v5a8;
    CUtlVectorRaw m_v5c0;
    CUtlVectorRaw m_v5d8;
    CUtlVectorRaw m_v5f0;
    CUtlVectorRaw m_v608;
    CUtlVectorRaw m_v620;
    CUtlVectorRaw m_v638;
};
CVecDtor_28cd30::~CVecDtor_28cd30() {}
