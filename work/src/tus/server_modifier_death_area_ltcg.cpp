// Handlers that damage or heal every unit found by FindUnitsInCellRange and call the parent getter of the modifier (0x2a4660) in the loop.
// Object build: the calls of 0x2a4660 and 0x0f2940 are expanded or, without the bodies, the compiler takes saved registers. The shipped code
// keeps r10 (and xmm3) over them, so it was compiled with both bodies known. The callers of FindUnitsInCellRange come from the included source.
#include "server_dac_find_units_in_cell_range_callers_ltcg.cpp"
#include "../server.dll/0x0ca640_UnitFilter.cpp"
#include "../server.dll/include/dac_modifier_handles.h"

// server.dll:0x2a4660 (86 B leaf)
CDAC_NPC* CDAC_Modifier::GetParent() const
{
    return GetModifierParent(this);
}

// server.dll:0x0f2940 (86 B leaf): the caster as a unit or null. guess: name
CDAC_NPC* Server_ModifierGetCasterHelper(CDAC_Modifier* pSelf)
{
    return GetModifierCaster(pSelf);
}

// src: RTTI CDAC_Modifier_HeartOfTarrasque; member names from the keys its OnCreated reads
class CDAC_Modifier_HeartOfTarrasque : public CDAC_Modifier {
public:
    CModifierFunctionResult OnDeath(const CModifierParams& params);

    int32_t m_nHealthBonus;           // +0x840 str "health_bonus"
    float m_flBonusHPRegen;           // +0x844 str "bonus_hp_regen"
    int32_t m_nBonusDamageMultiplier; // +0x848 str "bonus_damage_multiplier"
    int32_t m_nBonusDamageDivisor;    // +0x84c str "bonus_damage_divisor"
    int32_t m_nDeathHealthBonus;      // +0x850 str "death_health_bonus"
    int32_t m_nDeathHealthAoe;        // +0x854 str "death_heath_aoe"
    float m_flHealReceived;           // +0x858 guess: name
};
static_assert(offsetof(CDAC_Modifier_HeartOfTarrasque, m_nDeathHealthAoe) == 0x854, "m_nDeathHealthAoe");

// server.dll:0x26e5c0 (750 B)
CModifierFunctionResult CDAC_Modifier_HeartOfTarrasque::OnDeath(const CModifierParams& params)
{
    if (ToDACNPC(EntityFromHandle(params.hunit)) == GetModifierParent(this)
        && !HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED) && m_nDeathHealthBonus > 0) {
        CUtlVector<CDAC_NPC*> vecFriends = FindUnitsInCellRange(
            GetModifierCaster(this)->m_iTeamNum, EntityAbsOrigin(GetModifierCaster(this)), m_nDeathHealthAoe, 1, 0x37, 0, FIND_ANY_ORDER);
        // `while` is one natural spelling that gives the shipped calls of the two getters; it is not proven to be Valve's. Behind three conditions the
        // compiler expands them in a range-for. Found with an invented example (7 loop and condition variants).
        CDAC_NPC** ppFriend = vecFriends.begin();
        CDAC_NPC** ppEnd = vecFriends.end();
        while (ppFriend != ppEnd) {
            CDAC_NPC* pFriend = *ppFriend;
            FUN_2b6880(pFriend, (float)m_nDeathHealthBonus, GetParent(), false, true, Server_ModifierGetCasterHelper(this));
            ++ppFriend;
        }
    }
    return 0.0f;
}
