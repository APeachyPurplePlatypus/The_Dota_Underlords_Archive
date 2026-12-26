// src: RTTI and strings; server.dll:0x17ce20, 0x17cd90 (OnCreated)

#include "../server.dll/include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"

class CDAC_Modifier_StormSpirit_3star : public CDAC_Modifier {
public:
    CModifierFunctionResult GainOverload(const CModifierParams& params); // src: server.dll:0x17ce20; guess: name

    int32_t m_nDamage;          // +0x840
    int32_t m_nAttackSpeedLoss; // +0x844
    float m_flSlowDuration;     // +0x848
    int32_t m_nCharges;         // +0x84c
};
static_assert(offsetof(CDAC_Modifier_StormSpirit_3star, m_nDamage) == 0x840, "CDAC_Modifier_StormSpirit_3star::m_nDamage offset");
static_assert(offsetof(CDAC_Modifier_StormSpirit_3star, m_nAttackSpeedLoss) == 0x844, "CDAC_Modifier_StormSpirit_3star::m_nAttackSpeedLoss offset");
static_assert(offsetof(CDAC_Modifier_StormSpirit_3star, m_flSlowDuration) == 0x848, "CDAC_Modifier_StormSpirit_3star::m_flSlowDuration offset");
static_assert(offsetof(CDAC_Modifier_StormSpirit_3star, m_nCharges) == 0x84c, "CDAC_Modifier_StormSpirit_3star::m_nCharges offset");

// Casting an ability that is not an item charges the next attacks. (Slot 214, declared IsPassive, is true only for CDAC_Item.)
CModifierFunctionResult CDAC_Modifier_StormSpirit_3star::GainOverload(const CModifierParams& params) {
    CDAC_NPC* pUnit = ToDACNPC(EntityFromHandle(params.hunit));
    if (pUnit && pUnit == LookupModifierParent(this)) {
        CDAC_Ability* pAbility = static_cast<CDAC_Ability*>(EntityFromHandle(params.hAbility));
        if (pAbility && !pAbility->IsItem()) {
            KeyValues kv("modifier_storm_spirit_overload");
            kv.AddInt("damage", m_nDamage);
            kv.AddInt("attack_speed_loss", m_nAttackSpeedLoss);
            kv.AddFloat("slow_duration", m_flSlowDuration);
            kv.AddInt("charges", m_nCharges);
            GetModifierParent(this)->AddNewModifier(GetModifierCaster(this), GetModifierAbility(this), "modifier_storm_spirit_overload", &kv, false);
            return 0.0f;
        }
    }
    return 0.0f;
}
