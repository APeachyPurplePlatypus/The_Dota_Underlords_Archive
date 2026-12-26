// src: guess - invoke dispatcher vfn+0xa0 with 2-element variant array (server.dll:0xb3a610, 206 B, 2-DLL twin)
#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void* Slot00() = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void* Slot02() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void* Slot04() = 0;
    virtual void Free(void* pMem) = 0; // +0x28
};

extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc; // src: imp:tier0.dll!g_pMemAlloc

struct VariantSlot_t {
    void* m_pData;      // +0x00
    uint16_t m_nType;   // +0x08
    uint16_t m_nFlags;  // +0x0a
    uint32_t m_nPad;    // +0x0c

    VariantSlot_t() : m_pData(nullptr), m_nType(0x1f), m_nFlags(0) {}
    VariantSlot_t(void* pData) : m_pData(pData), m_nType(0x1f), m_nFlags(0) {}
    ~VariantSlot_t() {
        if (m_nFlags & 1) {
            g_pMemAlloc->Free(m_pData);
            m_nFlags &= ~1;
        }
        m_pData = nullptr;
        m_nType = 0;
    }
};
static_assert(sizeof(VariantSlot_t) == 0x10, "VariantSlot_t size");

class IDispatchTarget {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot0a() = 0;
    virtual void Slot0b() = 0;
    virtual void Slot0c() = 0;
    virtual void Slot0d() = 0;
    virtual void Slot0e() = 0;
    virtual void Slot0f() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual int Dispatch(void* pCtx, const VariantSlot_t* pArgs, int nArgs, void* pArg4, void* pArg5, bool bFlag) = 0; // +0xa0
};

extern IDispatchTarget* g_pDispatchTarget; // src: server.dll:0x125e668

int DispatchPair(void** pOwner, void* pCtx, void* pArg4, void* pArg0, void* pArg1) {
    VariantSlot_t args[2];
    args[0].m_pData = pArg0;
    args[0].m_nType = 0x1f;
    args[1].m_pData = pArg1;
    args[1].m_nType = 0x1f;
    return g_pDispatchTarget->Dispatch(pCtx, args, 2, pArg4, *pOwner, true);
}

