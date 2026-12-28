// src: RTTI CDAC_Modifier_Naga_Skin; schema enum modifierfunction; modifier and key names
// server.dll:0x247750 (1290 B): an enemy that hits the wearer with an attack is poisoned, or its poison starts again.
#include "include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_modifier_naga_skin.h"

static const int k_nAttackDamageCategory = 1; // src: schema enumerator DAC_DAMAGE_CATEGORY_ATTACK

CModifierFunctionResult CDAC_Modifier_Naga_Skin::OnTakeDamage(const CModifierParams& params)
{
    if (GetModifierParent(this) == EntityFromHandle(params.hunit) && !HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED)
        && ToDACNPC(EntityFromHandle(params.hattacker))->m_iTeamNum != GetModifierParent(this)->m_iTeamNum
        && params.nDamageCategory == k_nAttackDamageCategory) {
        KeyValues kv("modifier_naga_skin_debuff");
        kv.SetFloat("duration", m_flDotDuration);
        kv.SetInt("dot_damage", m_nDotDamage);
        CDAC_Modifier* pDebuff = ToDACNPC(EntityFromHandle(params.hattacker))->m_pModifierManager->FindModifierByName("modifier_naga_skin_debuff", nullptr);
        if (pDebuff)
            pDebuff->FUN_2a42d0(&kv, GetModifierParent(this), GetModifierAbility(this));
        else
            ToDACNPC(EntityFromHandle(params.hattacker))->AddNewModifier(GetModifierParent(this), nullptr, "modifier_naga_skin_debuff", &kv, false);
        return 0.0f;
    }
    return 0.0f;
}
