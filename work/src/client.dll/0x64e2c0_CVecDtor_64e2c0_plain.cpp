// Compiler: MSVC 14.29.30037 (--toolset 14.29.30037, /Ob3)
// src: FUN_64e2c0 (generated: vector-purge destructor; 4 members)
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
void Rel_af4d00(void*);
struct CPtr_af4d00_16 { void* m_p; uint8_t m_aData[8]; ~CPtr_af4d00_16() { if (m_p) Rel_af4d00(this); } };
struct CSub_663110_8 { uint8_t m_aData[8]; ~CSub_663110_8(); };
struct CVecDtor_64e2c0 {
    uint8_t m_aGap0[8];
    CUtlVectorRaw m_v8;
    uint8_t m_aGap1[72];
    CUtlVectorRaw m_v68;
    uint8_t m_aGap2[144];
    CPtr_af4d00_16 m_p110;
    CSub_663110_8 m_s120;
    ~CVecDtor_64e2c0();
};
CVecDtor_64e2c0::~CVecDtor_64e2c0() {}
