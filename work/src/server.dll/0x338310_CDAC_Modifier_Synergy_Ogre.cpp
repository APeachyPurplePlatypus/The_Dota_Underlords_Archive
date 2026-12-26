// src: RTTI CDAC_Modifier_Synergy_Ogre (bases CDAC_Modifier_Synergy, CDAC_Modifier; vtable server.dll:0xdcb358);
//      str "synergy_keyword", "enrage_bonus" (OnCreated FUN_337a30)
#include "include/dac_modifier_events.h"

// src: RTTI CDAC_Modifier_Synergy; every synergy OnCreated fills +0x840/+0x848 the same way.
#include "include/i2_dac_modifier_synergy.h"

// guess: per-level value lookup shared by the synergy handlers (no value for an empty list; the index is the synergy
//        level - 1 clamped to the last entry, a negative index reads the first entry)
class CDAC_Modifier_Synergy_Ogre : public CDAC_Modifier_Synergy {
public:
    CUtlVector<int32_t> m_vecEnrageBonus;   // +0x850 str "enrage_bonus" (per synergy level, int parser FUN_20f210)
    CModifierFunctionResult GetModifierPreAttack_BonusDamage(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Synergy_Ogre, m_vecEnrageBonus) == 0x850, "m_vecEnrageBonus");

// src: schema enum modifierfunction MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE (+0xc8); registered by FUN_2f3e70
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Synergy_Ogre::GetModifierPreAttack_BonusDamage(const CModifierParams& params)
{
    int32_t nStacks = GetStackCount();
    if (nStacks == 0)
        return 0.0f;
    return nStacks * GetSynergyLevelValue(m_vecEnrageBonus, GetSynergyLevel());
}
