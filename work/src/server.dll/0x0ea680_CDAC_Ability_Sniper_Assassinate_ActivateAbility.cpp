// src: RTTI (.?AVCDAC_Ability_Sniper_Assassinate@@, vtable server.dll:0xd14bd8 slot 123 -> server.dll:0x0ea680, 162 B);
//      schema (work/schemas/server.dll.json: CDAC_Ability_Sniper_Assassinate sizeof 0x5d8, base CDAC_Ability 0x538).
// Canonical recipe: game (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src).
#include "source2/server_abilities.h"

class CDAC_Ability_Sniper_Assassinate : public CDAC_Ability {
public:
    void ActivateAbility();   // slot 123, server.dll:0x0ea680 (162 B)
    void RefreshCastTarget(); // src: guess - server.dll:0x0ea3f0 updates m_hCastTarget

    CUtlVector<int32_t> m_vecDamage;             // +0x538 src: ability key "damage"
    CUtlVector<int32_t> m_vecRadius;             // +0x550 src: ability key "radius"
    CUtlVector<int32_t> m_vecProjectileSpeed;    // +0x568 src: ability key "projectile_speed"
    CUtlVector<int32_t> m_vecTooltipRange;       // +0x580 src: ability key "tooltip_range"
    CUtlVector<float> m_vecTotalCastTimeTooltip; // +0x598 src: ability key "total_cast_time_tooltip"
    CUtlVector<int32_t> m_vecCritBonus;          // +0x5b0 src: ability key "crit_bonus"
    CHandle<CBaseEntity> m_hTarget;              // +0x5c8 src: schema m_hTarget
    int32_t m_iIndex;                            // +0x5cc src: schema m_iIndex
    uint64_t m_nRadius;                          // +0x5d0 src: schema radius
};
static_assert(offsetof(CDAC_Ability_Sniper_Assassinate, m_hTarget) == 0x5c8, "CDAC_Ability_Sniper_Assassinate::m_hTarget");
static_assert(sizeof(CDAC_Ability_Sniper_Assassinate) == 0x5d8, "CDAC_Ability_Sniper_Assassinate size");

// src: guess - same activation sequence as CDAC_Ability_Underlord::ActivateAbility / CDAC_Ability_Hobgen_Explosivo::ActivateAbility,
// followed by a cast target refresh (server.dll:0x0ea3f0).
void CDAC_Ability_Sniper_Assassinate::ActivateAbility() {
    void (*pfnReset)(CBaseEntity*);
    memcpy(&pfnReset, &m_pfnThink, sizeof(pfnReset));
    if (pfnReset) {
        pfnReset(this);
    }
    float flCurTime;
    if (!gpGlobals) {
        flCurTime = 0.0f;
    } else {
        flCurTime = gpGlobals->GetCurTime();
    }
    DAC_BaseEntity_SetThink(this, DAC_Ability_ThinkCallback, flCurTime, 0xa8d44694u, nullptr);
    if (gpGlobals->m_nTickCount >= g_pDACGameRulesAbilities->m_nCombatStartTick) {
        OnCombatThink();
    }
    RefreshCastTarget();
}
