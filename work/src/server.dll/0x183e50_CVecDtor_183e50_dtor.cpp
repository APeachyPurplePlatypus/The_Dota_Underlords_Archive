// src: FUN_183e50 (generated: vector-purge destructor; 10 vectors)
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

struct CLink;
struct CLinkList { void* m_pTail; CLink* m_pHead; };
struct CLink {
    CLink* m_pNext; CLink* m_pPrev; CLinkList* m_pList;
    ~CLink() {
        if (m_pList) {
            if (m_pPrev) {
                m_pPrev->m_pNext = m_pNext;
                if (m_pNext) m_pNext->m_pPrev = m_pPrev;
            } else if (m_pList->m_pHead == this) {
                CLink* pNext = m_pNext;
                m_pList->m_pHead = pNext;
                if (pNext) pNext->m_pPrev = nullptr;
            }
            m_pPrev = nullptr; m_pNext = nullptr; m_pList = nullptr;
        }
    }
};
struct CSub_1f3230_40 { uint8_t m_aData[40]; ~CSub_1f3230_40(); };
struct CSub_1f5220_56 { uint8_t m_aData[56]; ~CSub_1f5220_56(); };
class CBase_183e50 { public: virtual ~CBase_183e50(); uint8_t m_aBase[1160]; };
class CMid_183e50 : public CBase_183e50 {
public:
    virtual ~CMid_183e50() {}
    CSub_1f3230_40 m_Sub_490;
    CSub_1f3230_40 m_Sub_4b8;
    CSub_1f5220_56 m_Sub_4e0;
    CLink m_Link_518;
    uint64_t unk530;
};
class __declspec(novtable) CVecDtor_183e50 : public CMid_183e50 {
public:
    virtual ~CVecDtor_183e50();
    CUtlVectorRaw m_v538;
    uint8_t m_aGapv0[8];
    CUtlVectorRaw m_v558;
    CUtlVectorRaw m_v570;
    CUtlVectorRaw m_v588;
    CUtlVectorRaw m_v5a0;
    CUtlVectorRaw m_v5b8;
    CUtlVectorRaw m_v5d0;
    CUtlVectorRaw m_v5e8;
    CUtlVectorRaw m_v600;
    CUtlVectorRaw m_v618;
};
CVecDtor_183e50::~CVecDtor_183e50() {}
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CMid_183e50) == 1336, "CMid_183e50 size");
static_assert(offsetof(CMid_183e50, m_Sub_490) == 1168, "CMid_183e50::m_Sub_490");
static_assert(offsetof(CMid_183e50, m_Sub_4b8) == 1208, "CMid_183e50::m_Sub_4b8");
static_assert(offsetof(CMid_183e50, m_Sub_4e0) == 1248, "CMid_183e50::m_Sub_4e0");
static_assert(offsetof(CMid_183e50, m_Link_518) == 1304, "CMid_183e50::m_Link_518");
