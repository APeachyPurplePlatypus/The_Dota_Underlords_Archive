// src: RTTI (.?AVCMarkupManager@@ in server.dll:0x88d080, 166 B)
//      RTTI base (.?AVIGameSystem@@, vtable server.dll:0xc8c950)
//      imp tier0.dll!g_pMemAlloc
//      server.dll:0x88d130 (subobject dtor at +0x18)
// Canonical Source 2 CMarkupManager scalar deleting dtor (size 0x80).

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

struct CMarkupManagerSub18 {
    uint8_t m_aData[0x48]; // +0x00..+0x48 // RULE-EXCEPTION: filler-member, opaque subobject destroyed at 0x88d130
    ~CMarkupManagerSub18(); // src: server.dll:0x88d130
};
static_assert(sizeof(CMarkupManagerSub18) == 0x48, "CMarkupManagerSub18 size");

class IGameSystem {
public:
    virtual ~IGameSystem() {}
};

class CMarkupManager : public IGameSystem {
public:
    uint8_t m_aHead08[0x10];           // +0x08..+0x18 // RULE-EXCEPTION: filler-member, opaque scalar prefix
    CMarkupManagerSub18 m_Sub18;       // +0x18
    CServerUtlVector<int32_t> m_vec60; // +0x60
    uint8_t m_aTail78[0x08];           // +0x78..+0x80 // RULE-EXCEPTION: filler-member, opaque scalar tail

    CMarkupManager();
    ~CMarkupManager() override = default;
};
static_assert(offsetof(CMarkupManager, m_Sub18) == 0x18, "m_Sub18");
static_assert(offsetof(CMarkupManager, m_vec60) == 0x60, "m_vec60");
static_assert(sizeof(CMarkupManager) == 0x80, "CMarkupManager size");

// Emit implicit scalar deleting dtor (server.dll:0x88d080, 166 B)
CMarkupManager::CMarkupManager() {}
