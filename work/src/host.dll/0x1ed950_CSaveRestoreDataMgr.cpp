// src: RTTI (.?AVCSaveRestoreDataMgr@@ in host.dll:0x1ed950, 157 B)
//      RTTI base (.?AVISaveRestoreDataMgr@@, vtable host.dll:0x33ea08)
//      imp tier0.dll!g_pMemAlloc
// Canonical Source 2 CSaveRestoreDataMgr scalar deleting dtor (size 0x30).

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

template <typename T>
struct CHostUtlMemory {
    T* m_pMemory;               // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    void Purge() {
        if ((m_nGrowSize & static_cast<int32_t>(0xC0000000u)) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CHostUtlMemory() { Purge(); }
};

template <typename T>
struct CHostUtlVector {
    int32_t m_Size;               // +0x00
    uint32_t m_nAlign04;          // +0x04
    CHostUtlMemory<T> m_Memory;   // +0x08

    ~CHostUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CHostUtlVector<int32_t>) == 0x18, "CHostUtlVector size");

class ISaveRestoreDataMgr {
public:
    virtual ~ISaveRestoreDataMgr() {}
};

class CSaveRestoreDataMgr : public ISaveRestoreDataMgr {
public:
    CHostUtlVector<int32_t> m_vec08; // +0x08
    uint8_t m_aTail20[0x10];         // +0x20..+0x30 // RULE-EXCEPTION: filler-member, opaque scalar tail

    CSaveRestoreDataMgr();
    ~CSaveRestoreDataMgr() override = default;
};
static_assert(offsetof(CSaveRestoreDataMgr, m_vec08) == 0x08, "m_vec08");
static_assert(sizeof(CSaveRestoreDataMgr) == 0x30, "CSaveRestoreDataMgr size");

// Emit implicit scalar deleting dtor (host.dll:0x1ed950, 157 B)
CSaveRestoreDataMgr::CSaveRestoreDataMgr() {}
