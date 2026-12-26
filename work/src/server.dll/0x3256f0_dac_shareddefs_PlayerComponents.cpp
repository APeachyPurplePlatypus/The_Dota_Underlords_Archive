// Player component methods of game/shared/dac/dac_shareddefs.cpp, in address order (one translation unit: the caller of
// GetParentPlayers is compiled with the callee's body in view, as shipped).
// src: mac552 __PRETTY_FUNCTION__ "void CDACPlayerLinkableComponent::LinkParent(CDACPlayerState *)",
//      "void CDACPlayerItemSlots::ClearAssignmentsForUnit(int, bool)";
//      str "CDACPlayerLinkableComponent::LinkParent", "m_vecParentPlayerSlots.Find( unPlayerSlot ) ==
//      m_vecParentPlayerSlots.InvalidIndex()" (assert site server.dll:0xde6700, line 1000),
//      "CDACPlayerItemSlots::ClearAssignmentsForUnit", "nEntIndex > 0" (assert site server.dll:0xde64f0, line 1418).
// server.dll:0x3256f0 LinkParent (303 B, 4 chunks), 0x325820 GetParentPlayers (342 B, 3 chunks; guess: name),
// 0x326730 ClearAssignmentsForUnit (321 B, 7 chunks). Area game.
#include "../../include/source2/server_dac_gamerules_w20.h"

void CDACPlayerLinkableComponent::LinkParent(CDACPlayerState* pPlayer)
{
    PlayerSlot_t unPlayerSlot{ pPlayer->m_unPlayerSlot };
    AssertAt(m_vecParentPlayerSlots.Find( unPlayerSlot ) == m_vecParentPlayerSlots.InvalidIndex(), DAC_SHAREDDEFS_FILE, 1000);
    m_vecParentPlayerSlots.AddToTail(unPlayerSlot);
}

// The linked players' states, fetched for modification (a slot without a state gives a null entry).
CUtlVector<CDACPlayerState*> CDACPlayerLinkableComponent::GetParentPlayers() const
{
    CUtlVector<CDACPlayerState*> vecPlayers;
    for (PlayerSlot_t unPlayerSlot : m_vecParentPlayerSlots)
        vecPlayers.AddToTail(g_pDACGameRules->GetPlayerStateForModify(unPlayerSlot));
    return vecPlayers;
}

// Unequips every item held by the unit; unless told not to, each linked player then rebuilds its unit lists.
void CDACPlayerItemSlots::ClearAssignmentsForUnit(int nEntIndex, bool bSkipNotify)
{
    AssertAt(nEntIndex > 0, DAC_SHAREDDEFS_FILE, 1418);

    bool bChanged = false;
    for (DACItemSlot& slot : m_vecItemSlots) {
        if (slot.m_pItemDef && slot.m_nAssignedUnitEntIndex == nEntIndex) {
            slot.m_nAssignedUnitEntIndex = 0;
            bChanged = true;
        }
    }

    if (bChanged) {
        CUtlVector<CDACPlayerState*> vecPlayers = GetParentPlayers();
        for (CDACPlayerState* pPlayer : vecPlayers) {
            if (bSkipNotify)
                break;
            pPlayer->CollectSynergies(pPlayer->m_vecBoardSynergies, false);
            pPlayer->CollectSynergies(pPlayer->m_vecAllSynergies, true);
            pPlayer->FUN_32db30();
        }
    }
}
