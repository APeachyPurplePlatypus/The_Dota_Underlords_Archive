// src: RTTI (.?AVC_SceneEntity@@ in client.dll:0x803cf0, 296 B)
//      imp tier0.dll!g_pMemAlloc
//      client.dll:0x7c4ba0 (base dtor)
// Canonical Source 2 C_SceneEntity scalar deleting dtor (size 0x538).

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

class C_SceneEntityBase {
public:
    virtual ~C_SceneEntityBase(); // src: client.dll:0x7c4ba0
    uint8_t m_aBase[0x4e8]; // +0x08..+0x4f0 // RULE-EXCEPTION: filler-member, opaque base entity prefix before +0x4f0
};
static_assert(sizeof(C_SceneEntityBase) == 0x4f0, "C_SceneEntityBase size");

class C_SceneEntity : public C_SceneEntityBase {
public:
    CClientUtlVector<int32_t> m_vec4F0;   // +0x4f0
    uint8_t m_aMid508[0x10];              // +0x508..+0x518 // RULE-EXCEPTION: filler-member, opaque scalar fields
    CClientUtlVector<int32_t> m_vec518;   // +0x518
    uint8_t m_aTail530[0x08];             // +0x530..+0x538 // RULE-EXCEPTION: filler-member, opaque scalar tail

    C_SceneEntity();
    ~C_SceneEntity() override = default;
};
static_assert(offsetof(C_SceneEntity, m_vec4F0) == 0x4f0, "m_vec4F0");
static_assert(offsetof(C_SceneEntity, m_vec518) == 0x518, "m_vec518");
static_assert(sizeof(C_SceneEntity) == 0x538, "C_SceneEntity size");

// Emit implicit scalar deleting dtor (client.dll:0x803cf0, 296 B)
C_SceneEntity::C_SceneEntity() {}
