// src: guess - zero-initialize cache table buffer and six slot entries (client.dll:0x823a30)
// Canonical recipe: game (MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include)

#include <stddef.h>
#include <stdint.h>
#include <string.h>

struct ResetSlotEntry {
    int32_t m_nCount;   // +0x00
    uint32_t m_nPad;    // +0x04
    void* m_pData;      // +0x08
};

struct ResetTableBlock {
    uint8_t m_Buffer[0x1000];  // +0x0000
    uint8_t m_Gap1000[0x00f0]; // +0x1000..+0x10f0 // RULE-EXCEPTION: filler-member, opaque block gap
    ResetSlotEntry m_SlotA;    // +0x10f0
    uint8_t m_Gap1100[0x03c0]; // +0x1100..+0x14c0 // RULE-EXCEPTION: filler-member, opaque block gap
    ResetSlotEntry m_SlotB;    // +0x14c0
    uint8_t m_Gap14d0[0x0fa0]; // +0x14d0..+0x2470 // RULE-EXCEPTION: filler-member, opaque block gap
    ResetSlotEntry m_SlotC;    // +0x2470
    uint8_t m_Gap2480[0x00f0]; // +0x2480..+0x2570 // RULE-EXCEPTION: filler-member, opaque block gap
    ResetSlotEntry m_SlotD;    // +0x2570
    uint8_t m_Gap2580[0x03c0]; // +0x2580..+0x2940 // RULE-EXCEPTION: filler-member, opaque block gap
    ResetSlotEntry m_SlotE;    // +0x2940
    uint8_t m_Gap2950[0x0fa0]; // +0x2950..+0x38f0 // RULE-EXCEPTION: filler-member, opaque block gap
    ResetSlotEntry m_SlotF;    // +0x38f0
};
static_assert(offsetof(ResetTableBlock, m_SlotA) == 0x10f0, "m_SlotA offset");
static_assert(offsetof(ResetTableBlock, m_SlotB) == 0x14c0, "m_SlotB offset");
static_assert(offsetof(ResetTableBlock, m_SlotC) == 0x2470, "m_SlotC offset");
static_assert(offsetof(ResetTableBlock, m_SlotD) == 0x2570, "m_SlotD offset");
static_assert(offsetof(ResetTableBlock, m_SlotE) == 0x2940, "m_SlotE offset");
static_assert(offsetof(ResetTableBlock, m_SlotF) == 0x38f0, "m_SlotF offset");

class CResetTableOwner {
public:
    uint8_t m_Header[0x2a8]; // +0x000..+0x2a8 // RULE-EXCEPTION: filler-member, opaque owner header
    ResetTableBlock* m_pBlock; // +0x2a8

    void ResetBlock();
};

void CResetTableOwner::ResetBlock() {
    ResetTableBlock* pBlock = m_pBlock;
    if (pBlock) {
        memset(pBlock->m_Buffer, 0, sizeof(pBlock->m_Buffer));
        pBlock->m_SlotA.m_nCount = 0;
        pBlock->m_SlotA.m_pData = nullptr;
        pBlock->m_SlotB.m_nCount = 0;
        pBlock->m_SlotB.m_pData = nullptr;
        pBlock->m_SlotC.m_nCount = 0;
        pBlock->m_SlotC.m_pData = nullptr;
        pBlock->m_SlotD.m_nCount = 0;
        pBlock->m_SlotD.m_pData = nullptr;
        pBlock->m_SlotE.m_nCount = 0;
        pBlock->m_SlotE.m_pData = nullptr;
        pBlock->m_SlotF.m_nCount = 0;
        pBlock->m_SlotF.m_pData = nullptr;
    }
}
