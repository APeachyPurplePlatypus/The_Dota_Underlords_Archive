// src: FUN_001f8890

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


// src: FUN_ (family of destructors that purge N contiguous CUtlVector members, then tail-call the base destructor)
template <int BaseSize, int Id> class CVecBase { public: virtual ~CVecBase(); uint64_t m_aBase[BaseSize / 8 - 1]; };

// 0x1f8890
class __declspec(novtable) CVecOwnerA : public CVecBase<0x840, 0> {
public:
    virtual ~CVecOwnerA() {}
    CUtlVectorRaw m_v0, m_v1, m_v2, m_v3, m_v4, m_v5;
};
CVecOwnerA g_OwnerA;

// 0x378190
class __declspec(novtable) CVecOwnerB : public CVecBase<0x850, 0> {
public:
    virtual ~CVecOwnerB() {}
    CUtlVectorRaw m_v0, m_v1, m_v2, m_v3, m_v4, m_v5;
};
CVecOwnerB g_OwnerB;

// 0x377430
class __declspec(novtable) CVecOwnerC : public CVecBase<0x850, 0> {
public:
    virtual ~CVecOwnerC() {}
    CUtlVectorRaw m_v0, m_v1, m_v2, m_v3, m_v4;
};
CVecOwnerC g_OwnerC;

// 0x223aa0
class __declspec(novtable) CVecOwnerD : public CVecBase<0x578, 1> {
public:
    virtual ~CVecOwnerD() {}
    CUtlVectorRaw m_v0, m_v1, m_v2, m_v3, m_v4, m_v5;
};
CVecOwnerD g_OwnerD;

// 0x236570
class __declspec(novtable) CVecOwnerE : public CVecBase<0x578, 1> {
public:
    virtual ~CVecOwnerE() {}
    CUtlVectorRaw m_v0, m_v1, m_v2, m_v3, m_v4;
};
CVecOwnerE g_OwnerE;

