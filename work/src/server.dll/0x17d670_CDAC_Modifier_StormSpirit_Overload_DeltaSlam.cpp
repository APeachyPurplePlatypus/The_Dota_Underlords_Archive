// src: RTTI CDAC_Modifier_StormSpirit_Overload (base CDAC_Modifier);
//      schema enum modifierfunction MODIFIER_EVENT_ON_DELTA_SLAM_UNIT_HIT (+0x680, 0x17d670, 310 B),
//      registered by DeclareFunctions (0x17d930).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-

#include "include/dac_modifier_events.h"
#include "include/dac_modifier_caster_handle.h"

// src: guess - two-read unit lookup (same pattern as GetCasterUnit in include/dac_modifier_caster_handle.h)
inline CDAC_NPC* UnitFromHandleChecked(const CBaseHandle& handle)
{
    if (!CasterEntityOfHandle(handle))
        return nullptr;
    return ToDACNPC(CasterEntityOfHandle(handle));
}

class CDAC_Modifier_StormSpirit_Overload : public CDAC_Modifier {
public:
    int32_t m_nOverloadDamage;   // +0x840 // src: guess - damage value populated in OnCreated
    int32_t m_nRemainingCharges; // +0x844 // src: guess - charge count decremented in OnDeltaSlamFinished

    void ApplyOverloadToTarget(CDAC_NPC* pTarget); // src: guess - server.dll:0x17d960
    CModifierFunctionResult OnDeltaSlamUnitHit(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_StormSpirit_Overload, m_nRemainingCharges) == 0x844, "m_nRemainingCharges");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_DELTA_SLAM_UNIT_HIT (+0x680); server.dll:0x17d670 (310 B)
CModifierFunctionResult CDAC_Modifier_StormSpirit_Overload::OnDeltaSlamUnitHit(const CModifierParams& params)
{
    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    if (pAttacker && pAttacker == GetModifierParent(this)) {
        CDAC_NPC* pTarget = UnitFromHandleChecked(params.htarget);
        if (pTarget) {
            ApplyOverloadToTarget(pTarget);
        }
    }
    return 0.0f;
}
