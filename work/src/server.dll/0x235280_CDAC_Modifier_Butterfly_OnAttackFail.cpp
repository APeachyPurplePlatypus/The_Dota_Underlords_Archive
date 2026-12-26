// src: RTTI CDAC_Modifier_Butterfly (base CDAC_Modifier; vtable server.dll:0xd4cbd0);
//      str "attack_damage", "attack_speed", "evasion", "offensive_attack_damage", "offensive_attack_speed",
//      "defensive_evasion", "support_mana_gain_on_evade" (OnCreated server.dll:0x2350a0)
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x235240, vtable slot 75).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/server_dac_attack_records.h"

// server.dll:0x2b4580 (498 B): gives flMana to the unit (applies the unit's mana-gain modifier properties first).
// guess: meaning from the callers ("support_mana_gain_on_evade" here)
void FUN_2b4580(CDAC_NPC* pUnit, float flMana);

class CDAC_Modifier_Butterfly : public CDAC_Modifier {
public:
    CModifierFunctionResult OnAttackFail(const CModifierParams& params);

    int32_t m_nAttackDamage;            // +0x840 str "attack_damage"
    int32_t m_nAttackSpeed;             // +0x844 str "attack_speed"
    int32_t m_nEvasion;                 // +0x848 str "evasion"
    int32_t m_nOffensiveAttackDamage;   // +0x84c str "offensive_attack_damage"
    int32_t m_nOffensiveAttackSpeed;    // +0x850 str "offensive_attack_speed"
    int32_t m_nDefensiveEvasion;        // +0x854 str "defensive_evasion"
    int32_t m_nSupportManaGainOnEvade;  // +0x858 str "support_mana_gain_on_evade"
};
static_assert(offsetof(CDAC_Modifier_Butterfly, m_nSupportManaGainOnEvade) == 0x858, "m_nSupportManaGainOnEvade");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_ATTACK_FAIL (+0x570); registered by FUN_235240
// server.dll:0x235280 (461 B)
CModifierFunctionResult CDAC_Modifier_Butterfly::OnAttackFail(const CModifierParams& params)
{
    if (!HasSupportGem())
        return 0.0f;
    if (params.iFailType != DAC_ATTACK_RECORD_FAIL_TARGET_EVADED)
        return 0.0f;
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    if (!pTarget)
        return 0.0f;
    if (pTarget != GetModifierParent(this))
        return 0.0f;
    CDAC_NPC* pCaster = GetModifierCaster(this);
    if (pCaster && HasModifierState(pCaster, MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    FUN_2b4580(GetModifierParent(this), (float)m_nSupportManaGainOnEvade);
    return 0.0f;
}
