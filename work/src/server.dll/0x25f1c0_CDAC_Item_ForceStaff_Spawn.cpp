// src: RTTI (.?AVCDAC_Item_ForceStaff@@ in server.dll, COL off=0x0);
//      str ("push_length", "defensive_charges", "offensive_damage", "support_stun",
//           "defensive_charge_cooldown", "defensive_cooldown", "cooldown", "speed");
//      schema (work/schemas/server.dll.json: CDAC_Item_ForceStaff 0x618, base CDAC_Item 0x578).
// Reconstructed Source 2 server CDAC_Item_ForceStaff::Spawn (server.dll:0x25f1c0, 913 B).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/dac_ability_item_dtors.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/dac_ability_special_loads.h"

// server.dll:0x25f1c0 (913 B)
void CDAC_Item_ForceStaff::Spawn(const CEntityKeyValues* pKeyValues) {
    CDAC_Item::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "push_length", reinterpret_cast<CUtlVector<int32_t>&>(m_vecSpecial[0]));
    LoadAbilitySpecial(*this, "defensive_charges", reinterpret_cast<CUtlVector<int32_t>&>(m_vecSpecial[1]));
    LoadAbilitySpecial(*this, "offensive_damage", reinterpret_cast<CUtlVector<int32_t>&>(m_vecSpecial[3]));
    LoadAbilitySpecial(*this, "support_stun", reinterpret_cast<CUtlVector<float>&>(m_vecSpecial[4]));
    LoadAbilitySpecial(*this, "defensive_charge_cooldown", reinterpret_cast<CUtlVector<float>&>(m_vecSpecial[2]));
    if (HasDefensiveGem()) {
        LoadAbilitySpecial(*this, "defensive_cooldown", m_vecCooldown);
    } else {
        LoadAbilitySpecial(*this, "cooldown", m_vecCooldown);
    }
    LoadAbilitySpecial(*this, "speed", reinterpret_cast<CUtlVector<int32_t>&>(m_vecSpecial[5]));
}
