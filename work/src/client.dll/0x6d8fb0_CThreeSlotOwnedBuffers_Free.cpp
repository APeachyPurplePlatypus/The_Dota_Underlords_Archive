// src: guess - frees up to three owned heap buffers tracked by bitfield flags (client.dll:0x6d8fb0, 122 B; imp:tier0.dll!g_pMemAlloc)
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void Free(void* pMem); // +0x28
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;

struct CThreeSlotOwnedBuffers {
    void* m_pBuf0;         // +0x00
    void* m_pBuf1;         // +0x08
    void* m_pBuf2;         // +0x10
    uint8_t m_bBit0 : 1;   // +0x18 bit 0
    uint8_t m_bOwns0 : 1;  // +0x18 bit 1
    uint8_t m_bBit2 : 1;   // +0x18 bit 2
    uint8_t m_bOwns1 : 1;  // +0x18 bit 3
    uint8_t m_bBit4 : 1;   // +0x18 bit 4
    uint8_t m_bOwns2 : 1;  // +0x18 bit 5
    uint8_t m_bDirty : 1;  // +0x18 bit 6
    uint8_t m_bBit7 : 1;   // +0x18 bit 7

    // src: guess - frees owned slot buffers and marks state dirty (client.dll:0x6d8fb0, 122 B)
    void FreeOwnedBuffers();
};
static_assert(sizeof(CThreeSlotOwnedBuffers) == 0x20, "CThreeSlotOwnedBuffers size");

// client.dll:0x6d8fb0 (122 B)
void CThreeSlotOwnedBuffers::FreeOwnedBuffers() {
    if (m_bOwns0) {
        g_pMemAlloc->Free(m_pBuf0);
    }
    if (m_bOwns1) {
        g_pMemAlloc->Free(m_pBuf1);
    }
    if (m_bOwns2) {
        g_pMemAlloc->Free(m_pBuf2);
    }
    m_pBuf0 = nullptr;
    m_pBuf1 = nullptr;
    m_pBuf2 = nullptr;
    m_bBit0 = 0;
    m_bOwns0 = 0;
    m_bBit2 = 0;
    m_bOwns1 = 0;
    m_bBit4 = 0;
    m_bOwns2 = 0;
    m_bDirty = 1;
}
