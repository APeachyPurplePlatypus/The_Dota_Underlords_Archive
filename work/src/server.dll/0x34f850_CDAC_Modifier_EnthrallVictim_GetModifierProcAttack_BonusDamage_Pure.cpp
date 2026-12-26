// src: RTTI CDAC_Modifier_EnthrallVictim (bases CDAC_Modifier_Talent, CDAC_Modifier; vtable server.dll:0xddcaf8);
//      str "bonus_pure_damage_pct" (OnCreated FUN_34f340)
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

// src: RTTI CDAC_Modifier_Talent (no member of it is used here)
class CDAC_Modifier_Talent : public CDAC_Modifier {
};

class CDAC_Modifier_EnthrallVictim : public CDAC_Modifier_Talent {
public:
    int32_t m_nBonusPureDamagePct; // +0x840 str "bonus_pure_damage_pct"
    bool m_bDemonDisabled;         // +0x844 guess: OnCreated stores the parent's MODIFIER_STATE_DEMON_DISABLED bit here
    CModifierFunctionResult GetModifierProcAttack_BonusDamage_Pure(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_EnthrallVictim, m_bDemonDisabled) == 0x844, "m_bDemonDisabled");

// src: schema enum modifierfunction MODIFIER_PROPERTY_PROCATTACK_BONUS_DAMAGE_PURE (+0x100); registered by FUN_34f320
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_EnthrallVictim::GetModifierProcAttack_BonusDamage_Pure(const CModifierParams& params)
{
    CDAC_NPC* pParent = GetModifierParent(this);
    if (HasModifierState(pParent, MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (m_bDemonDisabled)
        return 0.0f;
    return (int)(m_nBonusPureDamagePct * 0.01f * params.fDamage);
}
