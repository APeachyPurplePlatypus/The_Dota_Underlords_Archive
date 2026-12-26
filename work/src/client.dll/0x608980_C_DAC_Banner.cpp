// src: RTTI (.?AVC_DAC_Banner@@ in client.dll:0x608980, 320 B)
//      imp tier0.dll!g_pMemAlloc
//      client.dll:0x6e3b30 (base dtor), 0x60d6f0 (subobject +0xc58), 0x077a80 (subobject +0xb28)
// Canonical Source 2 C_DAC_Banner scalar deleting dtor (size 0xcb0).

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

struct CBannerSubB28 {
    uint8_t m_aData[0x130]; // RULE-EXCEPTION: filler-member, opaque subobject dtor at client.dll:0x077a80
    ~CBannerSubB28(); // src: client.dll:0x077a80
};

struct CBannerSubC58 {
    uint8_t m_aData[0x28]; // RULE-EXCEPTION: filler-member, opaque subobject dtor at client.dll:0x60d6f0
    ~CBannerSubC58(); // src: client.dll:0x60d6f0
};

class C_DAC_BannerBase {
public:
    virtual ~C_DAC_BannerBase(); // src: client.dll:0x6e3b30
    uint8_t m_aBase[0xb20]; // +0x08..+0xb28 // RULE-EXCEPTION: filler-member, opaque base entity prefix before +0xb28
};
static_assert(sizeof(C_DAC_BannerBase) == 0xb28, "C_DAC_BannerBase size");

class C_DAC_Banner : public C_DAC_BannerBase {
public:
    CBannerSubB28 m_SubB28;               // +0xb28
    CBannerSubC58 m_SubC58;               // +0xc58
    CClientUtlVector<int32_t> m_vecC80;   // +0xc80
    CClientUtlVector<int32_t> m_vecC98;   // +0xc98

    C_DAC_Banner();
    ~C_DAC_Banner() override = default;
};
static_assert(offsetof(C_DAC_Banner, m_SubB28) == 0xb28, "m_SubB28");
static_assert(offsetof(C_DAC_Banner, m_SubC58) == 0xc58, "m_SubC58");
static_assert(offsetof(C_DAC_Banner, m_vecC80) == 0xc80, "m_vecC80");
static_assert(offsetof(C_DAC_Banner, m_vecC98) == 0xc98, "m_vecC98");
static_assert(sizeof(C_DAC_Banner) == 0xcb0, "C_DAC_Banner size");

// Emit implicit scalar deleting dtor (client.dll:0x608980, 320 B)
C_DAC_Banner::C_DAC_Banner() {}
