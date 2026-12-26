// src: RTTI (.?AVCDAC_Ability_Sniper_Assassinate@@, vtable server.dll:0xd14bd8 slot 243 -> 0x0eada0);
//      str "Ability.AssassinateLoad" @ 0xd23158;
//      schema (work/schemas/server.dll.json: CDAC_Ability_Sniper_Assassinate sizeof 0x5d8, base CDAC_Ability 0x538).
// Canonical recipe: game (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src).
#include "include/gm1_dac_entity_lookup.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_dac_gamerules_w20.h"
#include "source2/server_dac_modifier_jull_happyhour.h"

class CDAC_Ability_Sniper_Assassinate : public CDAC_Ability {
public:
    // src: guess - server.dll:0x0ea7e0 applies or removes "modifier_sniper_assassinate" on pTarget
    void ApplyAssassinateTargetModifier(bool bApply, CDAC_NPC* pTarget);
    void OnAbilityPhaseStart() override; // slot 243 (+0x798): server.dll:0x0eada0 (274 B)

    CUtlVector<int32_t> m_vecDamage;            // +0x538 src: ability key "damage"
    CUtlVector<int32_t> m_vecRadius;            // +0x550 src: ability key "radius"
    CUtlVector<int32_t> m_vecProjectileSpeed;   // +0x568 src: ability key "projectile_speed"
    CUtlVector<int32_t> m_vecTooltipRange;      // +0x580 src: ability key "tooltip_range"
    CUtlVector<float> m_vecTotalCastTimeTooltip; // +0x598 src: ability key "total_cast_time_tooltip"
    CUtlVector<int32_t> m_vecCritBonus;         // +0x5b0 src: ability key "crit_bonus"
    CHandle<CBaseEntity> m_hTarget;             // +0x5c8 src: schema m_hTarget
    int32_t m_iIndex;                           // +0x5cc src: schema m_iIndex
    uint64_t m_nRadius;                         // +0x5d0 src: schema radius
};
static_assert(offsetof(CDAC_Ability_Sniper_Assassinate, m_hTarget) == 0x5c8, "CDAC_Ability_Sniper_Assassinate::m_hTarget");
static_assert(sizeof(CDAC_Ability_Sniper_Assassinate) == 0x5d8, "CDAC_Ability_Sniper_Assassinate size");

// server.dll:0x0eada0 (274 B)
void CDAC_Ability_Sniper_Assassinate::OnAbilityPhaseStart() {
    ApplyAssassinateTargetModifier(true, DACJullHappyHourDetail::LookupModifierDACNPC(m_hCastTarget));
    DACGameRules()->EmitSoundOnUnit(GetAbilityCaster(this), true, "Ability.AssassinateLoad", nullptr, false);
}
