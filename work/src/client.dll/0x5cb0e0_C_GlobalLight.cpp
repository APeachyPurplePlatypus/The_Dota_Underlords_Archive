// src: RTTI (.?AVC_GlobalLight@@ in client.dll:0x5cb0e0, 212 B)
//      imp tier0.dll!g_pMemAlloc
//      client.dll:0x7c4ba0 (base dtor), 0x1f0dc0 (subobject +0x4d8)
// Canonical Source 2 C_GlobalLight scalar deleting dtor (size 0xa58).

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

struct CGlobalLightSub4D8 {
    uint8_t m_aData[0x560]; // RULE-EXCEPTION: filler-member, opaque subobject dtor at client.dll:0x1f0dc0
    ~CGlobalLightSub4D8(); // src: client.dll:0x1f0dc0
};

class C_GlobalLightBase {
public:
    virtual ~C_GlobalLightBase(); // src: client.dll:0x7c4ba0
    uint8_t m_aBase[0x4d0]; // +0x08..+0x4d8 // RULE-EXCEPTION: filler-member, opaque base entity prefix before +0x4d8
};
static_assert(sizeof(C_GlobalLightBase) == 0x4d8, "C_GlobalLightBase size");

struct CGlobalLightUtlString {
    const char* m_pString; // +0x00

    ~CGlobalLightUtlString() {
        if (m_pString) {
            Purge();
        }
    }
    void Purge(); // src: client.dll:0xaf4d00
};

class C_GlobalLight : public C_GlobalLightBase {
public:
    CGlobalLightSub4D8 m_Sub4D8;          // +0x4d8
    CClientUtlVector<int32_t> m_vecA38;   // +0xa38
    CGlobalLightUtlString m_strA50;       // +0xa50

    C_GlobalLight();
    ~C_GlobalLight() override = default;
};
static_assert(offsetof(C_GlobalLight, m_Sub4D8) == 0x4d8, "m_Sub4D8");
static_assert(offsetof(C_GlobalLight, m_vecA38) == 0xa38, "m_vecA38");
static_assert(sizeof(C_GlobalLight) == 0xa58, "C_GlobalLight size");

// Emit implicit scalar deleting dtor (client.dll:0x5cb0e0, 212 B)
C_GlobalLight::C_GlobalLight() {}
