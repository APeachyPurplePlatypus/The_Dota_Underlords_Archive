// src: RTTI CDAC_Modifier_EnemyOnFireMySide (bases CDAC_Modifier_Talent, CDAC_Modifier; vtable server.dll:0xdd5e30);
//      str "fire_duration" (OnCreated server.dll:0x351800, shared with CDAC_Modifier_IgniteOnCrit), "modifier_on_fire", "duration"
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x353be0, vtable slot 75).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "include/h4_dac_board_cell.h"
#include "../../include/source2/dac_npc_modifiers.h"

// src: RTTI .?AVCDAC_Modifier_Talent@@ (intermediate base of the talent modifiers; adds no members before +0x840 and no
//      virtual slots: the derived vtables have the 93 CDAC_Modifier slots). No shared header declares it yet.
class CDAC_Modifier_Talent : public CDAC_Modifier {
};

class CDAC_Modifier_EnemyOnFireMySide : public CDAC_Modifier_Talent {
public:
    float m_flFireDuration;   // +0x840 str "fire_duration"
    CModifierFunctionResult OnAbilityFullyCast(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_EnemyOnFireMySide, m_flFireDuration) == 0x840, "m_flFireDuration");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_ABILITY_FULLY_CAST (+0x5a8); registered by FUN_353be0
// server.dll:0x353bf0 (736 B)
CModifierFunctionResult CDAC_Modifier_EnemyOnFireMySide::OnAbilityFullyCast(const CModifierParams& params)
{
    CDAC_NPC* pUnit = ToDACNPC(EntityFromHandle(params.hunit));
    if (!pUnit || pUnit != GetModifierParent(this))
        return 0.0f;
    int nRow = WorldToBoardCell(pUnit->m_pGameSceneNode->GetAbsOrigin()).m_nRow;
    if (pUnit->m_iTeamNum == 2) {
        if (nRow <= 3)
            return 0.0f;
    } else if (nRow >= 4) {
        return 0.0f;
    }
    KeyValues kv("modifier_on_fire");
    kv.SetFloat("duration", m_flFireDuration);
    pUnit->AddNewModifier(pUnit, GetModifierAbility(this), "modifier_on_fire", &kv, false);
    return 0.0f;
}
