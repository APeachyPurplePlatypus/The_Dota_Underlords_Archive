// src: mac552 __PRETTY_FUNCTION__ "virtual void CDAC_GM_Sandbox::CalculateCombatAssignments(CUtlVector<const CDACPlayerState *>,
//      CUtlVector<DACCombatAssignment_t> *)"; str "CDAC_GM_Sandbox::CalculateCombatAssignments", "vecActivePlayers.Count() == 2",
//      "vecActivePlayers.HasElement( m_pHumanPlayer )", "vecActivePlayers.HasElement( m_pEnemyPlayer )"
//      (assert sites server.dll:0xd48730 / 0xd48768 / 0xd486f8: dac_gm_sandbox.cpp lines 242, 246, 247).
// server.dll:0x216dc0 (584 B, 6 chunks), vtable slot 35. Area game.
#include "../../include/source2/server_gamemodes.h"

#define DAC_GM_SANDBOX_FILE "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\dac\\gamemodes\\dac_gm_sandbox.cpp" // src: the assert site records

// The opponent of the assignment is another player. guess: name (3 is the neutral wave, server.dll:0x210503).
enum { DAC_COMBAT_OPPONENT_PLAYER = 1 };

void CDAC_GM_Sandbox::CalculateCombatAssignments(CUtlVector<const CDACPlayerState*> vecActivePlayers, CUtlVector<DACCombatAssignment_t>* pvecCombatAssignments)
{
    AssertAt(vecActivePlayers.Count() == 2, DAC_GM_SANDBOX_FILE, 242);
    if (vecActivePlayers.Count() != 2)
        return;

    AssertAt(vecActivePlayers.HasElement( m_pHumanPlayer ), DAC_GM_SANDBOX_FILE, 246);
    AssertAt(vecActivePlayers.HasElement( m_pEnemyPlayer ), DAC_GM_SANDBOX_FILE, 247);

    DACCombatAssignment_t& assignment = pvecCombatAssignments->Element(pvecCombatAssignments->AddToTail());
    assignment.m_unPlayerSlot = PlayerSlot_t{m_unHumanPlayerSlot};
    assignment.m_eOpponentKind = DAC_COMBAT_OPPONENT_PLAYER;
    assignment.m_unOpponentPlayerSlot = PlayerSlot_t{m_unEnemyPlayerSlot};
}
