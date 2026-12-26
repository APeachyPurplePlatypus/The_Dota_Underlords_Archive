// src: RTTI (.?AVCPhysMagnet@@ in server.dll:0x8d5890, 313 B)
//      imp tier0.dll!g_pMemAlloc
//      server.dll:0x430b80 (CBaseAnimatingOverlay::~CBaseAnimatingOverlay)
// Canonical Source 2 CPhysMagnet scalar deleting dtor (size 0x820).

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

struct CEntityIOVariant {
    void* m_pHeapBuf;       // +0x00
    uint16_t m_nFieldType;  // +0x08
    uint16_t m_nFlags;      // +0x0a (bit 0 = heap allocated)
    uint32_t m_nPad0c;      // +0x0c

    ~CEntityIOVariant() {
        if (m_nFlags & 1u) {
            g_pMemAlloc->Free(m_pHeapBuf);
            m_nFlags &= static_cast<uint16_t>(~1u);
        }
        m_pHeapBuf = nullptr;
        m_nFieldType = 0;
    }
};
static_assert(sizeof(CEntityIOVariant) == 0x10, "CEntityIOVariant size");

class CBaseAnimatingOverlay {
public:
    virtual ~CBaseAnimatingOverlay(); // src: server.dll:0x430b80
    uint8_t m_aBase[0x7b0]; // +0x08..+0x7b8 // RULE-EXCEPTION: filler-member, opaque CBaseAnimatingOverlay prefix
};

class CPhysMagnet : public CBaseAnimatingOverlay {
public:
    CEntityIOVariant m_Var7b8;          // +0x7b8
    uint8_t m_aMid7c8[0x18];            // +0x7c8..+0x7e0 // RULE-EXCEPTION: filler-member, opaque scalar fields
    CEntityIOVariant m_Var7e0;          // +0x7e0
    uint8_t m_aMid7f0[0x10];            // +0x7f0..+0x800 // RULE-EXCEPTION: filler-member, opaque scalar fields
    CServerUtlVector<int32_t> m_vec800; // +0x800
    uint8_t m_aTail818[0x18];           // +0x818..+0x830 // RULE-EXCEPTION: filler-member, opaque scalar tail

    CPhysMagnet();
    ~CPhysMagnet() override {}
};
static_assert(offsetof(CPhysMagnet, m_Var7b8) == 0x7b8, "m_Var7b8");
static_assert(offsetof(CPhysMagnet, m_Var7e0) == 0x7e0, "m_Var7e0");
static_assert(offsetof(CPhysMagnet, m_vec800) == 0x800, "m_vec800");
static_assert(sizeof(CPhysMagnet) == 0x830, "CPhysMagnet size");

// Emit scalar deleting dtor (server.dll:0x8d5890, 313 B)
CPhysMagnet::CPhysMagnet() {}
