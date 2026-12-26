// src: RTTI and strings; server.dll:0x361da0

#include "../server.dll/include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/mathlib/vector_inlines.h"

// src: server.dll:0x2b0a60 (900 B); guess: name. The unit's attack range in board cells.
int GetAttackRangeInCells(CDAC_NPC* pUnit);

class CDAC_Modifier_Anessix_AbsoluteUnit : public CDAC_Modifier {
public:
    void OnIntervalThink() override; // src: server.dll:0x361da0
};

// Makes the enemy of the unit attack it, unless it does so already or is out of range.
void CDAC_Modifier_Anessix_AbsoluteUnit::OnIntervalThink() {
    const float k_flForceDuration = 3.0f; // guess: names
    const float k_flBoardCellSize = 128.0f;

    if (!GetModifierParent(this)->GetCurrentEnemy())
        return;
    if (GetModifierParent(this)->GetCurrentEnemy()->GetCurrentEnemy() == GetModifierParent(this))
        return;
    float flDistance = (GetModifierParent(this)->m_pGameSceneNode->GetAbsOrigin() -
                        GetModifierParent(this)->GetCurrentEnemy()->m_pGameSceneNode->GetAbsOrigin()).Length2D();
    int nCellDistance = (int)floorf(flDistance / k_flBoardCellSize);
    if (nCellDistance > GetAttackRangeInCells(GetModifierParent(this)))
        return;

    KeyValues kv("modifier_generic_force_attack_target");
    kv.SetFloat("duration", k_flForceDuration);
    GetModifierParent(this)->GetCurrentEnemy()->AddNewModifier(GetModifierParent(this), GetModifierAbility(this),
                                                               "modifier_generic_force_attack_target", &kv, false);
}
