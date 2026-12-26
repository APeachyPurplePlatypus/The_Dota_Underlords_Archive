// src: FUN_1e7060 (generated: vector-purge destructor; 4 vectors)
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
struct CSub_398010_56 { uint8_t m_aData[56]; ~CSub_398010_56(); };
struct CSub_375670_112 { uint8_t m_aData[112]; ~CSub_375670_112(); };
class CBase_1e7060 { public: virtual ~CBase_1e7060(); uint8_t m_aBase[40]; };
class CVecDtor_1e7060 : public CBase_1e7060 {
public:
    virtual ~CVecDtor_1e7060();
    CUtlVectorRaw m_v30;
    CUtlVectorRaw m_v48;
    uint8_t m_aGapv0[32];
    CUtlVectorRaw m_v80;
    CSub_398010_56 m_Sub_98;
    CSub_375670_112 m_Sub_d0;
    CUtlVectorRaw m_v140;
};
CVecDtor_1e7060::~CVecDtor_1e7060() {}
