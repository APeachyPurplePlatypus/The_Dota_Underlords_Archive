// src: RTTI CDOTA_Modifier_Medusa_SplitShot (base CDAC_Modifier; vtable server.dll:0xcb13e0);
//      str "damage_modifier", "range", "extra_shots" (OnCreated server.dll:0x137b70)
// Modifier-function handlers of the class (registered by DeclareFunctions server.dll:0x137be0, vtable slot 75).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDOTA_Modifier_Medusa_SplitShot : public CDAC_Modifier {
public:
    int32_t m_nDamageModifier;                 // +0x840 str "damage_modifier"
    int32_t m_nRange;                          // +0x844 str "range"
    int32_t m_nExtraShots;                     // +0x848 str "extra_shots"
    CUtlVector<int16_t> m_vecSplitShotRecords; // +0x850 guess: indices (CDAC_AttackRecord::m_iRecord) of the extra shots in flight
    CModifierFunctionResult OnDeath(const CModifierParams& params);
    CModifierFunctionResult OnAttackRecordDestroy(const CModifierParams& params);
};
static_assert(offsetof(CDOTA_Modifier_Medusa_SplitShot, m_vecSplitShotRecords) == 0x850, "m_vecSplitShotRecords");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_DEATH (+0x600); registered by FUN_137be0
// server.dll:0x138500 (442 B)
CModifierFunctionResult CDOTA_Modifier_Medusa_SplitShot::OnDeath(const CModifierParams& params)
{
    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    CDAC_NPC* pUnit = ToDACNPC(EntityFromHandle(params.hunit));
    if (pUnit && pAttacker == LookupModifierCaster(this)) {
        int i = m_vecSplitShotRecords.Find(params.iRecord);
        if (i != -1)
            m_vecSplitShotRecords.Remove(i);
    }
    return 0.0f;
}

// src: schema enum modifierfunction MODIFIER_EVENT_ON_ATTACK_RECORD_DESTROY (+0x760); registered by FUN_137be0
// server.dll:0x1386c0 (163 B)
CModifierFunctionResult CDOTA_Modifier_Medusa_SplitShot::OnAttackRecordDestroy(const CModifierParams& params)
{
    int i = m_vecSplitShotRecords.Find(params.iRecord);
    if (i != -1)
        m_vecSplitShotRecords.Remove(i);
    return 0.0f;
}
