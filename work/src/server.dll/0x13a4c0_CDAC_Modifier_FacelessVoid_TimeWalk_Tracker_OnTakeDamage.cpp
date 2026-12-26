// src: RTTI CDAC_Modifier_FacelessVoid_TimeWalk_Tracker; str "item_armlet", "<NoAbilityName>"
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x13a4b0, vtable slot 75).
#include "include/dac_modifier_events.h"
#include "source2/server_abilities.h"
#include "source2/server_engine_entity_ops.h"

struct TimeWalkDamage_t { // guess: names; one hit that Time Walk can undo
    float m_flTime;
    float m_flDamage;
};

class CDAC_Modifier_FacelessVoid_TimeWalk_Tracker : public CDAC_Modifier {
public:
    CUtlVector<TimeWalkDamage_t> m_vecDamage; // +0x840 guess: name
    CModifierFunctionResult OnTakeDamage(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_FacelessVoid_TimeWalk_Tracker, m_vecDamage) == 0x840, "m_vecDamage");

// src: 0x18e770_CDAC_Modifier_Assassin_TemplarAssassin.cpp (same two inline helpers)
inline const char* GetAbilityName(const CDAC_Ability* pAbility)
{
    const char* pszName = nullptr;
    if (pAbility->m_pAbilityData) {
        pszName = pAbility->m_pAbilityData->m_pszAbilityName;
        if (!pszName)
            pszName = "";
    }
    return pszName ? pszName : "<NoAbilityName>";
}
inline bool NamesEqual(const char* a, const char* b)
{
    return a == b || Server_Strcmp(a, b) == 0;
}

// src: schema enum modifierfunction MODIFIER_EVENT_ON_TAKEDAMAGE; registered by server.dll:0x13a4b0
// server.dll:0x13a4c0 (677 B): remembers when and how much damage the unit took, without the health cost of Armlet
CModifierFunctionResult CDAC_Modifier_FacelessVoid_TimeWalk_Tracker::OnTakeDamage(const CModifierParams& params)
{
    if (EntityFromHandle(params.hunit) != GetModifierParent(this) || params.fDamage < 0.0f)
        return 0.0f;
    CBaseEntity* pInflictor = EntityFromHandle(params.inflictor);
    CDAC_Ability* pAbility = pInflictor ? dynamic_cast<CDAC_Ability*>(pInflictor) : nullptr;
    if (pAbility && NamesEqual(GetAbilityName(pAbility), "item_armlet"))
        return 0.0f;

    TimeWalkDamage_t hit;
    hit.m_flDamage = params.fDamage;
    hit.m_flTime = GetCurrentTime();
    m_vecDamage.AddToTail(hit);
    return 0.0f;
}
