// src: RTTI (.?AVCNavGeneratorAAQuad@@ in server.dll:0x9ddd10, 191 B)
//      server.dll:0xa0af40 (base dtor)
// Canonical Source 2 CNavGeneratorAAQuad scalar deleting dtor (size 0xc0).

#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void* pMem) = 0; // +0x28
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc; // src: imp:tier0.dll!g_pMemAlloc

struct NavQuadEntry {
    int32_t m_nIndex;      // +0x00
    uint8_t m_aData[0x28]; // +0x04..+0x2c // RULE-EXCEPTION: filler-member, opaque nav quad entry fields

    ~NavQuadEntry() {
        if (m_nIndex >= 0) {
            m_nIndex = static_cast<int32_t>(0x80000000u);
        }
    }
};
static_assert(sizeof(NavQuadEntry) == 0x2c, "NavQuadEntry size");

struct NavQuadVector {
    NavQuadEntry* m_pMemory; // +0x00 (+0xa0)
    int32_t m_nAllocCount;   // +0x08 (+0xa8)
    int32_t m_nGrowSize;     // +0x0c (+0xac)
    int32_t m_nSize;         // +0x10 (+0xb0)
    int32_t m_nPad;          // +0x14 (+0xb4)

    ~NavQuadVector() {
        if (m_nSize != 0) {
            int32_t nRemaining = m_nSize;
            NavQuadEntry* pBase = m_pMemory;
            for (int32_t i = m_nAllocCount - 1; i >= 0; --i) {
                if (pBase[i].m_nIndex >= 0) {
                    pBase[i].m_nIndex = static_cast<int32_t>(0x80000000u);
                    if (--nRemaining == 0) {
                        break;
                    }
                }
            }
            m_nSize = 0;
        }
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocCount = 0;
        }
    }
};

class CNavGeneratorBase {
public:
    virtual ~CNavGeneratorBase(); // src: server.dll:0xa0af40
    uint8_t m_aBase[0x98]; // +0x08..+0xa0 // RULE-EXCEPTION: filler-member, opaque nav base fields
};

class CNavGeneratorAAQuad : public CNavGeneratorBase {
public:
    NavQuadVector m_Quads; // +0xa0
    uint8_t m_aTail[0x08]; // +0xb8..+0xc0 // RULE-EXCEPTION: filler-member, opaque scalar tail

    CNavGeneratorAAQuad();
};
static_assert(offsetof(CNavGeneratorAAQuad, m_Quads) == 0xa0, "m_Quads");
static_assert(sizeof(CNavGeneratorAAQuad) == 0xc0, "CNavGeneratorAAQuad size");

// Emit implicit scalar deleting dtor (server.dll:0x9ddd10, 191 B)
CNavGeneratorAAQuad::CNavGeneratorAAQuad() {}
