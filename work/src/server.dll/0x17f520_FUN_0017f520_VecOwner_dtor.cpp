// src: FUN_0017f520 (destructor of a class with a link, three sub-objects and five CUtlVector members; 14.29 /Ob3)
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

struct CPartA { int32_t m_Size; void* m_pMemory; uint64_t m_aData[5]; ~CPartA(); };
struct CPartB { int32_t m_Size; void* m_pMemory; uint64_t m_aData[3]; ~CPartB(); };

class CBase { public: virtual ~CBase(); uint64_t m_aBase[0x488 / 8]; };
class CMid : public CBase {
public:
    virtual ~CMid() {}
    CPartB m_B1;   // 0x490
    CPartB m_B2;   // 0x4b8
    CPartA m_A;    // 0x4e0
    CLink m_Link;  // 0x518
    uint64_t m_nField530;
};
class __declspec(novtable) CDerived : public CMid {
public:
    virtual ~CDerived();
    CUtlVectorRaw m_v0, m_v1, m_v2, m_v3, m_v4;
};
static_assert(offsetof(CDerived, m_v0) == 0x538, "x");
CDerived::~CDerived() {}
