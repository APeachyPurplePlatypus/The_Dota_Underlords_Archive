// src: DACUnitDef::m_bAIAura / DACItemDef::m_bAIAura, m_bAISkip, m_nAISynergyKeyword (definition keys "aiAura", "aiSkip",
//      "aiSynergyKeyword"); callers: the bot's unit ordering server.dll:0x37b230 / 0x37e2a0
#include "source2/server_dac_gamerules_w20.h"

#include "source2/dac_definitions.h"
#include "source2/server_dac_pb_bot2.h"

// The item types that act on the unit they are assigned to. guess: name; values from the compare chain at 0x2eabac
static bool IsAssignedItemType(int eItemType) {
    return eItemType == 1 || eItemType == 2 || eItemType == 3 || eItemType == 9;
}

// server.dll:0x2eab20 (272 B). guess: name. True when the unit, or an item of the player that affects it, has an aura.
bool CDAC_PB_Bot2::IsAuraUnit(const CDACUnitState* pUnit) {
    const DACUnitDef* pUnitDef = pUnit->m_pUnitDef;
    if (pUnitDef->m_bAIAura)
        return true;

    CDACPlayerState* pPlayer = g_pDACGameRules->GetPlayerState(PlayerSlot_t{ m_unPlayerSlot });
    for (const DACItemSlot& slot : pPlayer->m_pItemSlots->m_vecItemSlots) {
        const DACItemDef* pItemDef = slot.m_pItemDef;
        if (!pItemDef || pItemDef->m_bAISkip || !pItemDef->m_bAIAura)
            continue;
        if (IsAssignedItemType(pItemDef->m_eType)) {
            if (slot.m_nAssignedUnitEntIndex == pUnit->m_nEntIndex)
                return true;
        } else if (!pItemDef->m_bAIHasSynergyKeyword || pUnitDef->m_vecKeywords.Find(pItemDef->m_nAISynergyKeyword) != pUnitDef->m_vecKeywords.InvalidIndex()) {
            return true;
        }
    }
    return false;
}

