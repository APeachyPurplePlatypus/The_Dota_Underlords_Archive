// src: RTTI CDOTA_Modifier_Medusa_SplitShot (base CDAC_Modifier; vtable server.dll:0xcb13e0);
//      str "damage_modifier", "range", "extra_shots" (OnCreated server.dll:0x137b70);
//      str "Missing attack record is from CDOTA_Modifier_Medusa_SplitShot!"
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x137be0, vtable slot 75).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/server_dac_attack_records.h"

class CDOTA_Modifier_Medusa_SplitShot : public CDAC_Modifier {
public:
    int32_t m_nDamageModifier;   // +0x840 str "damage_modifier"
    int32_t m_nRange;            // +0x844 str "range"
    int32_t m_nExtraShots;       // +0x848 str "extra_shots"
    CModifierFunctionResult GetModifierDamageOutgoing_Percentage(const CModifierParams& params);
};
static_assert(offsetof(CDOTA_Modifier_Medusa_SplitShot, m_nDamageModifier) == 0x840, "m_nDamageModifier");

// src: schema enum modifierfunction MODIFIER_PROPERTY_DAMAGEOUTGOING_PERCENTAGE (+0x1d8); registered by FUN_137be0
// server.dll:0x138450 (176 B)
CModifierFunctionResult CDOTA_Modifier_Medusa_SplitShot::GetModifierDamageOutgoing_Percentage(const CModifierParams& params)
{
    if (params.iRecord > 0) {
        CDAC_AttackRecord* pRecord = g_DACAttackRecordManager.GetRecordByIndex(params.iRecord);
        if (!pRecord)
            Warning("Missing attack record is from CDOTA_Modifier_Medusa_SplitShot!\n");
        else if (pRecord->m_bTriggeredAttack)
            return (float)m_nDamageModifier;
    }
    return 0.0f;
}
