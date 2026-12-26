// src: RTTI CDAC_Modifier_Synergy_SpiritBrother (bases CDAC_Modifier_Synergy, CDAC_Modifier; vtable server.dll:0xddb668;
//      OnCreated slot 68 = 0x341c10)
// src: str "synergy_keyword", "damage", "bonus_damage", "disable_duration", "multiplier_2star", "multiplier_3star"
//      (OnCreated keys), "modifier_voidspirit_spirit_delta_slam_ex"
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x341da0); class members as in
// work/src/server.dll/0x341dd0_CDAC_Modifier_Synergy_SpiritBrother_OnDeath.cpp.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "include/i2_dac_modifier_synergy.h"
#include "../../include/source2/server_dac_particlemgr.h"

class CDAC_Modifier_Synergy_SpiritBrother : public CDAC_Modifier_Synergy {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_DAMAGEOUTGOING_PERCENTAGE; registered at +0x1d8 by FUN_341da0
    CModifierFunctionResult GetModifierDamageOutgoing_Percentage(const CModifierParams& params);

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

// server.dll:0x298c50: finds a modifier by name on a unit's modifier manager (same declaration as
// Server_DACFindModifierByName in work/include/source2/server_dac_modifier_combat_ops.h).
CDAC_Modifier* FUN_298c50(CDAC_ModifierManager* pManager, const char* pszName, CDAC_NPC* pCaster);

// server.dll:0x343230 (243 B): while charged, a parent that carries the delta-slam modifier deals the per-level bonus damage
CModifierFunctionResult CDAC_Modifier_Synergy_SpiritBrother::GetModifierDamageOutgoing_Percentage(const CModifierParams& params)
{
    if (m_bCharged && FUN_298c50(GetModifierParent(this)->m_pModifierManager, "modifier_voidspirit_spirit_delta_slam_ex", nullptr))
        return (float)GetSynergyLevelValue(m_vecBonusDamage, GetSynergyLevel());
    return 0.0f;
}
