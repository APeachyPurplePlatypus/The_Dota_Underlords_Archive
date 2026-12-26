// Compiler: MSVC 14.29.30037 (--toolset 14.29.30037, /Ob3)
// src: FUN_87e720 (generated: vector-purge destructor; 3 members)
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
struct CSub_2598d0_64 { uint8_t m_aData[64]; ~CSub_2598d0_64(); };
struct CSub_c09ec0_128 { uint8_t m_aData[128]; ~CSub_c09ec0_128(); };
class CLvl1_87e720 {
public:
    virtual ~CLvl1_87e720() {}

};
class CVecDtor_87e720 : public CLvl1_87e720 {
public:
    virtual ~CVecDtor_87e720();
    uint8_t m_aGap0[8];
    CSub_2598d0_64 m_s10;
    CUtlVectorRaw m_v50;
    CSub_c09ec0_128 m_s68;
};
CVecDtor_87e720::~CVecDtor_87e720() {}
CVecDtor_87e720 g_Inst_87e720;
