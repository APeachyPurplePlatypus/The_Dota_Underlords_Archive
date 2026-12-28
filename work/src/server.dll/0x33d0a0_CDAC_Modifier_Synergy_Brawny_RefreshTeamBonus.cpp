// src: RTTI CDAC_Modifier_Synergy_Brawny; called by its OnCreated (0x33cfc0) and OnRefresh (0x33d090); schema CDACPlayerState::m_flBrawnyKills
#include "include/dac_combat_player_of_unit.h"
#include "source2/server_dac_modifier_synergy_classes.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_gamemodes.h"
#include "include/h4_dac_board_cell.h" // clamp

static const int k_nMaxUnitRank = 3; // src: guess - the list "rank_multiplier" is read with ranks from one to three

// server.dll:0x33d0a0 (545 B): the bonus health grows with the kills that the brawny units of the player made
void CDAC_Modifier_Synergy_Brawny::RefreshTeamBonus()
{
    CDACPlayerState* pPlayer = GetPlayerStateOfUnit(GetModifierParent(this));
    if (!pPlayer) {
        m_nBonusHealth = 0;
        return;
    }

    int nRank = GetModifierParent(this)->m_nRank;
    CDACGameMode* pGameMode = g_pDACGameRules->m_pGameMode;
    int nRankMultiplier = GetLevelSpecialValue(m_vecRankMultiplier, clamp(nRank, 1, k_nMaxUnitRank));
    int nBonusPerKill = GetLevelSpecialValue(m_vecHpBonusKillMult, GetSynergyLevel());
    m_nBonusHealth = pGameMode->GetKillMultiplier() * (nBonusPerKill * nRankMultiplier * pPlayer->m_flBrawnyKills);
}
