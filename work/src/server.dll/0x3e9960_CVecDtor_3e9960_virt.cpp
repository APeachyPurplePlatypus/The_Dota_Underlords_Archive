// Compiler: MSVC 14.29.30037 (--toolset 14.29.30037, /Ob3)
// src: FUN_3e9960 (generated: vector-purge destructor; 2 members)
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
struct CSub_be8da0_136 { uint8_t m_aData[136]; ~CSub_be8da0_136(); };
class CLvl1_3e9960 {
public:
    virtual ~CLvl1_3e9960() {}

};
class CVecDtor_3e9960 : public CLvl1_3e9960 {
public:
    virtual ~CVecDtor_3e9960();
    uint8_t m_aGap0[16];
    CUtlVectorRaw m_v18;
    CSub_be8da0_136 m_s30;
};
CVecDtor_3e9960::~CVecDtor_3e9960() {}
CVecDtor_3e9960 g_Inst_3e9960;
