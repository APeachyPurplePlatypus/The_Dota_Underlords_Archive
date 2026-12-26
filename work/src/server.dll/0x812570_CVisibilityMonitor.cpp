// src: RTTI (.?AVCVisibilityMonitor@@ in server.dll:0x812570, 157 B)
//      RTTI base (.?AVIGameSystem@@, vtable server.dll:0xc8c950)
//      imp tier0.dll!g_pMemAlloc
// Canonical Source 2 CVisibilityMonitor scalar deleting dtor (size 0x48).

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
struct CServerUtlMemory {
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

    ~CServerUtlMemory() { Purge(); }
};

template <typename T>
struct CServerUtlVector {
    int32_t m_Size;                // +0x00
    uint32_t m_nAlign04;           // +0x04
    CServerUtlMemory<T> m_Memory;  // +0x08

    ~CServerUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CServerUtlVector<int32_t>) == 0x18, "CServerUtlVector size");

class IGameSystem {
public:
    virtual ~IGameSystem() {}
};

class CVisibilityMonitor : public IGameSystem {
public:
    uint8_t m_aHead08[0x10];           // +0x08..+0x18 // RULE-EXCEPTION: filler-member, opaque scalar prefix
    CServerUtlVector<int32_t> m_vec18; // +0x18
    uint8_t m_aTail30[0x18];           // +0x30..+0x48 // RULE-EXCEPTION: filler-member, opaque scalar tail

    CVisibilityMonitor();
    ~CVisibilityMonitor() override = default;
};
static_assert(offsetof(CVisibilityMonitor, m_vec18) == 0x18, "m_vec18");
static_assert(sizeof(CVisibilityMonitor) == 0x48, "CVisibilityMonitor size");

// Emit implicit scalar deleting dtor (server.dll:0x812570, 157 B)
CVisibilityMonitor::CVisibilityMonitor() {}
