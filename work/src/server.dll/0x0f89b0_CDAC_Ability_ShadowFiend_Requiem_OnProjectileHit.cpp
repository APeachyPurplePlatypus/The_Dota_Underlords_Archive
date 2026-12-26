// src: RTTI (.?AVCDAC_Ability_ShadowFiend_Requiem@@, vtable server.dll:0xd0f6c0 slot 255 +0x7f8);
//      str "Hero_Nevermore.RequiemOfSouls.Damage";
//      schema (work/schemas/server.dll.json: CDAC_Ability_ShadowFiend_Requiem sizeof 0x5d0, m_nFXIndex +0x5c8).
// Uses authentic shared DACProjectileHitInfo_t (source2/server_dac_ability_cast.h) and
// CDAC_Ability::OnProjectileHit override (source2/server_entities.h).
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_dac_ability_cast.h"
#include "source2/server_dac_particlemgr.h"
#include "include/dac_modifier_events.h"

class CDAC_Ability_ShadowFiend_Requiem : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_vecRadius;         // +0x538 src: str "radius"
    CUtlVector<int32_t> m_vecLineWidthStart; // +0x550 src: str "line_width_start"
    CUtlVector<int32_t> m_vecLineWidthEnd;   // +0x568 src: str "line_width_end"
    CUtlVector<int32_t> m_vecSpeed;          // +0x580 src: str "speed"
    CUtlVector<int32_t> m_vecDamage;         // +0x598 src: str "damage"
    CUtlVector<int32_t> m_vecLines;          // +0x5b0 src: str "lines"
    ParticleIndex_t m_nFXIndex;              // +0x5c8 src: schema m_nFXIndex

    bool OnProjectileHit(const DACProjectileHitInfo_t& info) override; // slot 255, server.dll:0x0f89b0 (397 B)
};
static_assert(offsetof(CDAC_Ability_ShadowFiend_Requiem, m_vecDamage) == 0x598, "m_vecDamage");
static_assert(offsetof(CDAC_Ability_ShadowFiend_Requiem, m_nFXIndex) == 0x5c8, "m_nFXIndex");
static_assert(sizeof(CDAC_Ability_ShadowFiend_Requiem) == 0x5d0, "CDAC_Ability_ShadowFiend_Requiem size");

// server.dll:0x0f89b0 (397 B)
bool CDAC_Ability_ShadowFiend_Requiem::OnProjectileHit(const DACProjectileHitInfo_t& info) {
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(info.m_hTarget));
    if (pTarget) {
        float flDamage = static_cast<float>(GetLevelSpecialValue(m_vecDamage, m_iLevel));
        FUN_2b65f0(GetAbilityCaster(this), pTarget, this, flDamage, 2, 0, 0);
        DACGameRules()->EmitSoundOnUnit(pTarget, true, "Hero_Nevermore.RequiemOfSouls.Damage", nullptr, false);
    }
    return false;
}
