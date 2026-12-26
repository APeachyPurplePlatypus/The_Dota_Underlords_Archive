// src: RTTI (.?AVCDAC_Modifier_Beastmaster_WildAxes@@ in server.dll:0x1f8b60, 206 B)
//      imp tier0.dll!g_pMemAlloc
//      server.dll:0x2a2b70 (CDAC_Modifier::~CDAC_Modifier)
// Canonical Source 2 CDAC_Modifier_Beastmaster_WildAxes scalar deleting dtor (size 0x8d0).

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_entities.h"

template <typename T>
struct CModifierUtlMemory {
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

    ~CModifierUtlMemory() { Purge(); }
};

template <typename T>
struct CModifierUtlVector {
    int32_t m_Size;                // +0x00
    uint32_t m_nAlign04;           // +0x04
    CModifierUtlMemory<T> m_Memory;// +0x08

    ~CModifierUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CModifierUtlVector<int32_t>) == 0x18, "CModifierUtlVector size");

class CDAC_Modifier_DtorBase {
public:
    virtual ~CDAC_Modifier_DtorBase(); // src: server.dll:0x2a2b70 (CDAC_Modifier::~CDAC_Modifier)
    uint8_t m_Opaque08[0x838]; // +0x08..+0x840 // RULE-EXCEPTION: filler-member, opaque CDAC_Modifier fields
};
static_assert(sizeof(CDAC_Modifier_DtorBase) == 0x840, "CDAC_Modifier_DtorBase size");

class CDAC_Modifier_Beastmaster_WildAxes : public CDAC_Modifier_DtorBase {
public:
    uint8_t m_Opaque840[0x48];                  // +0x840..+0x888 // RULE-EXCEPTION: filler-member, opaque modifier state before vectors (+0x888)
    CModifierUtlVector<int32_t> m_vecHitLists[2]; // +0x888..+0x8b8
    uint8_t m_Opaque8B8[0x18];                  // +0x8b8..+0x8d0 // RULE-EXCEPTION: filler-member, opaque modifier tail before 0x8d0

    CDAC_Modifier_Beastmaster_WildAxes();
    ~CDAC_Modifier_Beastmaster_WildAxes() override = default;
};
static_assert(offsetof(CDAC_Modifier_Beastmaster_WildAxes, m_vecHitLists) == 0x888, "m_vecHitLists");
static_assert(sizeof(CDAC_Modifier_Beastmaster_WildAxes) == 0x8d0, "CDAC_Modifier_Beastmaster_WildAxes size");

// Emit implicit scalar deleting dtor (server.dll:0x1f8b60, 206 B)
CDAC_Modifier_Beastmaster_WildAxes::CDAC_Modifier_Beastmaster_WildAxes() {}
