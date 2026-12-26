// src: RTTI (.?AVCColorCorrectionMgr@@ in client.dll:0x837ee0, 157 B)
//      RTTI base (.?AVIGameSystem@@, vtable client.dll:0xd08e00)
//      imp tier0.dll!g_pMemAlloc
// Canonical Source 2 CColorCorrectionMgr scalar deleting dtor (size 0x38).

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
struct CClientUtlMemory {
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

    ~CClientUtlMemory() { Purge(); }
};

template <typename T>
struct CClientUtlVector {
    int32_t m_Size;               // +0x00
    uint32_t m_nAlign04;          // +0x04
    CClientUtlMemory<T> m_Memory; // +0x08

    ~CClientUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CClientUtlVector<int32_t>) == 0x18, "CClientUtlVector size");

class IGameSystem {
public:
    virtual ~IGameSystem() {}
};

class CColorCorrectionMgr : public IGameSystem {
public:
    uint8_t m_aFields08[0x18];        // +0x08..+0x20 // RULE-EXCEPTION: filler-member, opaque scalar fields before vector (+0x20)
    CClientUtlVector<int32_t> m_vec20;// +0x20

    CColorCorrectionMgr();
    ~CColorCorrectionMgr() override = default;
};
static_assert(offsetof(CColorCorrectionMgr, m_vec20) == 0x20, "m_vec20");
static_assert(sizeof(CColorCorrectionMgr) == 0x38, "CColorCorrectionMgr size");

// Emit implicit scalar deleting dtor (client.dll:0x837ee0, 157 B)
CColorCorrectionMgr::CColorCorrectionMgr() {}
