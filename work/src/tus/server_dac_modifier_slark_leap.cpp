// src: RTTI and strings; server.dll:0xd13a0, 0xd1310 (OnCreated)

#include "../server.dll/include/ut2_dac_modifier_leap.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/mathlib/vector_inlines.h"

class CDAC_Modifier_Assassin_Slark : public CDAC_Modifier_Assassin_Leap {
public:
    void OnLeapFinished() override; // src: server.dll:0xd13a0

    CDAC_NPC* m_pEnemyAtLeapStart; // +0x880
};
static_assert(offsetof(CDAC_Modifier_Assassin_Slark, m_pEnemyAtLeapStart) == 0x880, "CDAC_Modifier_Assassin_Slark::m_pEnemyAtLeapStart offset");

// The enemy is held when Slark lands next to it.
void CDAC_Modifier_Assassin_Slark::OnLeapFinished() {
    const float k_flHoldSeconds = 3.0f; // guess: names
    const float k_flHoldRange = 128.0f * 1.41421356f; // the diagonal of a board cell

    if (m_pEnemyAtLeapStart && !HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED)) {
        KeyValues kv("modifier_slark_pounce_disable");
        kv.SetFloat("duration", k_flHoldSeconds);
        const Vector& vecEnemy = m_pEnemyAtLeapStart->m_pGameSceneNode->GetAbsOrigin();
        const Vector& vecCaster = GetModifierCaster(this)->m_pGameSceneNode->GetAbsOrigin();
        if ((vecCaster - vecEnemy).Length2D() <= k_flHoldRange) {
            m_pEnemyAtLeapStart->AddNewModifier(GetModifierCaster(this), nullptr, "modifier_slark_pounce_disable", &kv, false);
        }
    }
    DACGameRules()->EmitSoundOnUnit(GetModifierCaster(this), true, "Hero_Slark.Landed", nullptr, false);
    CDAC_Modifier_Assassin_Leap::OnLeapFinished();
}
