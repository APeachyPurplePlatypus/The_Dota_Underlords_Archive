// src: RTTI (.?AVCDAC_Item_Black_King_BarOLD@@ in server.dll:0x255a30, 296 B)
//      imp tier0.dll!g_pMemAlloc
// Canonical Source 2 CDAC_Item_Black_King_BarOLD scalar deleting dtor (size 0x5a8).

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_entities.h"

template <typename T>
struct CItemLevelUtlMemory {
    T* m_pMemory;              // +0x00
    int32_t m_nAllocationCount;// +0x08
    int32_t m_nGrowSize;       // +0x0c

    void Purge() {
        if ((m_nGrowSize & static_cast<int32_t>(0xC0000000u)) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CItemLevelUtlMemory() { Purge(); }
};

template <typename T>
struct CItemLevelUtlVector {
    int32_t m_Size;                    // +0x00
    uint32_t m_nAlign04;               // +0x04
    CItemLevelUtlMemory<T> m_Memory;   // +0x08

    ~CItemLevelUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CItemLevelUtlVector<int32_t>) == 0x18, "CItemLevelUtlVector size");

class CDAC_Item_Base {
public:
    virtual ~CDAC_Item_Base(); // src: server.dll:0x0b69f0 (CDAC_Item::~CDAC_Item)
    uint8_t m_Opaque08[0x570]; // +0x08..+0x578 // RULE-EXCEPTION: filler-member, opaque CDAC_Item prefix before level arrays (+0x578)
};
static_assert(sizeof(CDAC_Item_Base) == 0x578, "CDAC_Item_Base size");

class CDAC_Item_Black_King_BarOLD : public CDAC_Item_Base {
public:
    CItemLevelUtlVector<int32_t> m_vecSpecialA; // +0x578
    CItemLevelUtlVector<int32_t> m_vecSpecialB; // +0x590
    uint64_t m_nReserved5A8;                    // +0x5a8..+0x5b0

    CDAC_Item_Black_King_BarOLD();
    ~CDAC_Item_Black_King_BarOLD() override = default;
};
static_assert(offsetof(CDAC_Item_Black_King_BarOLD, m_vecSpecialA) == 0x578, "m_vecSpecialA");
static_assert(offsetof(CDAC_Item_Black_King_BarOLD, m_vecSpecialB) == 0x590, "m_vecSpecialB");
static_assert(sizeof(CDAC_Item_Black_King_BarOLD) == 0x5b0, "CDAC_Item_Black_King_BarOLD size");

// Emit implicit scalar deleting dtor (server.dll:0x255a30, 296 B)
CDAC_Item_Black_King_BarOLD::CDAC_Item_Black_King_BarOLD() {}
