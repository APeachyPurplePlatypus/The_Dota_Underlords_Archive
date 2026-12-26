// Compiler: MSVC 14.29.30037 (--toolset 14.29.30037, /Ob3)
// src: FUN_6a6f70 (generated: vector-purge destructor; 4 members)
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
struct CSub_123b40_48 { uint8_t m_aData[48]; ~CSub_123b40_48(); };
struct CSub_6af2e0_56 { uint8_t m_aData[56]; ~CSub_6af2e0_56(); };
struct CSub_344d80_56 { uint8_t m_aData[56]; ~CSub_344d80_56(); };
class CLvl1_6a6f70 {
public:
    virtual ~CLvl1_6a6f70() {}

};
class CVecDtor_6a6f70 : public CLvl1_6a6f70 {
public:
    virtual ~CVecDtor_6a6f70();
    uint8_t m_aGap0[24];
    CSub_123b40_48 m_s20;
    CUtlVectorRaw m_v50;
    uint8_t m_aGap1[8];
    CSub_6af2e0_56 m_s70;
    CSub_344d80_56 m_sa8;
};
CVecDtor_6a6f70::~CVecDtor_6a6f70() {}
CVecDtor_6a6f70 g_Inst_6a6f70;
