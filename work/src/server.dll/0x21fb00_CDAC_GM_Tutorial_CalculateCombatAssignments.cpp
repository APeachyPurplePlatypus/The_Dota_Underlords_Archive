// src: mac552 __PRETTY_FUNCTION__ "virtual void CDAC_GM_Tutorial::CalculateCombatAssignments(CUtlVector<const CDACPlayerState *>,
//      CUtlVector<DACCombatAssignment_t> *)"; str "CDAC_GM_Tutorial::CalculateCombatAssignments", "vecActivePlayers.Count() == 2",
//      "vecActivePlayers.HasElement( m_pHumanPlayer )", "vecActivePlayers.HasElement( m_pEnemyPlayer )"
//      (assert sites server.dll:0xd473a8 / 0xd473e0 / 0xd47370: dac_gm_tutorial.cpp lines 354, 358, 359).
// server.dll:0x21fb00 (584 B, 6 chunks), vtable slot 35. Area game.
#include "../../include/source2/server_gamemodes.h"

#define DAC_GM_TUTORIAL_FILE "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\dac\\gamemodes\\dac_gm_tutorial.cpp" // src: the assert site records

// The opponent of the assignment is another player. guess: name (3 is the neutral wave, server.dll:0x210503).
enum { DAC_COMBAT_OPPONENT_PLAYER = 1 };

void CDAC_GM_Tutorial::CalculateCombatAssignments(CUtlVector<const CDACPlayerState*> vecActivePlayers, CUtlVector<DACCombatAssignment_t>* pvecCombatAssignments)
{
    AssertAt(vecActivePlayers.Count() == 2, DAC_GM_TUTORIAL_FILE, 354);
    if (vecActivePlayers.Count() != 2)
        return;

    AssertAt(vecActivePlayers.HasElement( m_pHumanPlayer ), DAC_GM_TUTORIAL_FILE, 358);
    AssertAt(vecActivePlayers.HasElement( m_pEnemyPlayer ), DAC_GM_TUTORIAL_FILE, 359);

    DACCombatAssignment_t& assignment = pvecCombatAssignments->Element(pvecCombatAssignments->AddToTail());
    assignment.m_unPlayerSlot = PlayerSlot_t{m_unHumanPlayerSlot};
    assignment.m_eOpponentKind = DAC_COMBAT_OPPONENT_PLAYER;
    assignment.m_unOpponentPlayerSlot = PlayerSlot_t{m_unEnemyPlayerSlot};
}
