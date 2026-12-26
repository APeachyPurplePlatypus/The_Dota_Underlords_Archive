// src: RTTI (.?AVC_AI_BaseNPC@@ in client.dll:0x7bee30, 296 B)
//      imp tier0.dll!g_pMemAlloc
//      client.dll:0x7c0a90 (base dtor)
// Canonical Source 2 C_AI_BaseNPC scalar deleting dtor (size 0xc10).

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
    int32_t m_Size;                  // +0x00
    uint32_t m_nAlign04;             // +0x04
    CClientUtlMemory<T> m_Memory;    // +0x08

    ~CClientUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CClientUtlVector<int32_t>) == 0x18, "CClientUtlVector size");

class C_AI_BaseNPCBase {
public:
    virtual ~C_AI_BaseNPCBase(); // src: client.dll:0x7c0a90
    uint8_t m_aBase[0xba8]; // +0x08..+0xbb0 // RULE-EXCEPTION: filler-member, opaque base entity prefix before +0xbb0
};
static_assert(sizeof(C_AI_BaseNPCBase) == 0xbb0, "C_AI_BaseNPCBase size");

class C_AI_BaseNPC : public C_AI_BaseNPCBase {
public:
    CClientUtlVector<int32_t> m_vecBB0;   // +0xbb0
    CClientUtlVector<int32_t> m_vecBC8;   // +0xbc8
    uint8_t m_aTailBE0[0x30];             // +0xbe0..+0xc10 // RULE-EXCEPTION: filler-member, opaque scalar tail

    C_AI_BaseNPC();
    ~C_AI_BaseNPC() override = default;
};
static_assert(offsetof(C_AI_BaseNPC, m_vecBB0) == 0xbb0, "m_vecBB0");
static_assert(offsetof(C_AI_BaseNPC, m_vecBC8) == 0xbc8, "m_vecBC8");
static_assert(sizeof(C_AI_BaseNPC) == 0xc10, "C_AI_BaseNPC size");

// Emit implicit scalar deleting dtor (client.dll:0x7bee30, 296 B)
C_AI_BaseNPC::C_AI_BaseNPC() {}
