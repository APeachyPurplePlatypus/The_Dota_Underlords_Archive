// src: RTTI (.?AVCDAC_Item_AnessixsGift@@ in server.dll:0x354990, 239 B)
//      imp tier0.dll!g_pMemAlloc
//      server.dll:0xbdd1b0 (CUtlString::Purge), server.dll:0x0b69f0 (CDAC_Item::~CDAC_Item)
// Canonical Source 2 CDAC_Item_AnessixsGift scalar deleting dtor (size 0x590).

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_entities.h"

struct CAnessixUtlString {
    const char* m_pString; // +0x00

    ~CAnessixUtlString() {
        if (m_pString) {
            Purge();
        }
    }
    void Purge(); // src: server.dll:0xbdd1b0
};
static_assert(sizeof(CAnessixUtlString) == 8, "CAnessixUtlString size");

template <typename T>
struct CItemUtlMemory {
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

    ~CItemUtlMemory() { Purge(); }
};

template <typename T>
struct CItemUtlVector {
    int32_t m_Size;            // +0x00
    uint32_t m_nAlign04;       // +0x04
    CItemUtlMemory<T> m_Memory;// +0x08

    ~CItemUtlVector() {
        for (int32_t i = m_Size - 1; i >= 0; --i) {
            m_Memory.m_pMemory[i].~T();
        }
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CItemUtlVector<CAnessixUtlString>) == 0x18, "CItemUtlVector size");

class CDAC_Item_Base {
public:
    virtual ~CDAC_Item_Base(); // src: server.dll:0x0b69f0 (CDAC_Item::~CDAC_Item)
    uint8_t m_Opaque08[0x570]; // +0x08..+0x578 // RULE-EXCEPTION: filler-member, opaque CDAC_Item prefix before m_vecKeywords (+0x578)
};
static_assert(sizeof(CDAC_Item_Base) == 0x578, "CDAC_Item_Base size");

class CDAC_Item_AnessixsGift : public CDAC_Item_Base {
public:
    CItemUtlVector<CAnessixUtlString> m_vecKeywords; // +0x578

    CDAC_Item_AnessixsGift();
    ~CDAC_Item_AnessixsGift() override = default;
};
static_assert(offsetof(CDAC_Item_AnessixsGift, m_vecKeywords) == 0x578, "m_vecKeywords");
static_assert(sizeof(CDAC_Item_AnessixsGift) == 0x590, "CDAC_Item_AnessixsGift size");

// Emit implicit scalar deleting dtor (server.dll:0x354990, 239 B)
CDAC_Item_AnessixsGift::CDAC_Item_AnessixsGift() {}
