// src: RTTI CDAC_Modifier_Synergy_SpiritBrother (bases CDAC_Modifier_Synergy, CDAC_Modifier; vtable server.dll:0xddb668;
//      OnCreated slot 68 = 0x341c10)
// src: str "synergy_keyword", "damage", "bonus_damage", "disable_duration", "multiplier_2star", "multiplier_3star"
//      (OnCreated keys; per-level values read with the int parser FUN_20f210 / float parser FUN_20f080),
//      "Synergy_SpiritBrothers.Charged_%d" (0x343780, next to the store of the charged-effect particle index)
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "include/i2_dac_modifier_synergy.h"
#include "../../include/source2/server_dac_particlemgr.h"

class CDAC_Modifier_Synergy_SpiritBrother : public CDAC_Modifier_Synergy {
public:
    // src: schema enum modifierfunction MODIFIER_EVENT_ON_DEATH; registered at +0x600 by FUN_341da0
    CModifierFunctionResult OnDeath(const CModifierParams& params);

    CUtlVector<int32_t> m_vecDamage;         // +0x850 str "damage"
    CUtlVector<int32_t> m_vecBonusDamage;    // +0x868 str "bonus_damage"
    CUtlVector<float> m_vecDisableDuration;  // +0x880 str "disable_duration"
    CUtlVector<float> m_vecMultiplier2Star;  // +0x898 str "multiplier_2star"
    CUtlVector<float> m_vecMultiplier3Star;  // +0x8b0 str "multiplier_3star"
    bool m_bCharged;                         // +0x8c8 guess: set by 0x3436e0, gates the bonus in the
                                             //        DAMAGEOUTGOING handler 0x343230
    ParticleIndex_t m_nChargedParticle;      // +0x8cc guess: name; particle index (schema class ParticleIndex_t) created by
                                             //        0x343780 together with the "Synergy_SpiritBrothers.Charged_%d" sound
};
static_assert(offsetof(CDAC_Modifier_Synergy_SpiritBrother, m_vecMultiplier3Star) == 0x8b0, "+0x8b0");
static_assert(offsetof(CDAC_Modifier_Synergy_SpiritBrother, m_nChargedParticle) == 0x8cc, "+0x8cc");

// server.dll:0x341dd0 (231 B): when the parent dies, its charged effect ends (CGameParticleManager::DestroyParticle 0x722f50).
CModifierFunctionResult CDAC_Modifier_Synergy_SpiritBrother::OnDeath(const CModifierParams& params)
{
    if (ToDACNPC(EntityFromHandle(params.hunit)) != GetModifierParent(this))
        return 0.0f;
    g_pDACParticleManager->DestroyParticle(m_nChargedParticle, false);
    return 0.0f;
}
