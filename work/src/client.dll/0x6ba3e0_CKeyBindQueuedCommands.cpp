// src: RTTI (.?AVCKeyBindQueuedCommands@@ in client.dll:0x6ba3e0, 195 B)
//      RTTI base (.?AVIGameSystem@@, vtable client.dll:0xd08e00)
//      imp tier0.dll!g_pMemAlloc, client.dll:0xaf4d00 (CUtlString::Purge)
// Canonical Source 2 CKeyBindQueuedCommands scalar deleting dtor (size 0x38).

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

struct CClientUtlString {
    const char* m_pString; // +0x00

    ~CClientUtlString() {
        if (m_pString) {
            Purge();
        }
    }
    void Purge(); // src: client.dll:0xaf4d00
};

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
        for (int32_t i = m_Size - 1; i >= 0; --i) {
            m_Memory.m_pMemory[i].~T();
        }
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CClientUtlVector<CClientUtlString>) == 0x18, "CClientUtlVector size");

class IGameSystem {
public:
    virtual ~IGameSystem() {}
};

class CKeyBindQueuedCommands : public IGameSystem {
public:
    uint8_t m_aFields08[0x10];                  // +0x08..+0x18 // RULE-EXCEPTION: filler-member, opaque scalar fields before vector (+0x18)
    CClientUtlVector<CClientUtlString> m_vec18; // +0x18
    uint64_t m_nTail30;                         // +0x30

    CKeyBindQueuedCommands();
    ~CKeyBindQueuedCommands() override = default;
};
static_assert(offsetof(CKeyBindQueuedCommands, m_vec18) == 0x18, "m_vec18");
static_assert(sizeof(CKeyBindQueuedCommands) == 0x38, "CKeyBindQueuedCommands size");

// Emit implicit scalar deleting dtor (client.dll:0x6ba3e0, 195 B)
CKeyBindQueuedCommands::CKeyBindQueuedCommands() {}
