// src: guess - dispatch table entry by 1-based uint8 slot index using global default target (client.dll:0xaef020, server.dll:0xba00f0)
#include <stdint.h>

struct DispatchVec3 {
    float x;
    float y;
    float z;
};

struct DispatchSubInfo {
    void* m_Slots[4];
    uint32_t m_VecA[9];
    uint8_t m_VecB[63];
    uint8_t m_nKind;
    uint8_t m_nFlag;
};

struct DispatchTag {
    uint32_t m_Id;
    uint32_t m_Flags;
    uint32_t m_Mask;
    uint32_t m_Epoch;
    uint32_t m_Seq;
};

struct DispatchSlot {
    uint64_t m_nReserved;
    DispatchSubInfo* m_pSub;
    DispatchVec3 m_Pos;
    DispatchTag m_Tag;
};

static_assert(sizeof(DispatchSlot) == 0x30, "DispatchSlot size");

extern void Dispatch_ReleaseObj(void* pObj); // src: client.dll:0xadc700, server.dll:0xb8e9b0
extern uint8_t g_DefaultDispatchTarget; // src: client.dll:0x104a820, server.dll:0x1134bb0
extern void Dispatch_Helper(
    int nKind,
    const DispatchVec3* pPos,
    const DispatchTag* pTag,
    const uint32_t* pVecA,
    const uint8_t* pVecB,
    void* pArg2,
    void* pDefaultTarget,
    void* pArg3,
    uint8_t nFlag); // src: client.dll:0xaee710, server.dll:0xb9f7e0

struct DispatchOwner {
    void* m_pSlots[0x2b8 / 8];
    DispatchSlot* m_pTable;

    // src: guess - validate 1-based slot index and forward to DispatchHelper with global default target
    bool DispatchSlotB(uint8_t nSlot, void* pArg2, void* pArg3) {
        if (nSlot == 0) {
            Dispatch_ReleaseObj(pArg3);
            return false;
        }
        DispatchSlot* pEntry = &m_pTable[nSlot - 1];
        DispatchSubInfo* pSub = pEntry->m_pSub;
        Dispatch_Helper(
            pSub->m_nKind,
            &pEntry->m_Pos,
            &pEntry->m_Tag,
            pSub->m_VecA,
            pSub->m_VecB,
            pArg2,
            &g_DefaultDispatchTarget,
            pArg3,
            pSub->m_nFlag);
        return true;
    }
};

bool DispatchOwner_DispatchSlotB(DispatchOwner* pOwner, uint8_t nSlot, void* pArg2, void* pArg3) {
    return pOwner->DispatchSlotB(nSlot, pArg2, pArg3);
}