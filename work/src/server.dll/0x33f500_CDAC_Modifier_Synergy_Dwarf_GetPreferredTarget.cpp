// src: RTTI CDAC_Modifier_Synergy_Dwarf, server.dll 0x33f500
#include "include/dac_board_grid.h"
#include "include/i2_dac_modifier_synergy.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/schemasystem/schema_utlvector_manipulator.h"

// src: RTTI server.dll vtable 0xc99920
template class CSchemaUtlVectorManipulator<CUtlVector<CDAC_NPC*>, CDAC_NPC*>;

class CDAC_Modifier_Synergy_Dwarf : public CDAC_Modifier_Synergy {
public:
    CDAC_NPC* GetPreferredTarget() override;
    CDAC_NPC* GetParent() const; // src: guess - 0x2a4660
    void ClearTargetMarker(); // src: guess - 0x33fb10
};

// src: guess - slot 90 selects the lowest-health reachable enemy and marks it if weakest overall.
CDAC_NPC* CDAC_Modifier_Synergy_Dwarf::GetPreferredTarget()
{
    CDAC_NPC* weakest = nullptr;
    int lowestHealth = INT_MAX;
    int reachableHealth = INT_MAX;
    CDAC_NPC* reachable = nullptr;
    {
        CUtlVector<CDAC_NPC*> units;
        units = g_DACActiveNPCs;
        for (CDAC_NPC* unit : units) {
            if (GetParent()->InSameTeam(unit) || !GetParent()->CanAttackTarget(unit, false) ||
                unit->m_bIsPlaceableItem)
                continue;
            if (unit->m_iHealth < lowestHealth) {
                weakest = unit;
                lowestHealth = unit->m_iHealth;
            }
            if (unit->m_iHealth < reachableHealth &&
                g_DACBoardGrid.CanReachTarget(GetParent(), unit, false, nullptr)) {
                reachable = unit;
                reachableHealth = unit->m_iHealth;
            }
        }
    }

    if (weakest && weakest == reachable) {
        ClearTargetMarker();
        if (!weakest->m_pModifierManager->FindModifierByName("modifier_dwarf_target", nullptr)) {
            KeyValues params("modifier_dwarf_target");
            weakest->AddNewModifier(GetModifierParent(this), nullptr, "modifier_dwarf_target", &params, false);
        }
        return weakest;
    }
    return reachable;
}
