// src: RTTI CDAC_Enigma_MidnightPulse, server.dll vtable slot 245; str "enigma_midnight_pulse", "duration", "radius",
//      "damage_percent", "slow_percent", "%f %f %f", "position", "modifier_enigma_midnight_pulse"
#include "include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "include/dac_unit_origin.h"
#include "include/dac_ability_owner_handles.h"

#include "source2/shared_exact_utils_g16.h" // SharedVarArgs

class CDAC_Enigma_MidnightPulse : public CDAC_Ability {
public:
    void OnSpellStart() override;

    // named after the modifier key that each list fills
    CUtlVector<float> m_vecDuration;      // +0x538 "duration"
    CUtlVector<float> m_vecDamagePercent; // +0x550 "damage_percent"
    CUtlVector<int32_t> m_vecRadius;      // +0x568 "radius"
    CUtlVector<int32_t> m_vecSlowPercent; // +0x580 "slow_percent"

    CDAC_NPC* GetCastTarget() const { return ToDACNPC(EntityFromHandle(m_hCastTarget)); } // guess: name
};
static_assert(offsetof(CDAC_Enigma_MidnightPulse, m_vecSlowPercent) == 0x580, "m_vecSlowPercent");

// server.dll:0x10f190 (1,205 B)
void CDAC_Enigma_MidnightPulse::OnSpellStart()
{
    KeyValues kv("enigma_midnight_pulse");
    kv.SetFloat("duration", GetLevelSpecialValue(m_vecDuration, m_iLevel));
    kv.SetInt("radius", GetLevelSpecialValue(m_vecRadius, m_iLevel));
    kv.SetInt("damage_percent", static_cast<int>(GetLevelSpecialValue(m_vecDamagePercent, m_iLevel)));
    kv.SetInt("slow_percent", GetLevelSpecialValue(m_vecSlowPercent, m_iLevel));
    kv.SetString("position", SharedVarArgs("%f %f %f", UnitOrigin(GetCastTarget()).x, UnitOrigin(GetCastTarget()).y, UnitOrigin(GetCastTarget()).z));
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_enigma_midnight_pulse", &kv, false);
}
