// src: RTTI CDAC_Ability_Hobgen_AirStrike, server.dll vtable slot 245; str "modifier_hobgen_airstrike", "delay", "fire_duration",
//      "damage", "strikes", "range", "<NoAbilityName>"
#include "include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_abilities.h"
#include "include/dac_ability_owner_handles.h"

// src: 0x13a4c0_CDAC_Modifier_FacelessVoid_TimeWalk_Tracker_OnTakeDamage.cpp (same inline helper)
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

class CDACUnitSpeech; // guess: name; the object at server.dll:0x11f00c8 that 0x332ed0 works on
extern CDACUnitSpeech g_UnitSpeech;
// src: server.dll:0x332ed0 builds a criteria set that starts with "Concept". guess: parameter names; every use here passes 0 as the third
void FUN_332ed0(CDACUnitSpeech* pSpeech, CDAC_NPC* pUnit, CDAC_NPC* pOther, const char* pszAbilityName);

class CDAC_Ability_Hobgen_AirStrike : public CDAC_Ability {
public:
    void OnSpellStart() override;

    // named after the modifier key that each list fills
    CUtlVector<float> m_vecDelay;        // +0x538 "delay"
    CUtlVector<float> m_vecFireDuration; // +0x550 "fire_duration"
    CUtlVector<int32_t> m_vecDamage;     // +0x568 "damage"
    CUtlVector<int32_t> m_vecStrikes;    // +0x580 "strikes"
    CUtlVector<int32_t> m_vecRange;      // +0x598 "range"
};
static_assert(offsetof(CDAC_Ability_Hobgen_AirStrike, m_vecRange) == 0x598, "m_vecRange");

// server.dll:0x392470 (1,046 B)
void CDAC_Ability_Hobgen_AirStrike::OnSpellStart()
{
    KeyValues kv("modifier_hobgen_airstrike");
    kv.SetFloat("delay", GetLevelSpecialValue(m_vecDelay, m_iLevel));
    kv.SetFloat("fire_duration", GetLevelSpecialValue(m_vecFireDuration, m_iLevel));
    kv.SetInt("damage", GetLevelSpecialValue(m_vecDamage, m_iLevel));
    kv.SetInt("strikes", GetLevelSpecialValue(m_vecStrikes, m_iLevel));
    kv.SetInt("range", GetLevelSpecialValue(m_vecRange, m_iLevel));
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_hobgen_airstrike", &kv, false);
    FUN_332ed0(&g_UnitSpeech, GetAbilityCaster(this), nullptr, GetAbilityName(this));
}
