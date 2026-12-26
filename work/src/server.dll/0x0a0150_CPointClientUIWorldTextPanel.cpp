// src: RTTI (.?AVCPointClientUIWorldTextPanel@@ in server.dll:0x0a0150, 192 B)
//      RTTI base (.?AVCPointClientUIWorldPanel@@, vtable server.dll:0xc8f218)
//      imp tier0.dll!g_pMemAlloc
//      server.dll:0x09cbe0 (base entity dtor)
// Canonical Source 2 CPointClientUIWorldTextPanel scalar deleting dtor (size 0xa40).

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

class CPointClientUIWorldPanelBase {
public:
    virtual ~CPointClientUIWorldPanelBase(); // src: server.dll:0x09cbe0
    uint8_t m_aBase[0x810]; // +0x08..+0x818 // RULE-EXCEPTION: filler-member, opaque base entity prefix
};
static_assert(sizeof(CPointClientUIWorldPanelBase) == 0x818, "CPointClientUIWorldPanelBase size");

class CPointClientUIWorldPanel : public CPointClientUIWorldPanelBase {
public:
    CServerUtlVector<int32_t> m_vec818; // +0x818
    uint8_t m_aTail830[0x10];           // +0x830..+0x840 // RULE-EXCEPTION: filler-member, opaque scalar tail

    ~CPointClientUIWorldPanel() override {}
};
static_assert(offsetof(CPointClientUIWorldPanel, m_vec818) == 0x818, "m_vec818");
static_assert(sizeof(CPointClientUIWorldPanel) == 0x840, "CPointClientUIWorldPanel size");

class CPointClientUIWorldTextPanel : public CPointClientUIWorldPanel {
public:
    uint8_t m_aTextTail[0x200]; // +0x840..+0xa40 // RULE-EXCEPTION: filler-member, opaque scalar tail

    CPointClientUIWorldTextPanel();
    ~CPointClientUIWorldTextPanel() override = default;
};
static_assert(sizeof(CPointClientUIWorldTextPanel) == 0xa40, "CPointClientUIWorldTextPanel size");

// Emit implicit scalar deleting dtor (server.dll:0x0a0150, 192 B)
CPointClientUIWorldTextPanel::CPointClientUIWorldTextPanel() {}
