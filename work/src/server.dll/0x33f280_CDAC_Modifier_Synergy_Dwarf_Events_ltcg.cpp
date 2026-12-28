// src: RTTI CDAC_Modifier_Synergy_Dwarf; the class as in 0x33f500_CDAC_Modifier_Synergy_Dwarf_GetPreferredTarget.cpp
// Recipe: game area, /GL 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast. As an object the copy of the unit list stays a call.
#include "include/dac_modifier_events.h"
#include "include/dac_board_grid.h"
#include "include/i2_dac_modifier_synergy.h"
#include "source2/schemasystem/schema_utlvector_manipulator.h"

// src: RTTI server.dll vtable 0xc99920
template class CSchemaUtlVectorManipulator<CUtlVector<CDAC_NPC*>, CDAC_NPC*>;

class CDAC_Modifier_Synergy_Dwarf : public CDAC_Modifier_Synergy {
public:
    CModifierFunctionResult OnValidateTargetReportInvalid(const CModifierParams& params);
    CModifierFunctionResult OnDeath(const CModifierParams& params);
    CDAC_NPC* GetParent() const; // src: guess - 0x2a4660
    void ClearTargetMarker(); // src: guess - 0x33fb10
};

static const int k_nWorthwhileHealthDifference = 50; // guess: name

// src: schema enum modifierfunction MODIFIER_EVENT_ON_VALIDATE_TARGET_REPORT_INVALID
// server.dll:0x33f280 (626 B): the current target is no longer good enough when an enemy in reach has clearly less health
CModifierFunctionResult CDAC_Modifier_Synergy_Dwarf::OnValidateTargetReportInvalid(const CModifierParams& params)
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    if (pTarget) {
        int nTargetHealth = pTarget->m_iHealth;
        CUtlVector<CDAC_NPC*> vecUnits;
        vecUnits = g_DACActiveNPCs;
        for (CDAC_NPC* pUnit : vecUnits) {
            if (GetParent()->InSameTeam(pUnit) || pUnit == pTarget || !GetParent()->CanAttackTarget(pUnit, 0) || pUnit->m_bIsPlaceableItem)
                continue;
            if (pUnit->m_iHealth < nTargetHealth - k_nWorthwhileHealthDifference &&
                g_DACBoardGrid.CanReachTarget(GetParent(), pUnit, false, nullptr))
                return 1.0f;
        }
    }
    return 0.0f;
}

// src: schema enum modifierfunction MODIFIER_EVENT_ON_DEATH
// server.dll:0x33f830 (727 B): the mark goes away with the last Dwarf of the team
CModifierFunctionResult CDAC_Modifier_Synergy_Dwarf::OnDeath(const CModifierParams& params)
{
    if (ToDACNPC(EntityFromHandle(params.hunit)) != GetModifierParent(this))
        return 0.0f;

    bool bDwarfLeft = false;
    {
        CUtlVector<CDAC_NPC*> vecUnits;
        vecUnits = g_DACActiveNPCs;
        for (CDAC_NPC* pUnit : vecUnits) {
            if (!GetParent()->InSameTeam(pUnit) || !pUnit->IsAlive())
                continue;
            if (pUnit->GetKeywords().HasElement(EUnitKeyword_Dwarf)) {
                bDwarfLeft = true;
                break;
            }
        }
    }
    if (!bDwarfLeft)
        ClearTargetMarker();
    return 0.0f;
}
