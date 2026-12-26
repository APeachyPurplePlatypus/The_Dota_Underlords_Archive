// An attack also hurts the unit in the cell behind the target.
// src: RTTI and strings; server.dll:0x25d2a0

#include "../server.dll/include/dac_modifier_events.h"
#include "../server.dll/include/nc1_dac_npc_callees.h"
#include "source2/dac_pathfinder.h"
#include "source2/mathlib/vector_inlines.h"

// src: server.dll:0x2b65f0 (627 B); guess: name and parameter names. Returns the damage dealt, 0 when there is none.
float DealAbilityDamage(CDAC_NPC* pAttacker, CDAC_NPC* pVictim, CDAC_Ability* pAbility, float flDamage, int nDamageType, int nDamageFlags,
                        int nGlobalMeterEntity);

const float k_flBoardCellSize = 128.0f; // guess: name

class CDAC_Modifier_DwarfHat : public CDAC_Modifier {
public:
    CModifierFunctionResult OnAttackLanded(const CModifierParams& params); // src: server.dll:0x25d2a0

    int32_t m_nSynergyPriority;        // +0x840
    EUnitKeyword m_eAddSynergyOnEquip; // +0x844
    int32_t m_nPierceDamagePct;        // +0x848
};
static_assert(offsetof(CDAC_Modifier_DwarfHat, m_nPierceDamagePct) == 0x848, "CDAC_Modifier_DwarfHat::m_nPierceDamagePct offset");

CModifierFunctionResult CDAC_Modifier_DwarfHat::OnAttackLanded(const CModifierParams& params) {
    if (m_nPierceDamagePct <= 0)
        return 0.0f;
    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    if (!pAttacker || !pTarget || pAttacker != GetModifierParent(this))
        return 0.0f;

    Vector vecDirection;
    vecDirection = pTarget->m_pGameSceneNode->GetAbsOrigin() - pAttacker->m_pGameSceneNode->GetAbsOrigin();
    VectorNormalize(vecDirection);
    DACBoardCell_t cell = WorldToBoardCell(pTarget->m_pGameSceneNode->GetAbsOrigin() + vecDirection * k_flBoardCellSize);
    DACBoardCell_t pathfindingCell = WorldToBoardCell(BoardCellToWorld(cell));
    DACBoardPosition_t position;
    position.x = pathfindingCell.m_nRow;
    position.y = pathfindingCell.m_nColumn;
    CDAC_PathfindingCell* pCell = g_DACPathfinder.GetCell(position);
    CDAC_NPC* pPiercedUnit = pCell ? static_cast<CDAC_NPC*>(EntityFromHandle(pCell->m_hUnit)) : nullptr;
    if (pPiercedUnit)
        DealAbilityDamage(pAttacker, pPiercedUnit, GetModifierAbility(this), m_nPierceDamagePct * params.fDamage * 0.01f, DAMAGE_TYPE_PURE,
                          DAC_DAMAGE_FLAG_NO_SPELL_AMPLIFICATION, 0);
    return 0.0f;
}
