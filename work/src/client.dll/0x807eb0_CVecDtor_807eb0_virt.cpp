// Compiler: MSVC 14.29.30037 (--toolset 14.29.30037, /Ob3 /d2inlS400)
// src: FUN_807eb0 (generated: vector-purge destructor; 4 members)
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
struct CSub_1b60d0_56 { uint8_t m_aData[56]; ~CSub_1b60d0_56(); };
struct CSub_807fd0_240 { uint8_t m_aData[240]; ~CSub_807fd0_240(); };
class CLvl1_807eb0 {
public:
    virtual ~CLvl1_807eb0() {}

};
class CVecDtor_807eb0 : public CLvl1_807eb0 {
public:
    virtual ~CVecDtor_807eb0();
    uint8_t m_aGap0[16];
    CUtlVectorRaw m_v18;
    CUtlVectorRaw m_v30;
    uint8_t m_aGap1[8];
    CSub_1b60d0_56 m_s50;
    CSub_807fd0_240 m_s88;
};
CVecDtor_807eb0::~CVecDtor_807eb0() {}
CVecDtor_807eb0 g_Inst_807eb0;
