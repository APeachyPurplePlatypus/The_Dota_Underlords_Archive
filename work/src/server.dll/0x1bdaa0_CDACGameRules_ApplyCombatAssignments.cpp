// src: callers server.dll:0x1abf1b (round start), CDAC_Modifier_Broodmother_3star::OnUnitSummoned (0x1769e4);
//      ConVar "dac_force_alternate_mirrored_combat" (0x12713d0)
#include "../../include/source2/server_dac_gamerules_w20.h"

extern ConVar dac_force_alternate_mirrored_combat; // src: server.dll:0x12713d0

// guess: names; k_EDACCombatType_MirrorSource is the name in a shipped assert
enum EDACCombatType {
    k_EDACCombatType_Player = 1,
    k_EDACCombatType_MirrorSource = 2,
    k_EDACCombatType_MirrorCopy = 3,
    k_EDACCombatType_None = 4,
};

// guess: names
enum EDACOpponentKind {
    k_EDACOpponentKind_Player = 1,
    k_EDACOpponentKind_Mirror = 2,
    k_EDACOpponentKind_NeutralWave = 3,
    k_EDACOpponentKind_None = 4,
};

// server.dll:0x1bdaa0 (433 B). guess: name. Stores the opponents of the round in the player states.
void CDACGameRules::ApplyCombatAssignments()
{
    for (const DACCombatAssignment_t& assignment : m_vecCombatAssignments) {
        CDACPlayerState* pPlayer = GetPlayerStateForModify(assignment.m_unPlayerSlot);
        if (assignment.m_eOpponentKind == k_EDACOpponentKind_Player) {
            CDACPlayerState* pOpponent = GetPlayerStateForModify(assignment.m_unOpponentPlayerSlot);
            pPlayer->m_eCombatType = k_EDACCombatType_Player;
            pPlayer->m_pOpponentPlayerState = pOpponent;
        } else if (assignment.m_eOpponentKind == k_EDACOpponentKind_Mirror) {
            CDACPlayerState* pOpponent = GetPlayerStateForModify(assignment.m_unOpponentPlayerSlot);
            pPlayer->m_eCombatType = k_EDACCombatType_MirrorSource;
            pPlayer->m_pOpponentPlayerState = pOpponent;
            pOpponent->m_eCombatType = k_EDACCombatType_MirrorCopy;
            pOpponent->m_pOpponentPlayerState = pPlayer;
            if (!assignment.m_unOpponentSlot.m_Data && dac_force_alternate_mirrored_combat.GetInt()) {
                pPlayer->m_eCombatType = m_nRoundNumber % 2 == 0 ? k_EDACCombatType_MirrorCopy : k_EDACCombatType_MirrorSource;
                pOpponent->m_eCombatType = m_nRoundNumber % 2 == 0 ? k_EDACCombatType_MirrorSource : k_EDACCombatType_MirrorCopy;
            }
        } else if (assignment.m_eOpponentKind == k_EDACOpponentKind_NeutralWave) {
            pPlayer->m_eCombatType = k_EDACCombatType_Player;
            pPlayer->m_pOpponentNeutralWave = assignment.m_pNeutralWave;
        } else if (assignment.m_eOpponentKind == k_EDACOpponentKind_None) {
            pPlayer->m_eCombatType = k_EDACCombatType_None;
            pPlayer->m_pOpponentNeutralWave = nullptr;
        }
    }
}
