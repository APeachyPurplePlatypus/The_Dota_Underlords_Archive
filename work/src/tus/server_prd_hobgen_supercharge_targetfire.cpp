// src: RTTI CDAC_Modifier_Hobgen_Supercharge_TargetFire (server.dll:0x38e530, 5 chunks, 1319 B);
//      OnCreated server.dll:0x38e4d0 ("stun_chance", "stun_duration"); str "modifier_stunned", "duration";
//      mac552 RollPseudoRandomPercentage (id 0x47).
// Linked group with CUtlHashMap<int, float>::InsertUnconstructed (server.dll:0x2d95c0): the link removes its constant third parameter.
#include "../server.dll/include/server_prd_ltcg_helper.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/gameeventmanager.h"

class CDAC_Modifier_Hobgen_Supercharge_TargetFire : public CDAC_Modifier {
public:
    CModifierFunctionResult OnAttackLanded(const CModifierParams& params); // src: server.dll:0x38e530 (1319 B, 5 chunks)

    int32_t m_nStunChance;  // +0x840 str "stun_chance"
    float m_flStunDuration; // +0x844 str "stun_duration"
};
static_assert(offsetof(CDAC_Modifier_Hobgen_Supercharge_TargetFire, m_nStunChance) == 0x840, "m_nStunChance");
static_assert(offsetof(CDAC_Modifier_Hobgen_Supercharge_TargetFire, m_flStunDuration) == 0x844, "m_flStunDuration");

CModifierFunctionResult CDAC_Modifier_Hobgen_Supercharge_TargetFire::OnAttackLanded(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (ToDACNPC(EntityFromHandle(params.hattacker)) != GetModifierParent(this))
        return 0.0f;
    if (!ToDACNPC(EntityFromHandle(params.htarget)))
        return 0.0f;
    if (RollPseudoRandomPercentage(m_nStunChance, 0x47, ToDACNPC(EntityFromHandle(params.hattacker)))) {
        KeyValues kv("modifier_stunned");
        kv.SetFloat("duration", m_flStunDuration);
        CBaseEntity* pAbilityEnt = EntityFromHandle(m_hAbility);
        CDAC_Ability* pAbility = pAbilityEnt ? dynamic_cast<CDAC_Ability*>(pAbilityEnt) : nullptr;
        ToDACNPC(EntityFromHandle(params.htarget))->AddNewModifier(
            GetModifierParent(this), pAbility, "modifier_stunned", &kv, false);
    }
    return 0.0f;
}
