// game/shared/dac/dac_shareddefs.cpp, continued: CDACPlayerItemSlots::RemoveItem and the two slot checks expanded in it.
// src: mac552 __PRETTY_FUNCTION__ "void CDACPlayerItemSlots::RemoveItem(int)"; str "CDACPlayerItemSlots::RemoveItem",
//      "!m_mapSlotIndexToPendingTransfer.HasElement( nSlotIndex )" (assert site server.dll:0xde64b8, line 1506),
//      "CDACPlayerItemSlots::Verify_SlotIndexIsValid" / "bIsValid" (site 0xde6598, line 1298),
//      "CDACPlayerItemSlots::Verify_SlotIndexIsNotEmpty" / "bIsNotEmpty" (site 0xde6560, line 1309).
// server.dll:0x326880 (586 B, 5 chunks). Area game.
// Same translation unit as the other player-component methods: GetParentPlayers returns its vector by value and the
// caller is compiled with the callee's body in view (as in ClearAssignmentsForUnit), so the recorded source is included.
#include "0x3256f0_dac_shareddefs_PlayerComponents.cpp"

bool CDACPlayerItemSlots::Verify_SlotIndexIsValid(int nSlotIndex) const
{
    bool bIsValid = m_vecItemSlots.IsValidIndex(nSlotIndex);
    AssertMsgAt(bIsValid, "Verify_SlotIndexIsValid failed.", DAC_SHAREDDEFS_FILE, 1298);
    return bIsValid;
}

bool CDACPlayerItemSlots::Verify_SlotIndexIsNotEmpty(int nSlotIndex) const
{
    if (!Verify_SlotIndexIsValid(nSlotIndex))
        return false;

    bool bIsNotEmpty = m_vecItemSlots[nSlotIndex].m_pItemDef != nullptr;
    AssertMsgAt(bIsNotEmpty, "Verify_SlotIndexIsNotEmpty failed.", DAC_SHAREDDEFS_FILE, 1309);
    return bIsNotEmpty;
}

// Empties the slot and tells every linked player which item left it.
void CDACPlayerItemSlots::RemoveItem(int nSlotIndex)
{
    if (!Verify_SlotIndexIsNotEmpty(nSlotIndex))
        return;

    DACItemSlot removedSlot = m_vecItemSlots[nSlotIndex];
    AssertAt(!m_mapSlotIndexToPendingTransfer.HasElement( nSlotIndex ), DAC_SHAREDDEFS_FILE, 1506);
    m_vecItemSlots[nSlotIndex] = DACItemSlot{};

    CUtlVector<CDACPlayerState*> vecPlayers = GetParentPlayers();
    for (CDACPlayerState* pPlayer : vecPlayers)
        pPlayer->OnItemRemoved(removedSlot);
}
