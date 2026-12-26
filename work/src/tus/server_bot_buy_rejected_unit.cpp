// src: disasm; schema CDAC_PB_Bot2; called by server.dll:0x2e0090, 0x2e8780 and 0x2e3e70
// One-member link: the object build has another order around the guard of the static position: `++m_nUnitsBoughtThisRound` before the
// load of _tls_index, and the store of m_bNeedsUnitRemap before the load of the epoch's offset.
// The two statements of the first loop were found by a sweep on an invented example.
#include "source2/server_dac_gamerules_w20.h"

#include "source2/dac_definitions.h"
#include "source2/server_dac_pb_bot2.h"
#include "source2/tier0/basetypes.h"
#include "source2/tier1/utlvector.h"

static int32_t UnitPowerLevel(const DACUnitDef* pUnitDef) {
    return pUnitDef->m_nPowerLevel != 0 ? pUnitDef->m_nPowerLevel : pUnitDef->m_nDraftTier;
}

// guess: name. src: server.dll:0x1299da8, one static for all functions that expand it
inline const DACBoardPosition_t& InvalidBoardPosition() {
    static const DACBoardPosition_t s_InvalidPosition(-1, -1);
    return s_InvalidPosition;
}

// guess: name; also expanded in server.dll:0x2e3e70
static int GetUnitLimit(CDACPlayerState* pPlayer) {
    const int nLimit = g_pDACGameRules->m_pGameMode->GetUnitLimit(pPlayer);
    if (nLimit >= 0)
        return nLimit;
    return pPlayer->m_pLevel->m_nLevel + pPlayer->m_nUnitLimitBonus;
}

// server.dll:0x2e8b90 (694 B)
bool CDAC_PB_Bot2::BuyRejectedUnit(CUtlVector<DACBotShopUnit_t>& vecRejected, const CUtlVector<DACBotShopUnit_t>& vecUnits) {
    if (m_nBoardUnits >= GetUnitLimit(g_pDACGameRules->GetPlayerState(PlayerSlot_t{ m_unPlayerSlot })) || m_nBenchUnits >= 1)
        return false;
    const CDACPlayerState* pPlayer = g_pDACGameRules->GetPlayerState(PlayerSlot_t{ m_unPlayerSlot });
    if (vecRejected.Count() != 0) {
        int nShopIndex = -1;
        int nBestCost = -1;
        for (DACBotShopUnit_t unit : vecRejected) {
            nShopIndex = unit.m_pUnitDef->m_nGoldCost > nBestCost ? unit.m_nShopIndex : nShopIndex;
            nBestCost = Max(unit.m_pUnitDef->m_nGoldCost, nBestCost);
        }
        m_bNeedsUnitRemap = true;
        g_pDACGameRules->BuyUnit(m_unPlayerSlot, nShopIndex, pPlayer->m_unShopGenerationID, InvalidBoardPosition());
        ++m_nUnitsBoughtThisRound;
        return true;
    }
    if (vecUnits.Count() != 0) {
        int nShopIndex = -1;
        int nBestPowerLevel = -1;
        for (DACBotShopUnit_t unit : vecUnits) {
            if (UnitPowerLevel(unit.m_pUnitDef) > nBestPowerLevel) {
                nBestPowerLevel = UnitPowerLevel(unit.m_pUnitDef);
                nShopIndex = unit.m_nShopIndex;
            }
        }
        ++m_nUnitsBoughtThisRound;
        m_bNeedsUnitRemap = true;
        g_pDACGameRules->BuyUnit(m_unPlayerSlot, nShopIndex, pPlayer->m_unShopGenerationID, InvalidBoardPosition());
        return true;
    }
    return false;
}
