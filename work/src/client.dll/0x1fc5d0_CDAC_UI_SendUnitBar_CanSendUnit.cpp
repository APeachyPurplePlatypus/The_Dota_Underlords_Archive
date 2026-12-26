// src: called by CDAC_UI_SendUnitBar::UpdateVisibility (client.dll:0x1fc1f7) and by the HUD (0x15aad6) with the selected unit
#define CLIENT_DLL
#include "source2/client_dac_npc.h"
#include "source2/dac_client_player_lookup.h"
#include "source2/dac_definitions.h"
#include "include/p3_dac_ui_factory_panels.h"

const int k_nUnitsPerRankUp = 3;     // guess: name

// guess: name
static inline const CMsgUnit* FindUnitState(const CMsgPublicPlayerState* pPlayerState, int nEntIndex) {
    for (const CMsgUnit& unit : pPlayerState->units()) {
        if (unit.entindex() == nEntIndex)
            return &unit;
    }
    return nullptr;
}

// guess: name
static inline int CountUnitsLike(const CMsgPublicPlayerState* pPlayerState, const CMsgUnit* pUnitState) {
    int nCount = 0;
    for (const CMsgUnit& unit : pPlayerState->units()) {
        if (unit.unit_id() == pUnitState->unit_id() && unit.rank() == pUnitState->rank())
            ++nCount;
    }
    return nCount;
}

// client.dll:0x1fc5d0
ESendUnitResult_t CDAC_UI_SendUnitBar::CanSendUnit(int nUnitEntIndex) {
    if (!m_pTeammate || nUnitEntIndex == -1)
        return k_eSendUnit_NotAllowed;
    PlayerSlot_t slot = GetLocalPlayerSlot();
    int i = g_mapDACPublicPlayerStates.Find(slot);
    const CMsgPublicPlayerState* pPlayerState = i != -1 ? g_mapDACPublicPlayerStates[i] : nullptr;
    if (!pPlayerState)
        return k_eSendUnit_NotAllowed;
    const CMsgUnit* pUnitState = FindUnitState(pPlayerState, nUnitEntIndex);
    if (!pUnitState)
        return k_eSendUnit_NotAllowed;
    C_DAC_NPC* pUnit = g_DACClientSimulation.FindUnitByEntIndex(nUnitEntIndex);
    if (pUnit) {
        if (pUnit->m_pUnitDef && pUnit->m_pUnitDef->m_bIsUnderlord)
            return k_eSendUnit_NotAllowed;
        if (pUnit->IsUnderlord())
            return k_eSendUnit_NotAllowed;
    }
    // The unit completes a rank of the teammate, so it needs no bench slot.
    if (CountUnitsLike(m_pTeammate, pUnitState) % k_nUnitsPerRankUp == k_nUnitsPerRankUp - 1)
        return k_eSendUnit_Allowed;
    return CountBenchUnits(m_pTeammate) >= k_nBenchSlots ? k_eSendUnit_TeammateBenchFull : k_eSendUnit_Allowed;
}

// guess: name
static inline int CountUnits(const CMsgPublicPlayerState* pPlayerState, int nUnitID, int nRank) {
    int nCount = 0;
    for (const CMsgUnit& unit : pPlayerState->units()) {
        if (unit.unit_id() == nUnitID && unit.rank() == nRank)
            ++nCount;
    }
    return nCount;
}

// client.dll:0x1fc2e0
ESendUnitResult_t CDAC_UI_SendUnitBar::CanSendShopUnit(int nShopSlot) {
    if (!m_pTeammate || nShopSlot == -1)
        return k_eSendUnit_NotAllowed;
    const CMsgPrivatePlayerState* pPrivateState = GetLocalPrivatePlayerState();
    if (!pPrivateState)
        return k_eSendUnit_NotAllowed;
    int nUnitID = -1;
    int nRank = -1;
    int nCost = 0;
    if (nShopSlot >= 0 && nShopSlot < pPrivateState->shop_units_size()) {
        const CMsgShopItem& shopUnit = pPrivateState->shop_units(nShopSlot);
        nUnitID = shopUnit.unit_id();
        nRank = 1;
        nCost = shopUnit.gold_cost();
    }
    const CMsgPublicPlayerState* pPlayerState = GetLocalPlayerState();
    if (!pPlayerState)
        return k_eSendUnit_NotAllowed;
    if (nCost > pPlayerState->gold())
        return k_eSendUnit_CannotAfford;
    // The unit completes a rank of the teammate, so it needs no bench slot.
    if (CountUnits(m_pTeammate, nUnitID, nRank) % k_nUnitsPerRankUp == k_nUnitsPerRankUp - 1)
        return k_eSendUnit_Allowed;
    return CountBenchUnits(m_pTeammate) >= k_nBenchSlots ? k_eSendUnit_TeammateBenchFull : k_eSendUnit_Allowed;
}
