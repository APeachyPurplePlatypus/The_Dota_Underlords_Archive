// src: FUN_1f8360 (generated: vector-purge destructor; 4 vectors)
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
class CBase_1f8360 { public: virtual ~CBase_1f8360(); uint8_t m_aBase[2120]; };
class __declspec(novtable) CVecDtor_1f8360 : public CBase_1f8360 {
public:
    virtual ~CVecDtor_1f8360();
    CUtlVectorRaw m_v850;
    CUtlVectorRaw m_v868;
    CUtlVectorRaw m_v880;
    uint8_t m_aGapv0[24];
    CUtlVectorRaw m_v8b0;
};
CVecDtor_1f8360::~CVecDtor_1f8360() {}
