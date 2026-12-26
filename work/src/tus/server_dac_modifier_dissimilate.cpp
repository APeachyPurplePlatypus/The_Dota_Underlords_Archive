// src: RTTI and strings; server.dll:0x164790

#include "../server.dll/include/gm1_dac_entity_lookup.h"
#include "../server.dll/include/h4_dac_board_cell.h"
#include "source2/server_dac_modifier_dtors.h"
#include "source2/dac_pathfinder.h"
#include "source2/server_dac_combat_gesture.h"
#include "source2/tier1/keyvalues.h"

// Void Spirit leaves the board; its cell stays reserved until it is back.
void CDAC_Modifier_VoidSpirit_Dissimilate::OnCreated(KeyValues* pKV) {
    const float k_flReserveMargin = 0.25f; // guess: names
    const uint32_t k_unActivityCast = 0x5e8;
    const int k_nGestureSlot = 8;

    m_flDisappearDuration = pKV->GetFloat("disappear_duration", 0.0f);
    m_nBonusDamage = pKV->GetInt("bonus_damage", 0);
    m_nDamageDistance = pKV->GetInt("damage_distance", 0);
    m_nArmorReduction = pKV->GetInt("armor_reduction", 0);
    m_flArmorReductionDuration = pKV->GetFloat("armor_reduction_duration", 0.0f);

    DACBoardCell_t cell = WorldToBoardCell(GetModifierParent(this)->m_pGameSceneNode->GetAbsOrigin());
    DACBoardPosition_t position;
    position.x = cell.m_nRow;
    position.y = cell.m_nColumn;
    CDAC_PathfindingCell* pCell = g_DACPathfinder.GetCell(position);
    if (pCell)
        pCell->Reserve(GetModifierParent(this), m_flDisappearDuration + k_flReserveMargin);

    RecordStartGesture(GetModifierParent(this), k_unActivityCast, 0.0f, 0.0f, k_nGestureSlot, 0.0f);
    m_flThinkInterval = m_flPhaseThinkInterval;
    m_flThinkTimeAccumulator = 0.0f;
    OpenPortals();
    m_flReappearTime = (!gpGlobals ? 0.0f : gpGlobals->GetCurTime()) + m_flDisappearDuration;
    m_nPhase = 0;
}
