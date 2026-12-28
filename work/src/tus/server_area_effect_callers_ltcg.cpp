// src: RTTI CDAC_Ability_Dazzle_ShadowWave, CDAC_Modifier_RaiseZombiesAura, CDAC_Modifier_Lich_FrostShield, CDAC_Modifier_Treant_LeechSeed; particle, modifier and key names
// Functions that act on every unit found by FindUnitsInCellRange. The shipped code keeps registers over the calls of the small getters
// (0x0cc320, 0x2a4660), so their bodies stand here too.
#include "server_modifier_death_area_ltcg.cpp"
#include "server_particle_control_ent_body_ltcg.cpp"
#include "source2/dac_npc_modifiers.h"
#include "source2/mathlib/vector_inlines.h"
#include "../server.dll/include/dac_ability_owner_handles.h"
#include "../server.dll/include/dac_particle_control_value.h"

void AngleVectors(const QAngle& angles, Vector* forward, Vector* right, Vector* up); // server.dll:0xb88db0

// server.dll:0xcc320 (117 B, a leaf without .pdata, so it cannot have a row): the caster of an ability. guess: name
CDAC_NPC* CasterOfAbility(const CDAC_Ability* pAbility)
{
    return GetOwnerUnit(pAbility);
}

inline const QAngle& UnitAngles(const CDAC_NPC* pUnit)
{
    CGameSceneNode* pNode = pUnit->m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pNode);
    return pNode->m_angAbsRotation;
}

// Members as in 0x0d2670_CDAC_Ability_Spawn.cpp
class CDAC_Ability_Dazzle_ShadowWave : public CDAC_Ability {
public:
    void HealTarget(CDAC_NPC* pTarget); // guess: name

    int32_t m_iCurJumpCount;                // +0x538
    Vector m_vCurTargetLoc;                 // +0x53c
    CUtlVector<CHandle<CBaseEntity>> m_hHitEntities; // +0x548
    CUtlVector<int32_t> m_vecBounceRadius;  // +0x560
    CUtlVector<int32_t> m_vecDamageRadius;  // +0x578
    CUtlVector<int32_t> m_vecDamage;        // +0x590
    CUtlVector<int32_t> m_vecMaxTargets;    // +0x5a8
};
static_assert(offsetof(CDAC_Ability_Dazzle_ShadowWave, m_vecDamage) == 0x590, "m_vecDamage");

// server.dll:0x15af60 (1549 B). Heals the target and damages the enemies around it by the same amount.
void CDAC_Ability_Dazzle_ShadowWave::HealTarget(CDAC_NPC* pTarget)
{
    float flAmount = (float)GetLevelSpecialValue(m_vecDamage, m_iLevel);
    DAC_HealUnit(pTarget, flAmount, this, false, true, GetAbilityCaster(this));
    ParticleIndex_t nHealFX = GameParticleManager()->CreateParticle("particles/units/heroes/hero_dazzle/dazzle_shadow_wave_impact_heal.vpcf", 2, pTarget, nullptr, GetAbilityCaster(this));
    GameParticleManager()->SetParticleControlEnt(nHealFX, 0, pTarget, 5, "attach_hitloc", UnitOrigin(pTarget));
    GameParticleManager()->SetParticleControlEnt(nHealFX, 1, pTarget, 1, nullptr, vec3_invalid);
    GameParticleManager()->ReleaseParticleIndex(nHealFX);
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(GetAbilityCaster(this)->m_iTeamNum, UnitOrigin(pTarget), GetLevelSpecialValue(m_vecDamageRadius, m_iLevel), 2, 0x37, 0x4000010, FIND_ANY_ORDER);
    for (CDAC_NPC* pUnit : vecUnits) {
        FUN_2b65f0(CasterOfAbility(this), pUnit, this, flAmount, 1, 8, 0);
        Vector vecDirection;
        VectorSubtract(UnitOrigin(pUnit), UnitOrigin(pTarget), vecDirection);
        vecDirection.z = 0.0f;
        if (VectorNormalize(vecDirection) < 0.01f)
            AngleVectors(UnitAngles(pTarget), &vecDirection, nullptr, nullptr);
        ParticleIndex_t nDamageFX;
        CDAC_NPC* pCaster = CasterOfAbility(this);
        if (pUnit->m_iTeamNum != pCaster->m_iTeamNum) {
            nDamageFX = GameParticleManager()->CreateParticle("particles/units/heroes/hero_dazzle/dazzle_shadow_wave_impact_damage.vpcf", 2, pUnit, nullptr, pCaster);
            GameParticleManager()->SetParticleControlEnt(nDamageFX, 0, pUnit, 5, "attach_hitloc", UnitOrigin(pUnit));
            GameParticleManager()->SetParticleControl(nDamageFX.m_Data, 1, vecDirection);
            GameParticleManager()->SetParticleControlEnt(nDamageFX, 2, pUnit, 1, nullptr, vec3_invalid);
        }
        GameParticleManager()->ReleaseParticleIndex(nDamageFX);
    }
}

// The class of 0x292490
class CDAC_Modifier_RaiseZombiesAura : public CDAC_Modifier {
public:
    void OnIntervalThink() override;

    int32_t m_nUnread840;     // +0x840
    int32_t m_nHealPerSecond; // +0x844 guess: name
};

// server.dll:0x2924e0 (1101 B, slot 67). With the support upgrade of the item the tombstone heals the zombies next to it.
void CDAC_Modifier_RaiseZombiesAura::OnIntervalThink()
{
    const int k_nZombieUnitID = 120;
    const int k_nTombstoneItemID = 10168; // items.vdacdefs: tombstone_new, as in 0x293a00
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return;
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(GetModifierParent(this)->m_iTeamNum, UnitOrigin(GetModifierParent(this)), 1, 1, 0x37, 0, FIND_ANY_ORDER);
    // `while` as in 0x26e5c0: the shipped code calls the parent getter also behind the third condition; a range-for expands it there. The spelling is
    // not proven to be Valve's.
    CDAC_NPC** ppUnit = vecUnits.begin();
    CDAC_NPC** ppEnd = vecUnits.end();
    while (ppUnit != ppEnd) {
        CDAC_NPC* pUnit = *ppUnit;
        if (pUnit->m_nUnitID == k_nZombieUnitID && HasSupportGem(k_nTombstoneItemID)) {
            DAC_HealUnit(pUnit, (float)m_nHealPerSecond, GetModifierAbility(this), false, true, GetParent());
            KeyValues kv("modifier_tombstone_particles");
            kv.AddInt("duration", 1);
            pUnit->AddNewModifier(GetParent(), GetModifierAbility(this), "modifier_tombstone_particles", &kv, false);
        }
        ++ppUnit;
    }
}

// The class of 0x306b40
class CDAC_Modifier_Lich_FrostShield : public CDAC_Modifier {
public:
    void OnIntervalThink() override;

    int32_t m_nRadius; // +0x840
};

// server.dll:0x306fe0 (1210 B, slot 67). Each pulse shows the ice around the unit and plays the damage sound on the enemies in range.
void CDAC_Modifier_Lich_FrostShield::OnIntervalThink()
{
    const float k_flCellSize = 128.0f;
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return;
    float flRadius = (float)m_nRadius * k_flCellSize + k_flCellSize * 0.5f;
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_lich/lich_ice_age_dmg.vpcf", 2, GetModifierParent(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetModifierParent(this), 5, "attach_hitloc", UnitOrigin(GetModifierParent(this)));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetModifierParent(this), 1, nullptr, vec3_invalid);
    SetParticleControlValue(nFXIndex, 2, Vector(flRadius, flRadius, flRadius));
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(GetModifierParent(this)->m_iTeamNum, UnitOrigin(GetModifierParent(this)), m_nRadius, 2, 0x37, 0, FIND_ANY_ORDER);
    for (CDAC_NPC* pUnit : vecUnits)
        DACGameRules()->EmitSoundOnUnit(pUnit, true, "Hero_Lich.IceAge.Damage", nullptr, false);
}

// Members as in 0x114820
class CDAC_Modifier_Treant_LeechSeed : public CDAC_Modifier {
public:
    void OnIntervalThink() override; // server.dll:0x114930
    CModifierFunctionResult OnDeath(const CModifierParams& params);

    int32_t m_nLeechDamage;     // +0x840
    float m_flDamageInterval;   // +0x844
    int32_t m_nRadius;          // +0x848
    int32_t m_nProjectileSpeed; // +0x84c
    int32_t m_nMovementSlow;    // +0x850
};

// server.dll:0x1152d0 (1654 B). When the unit dies, the seed jumps to the closest unit in range for the time that is left.
CModifierFunctionResult CDAC_Modifier_Treant_LeechSeed::OnDeath(const CModifierParams& params)
{
    CDAC_NPC* pDead = ToDACNPC(EntityFromHandle(params.hunit));
    if (pDead != GetModifierParent(this))
        return 0.0f;
    CUtlVector<CDAC_NPC*> vecUnits = FindUnitsInCellRange(GetModifierCaster(this)->m_iTeamNum, UnitOrigin(pDead), m_nRadius, 2, 0x37, 0, FIND_CLOSEST);
    if (vecUnits.Count() == 0)
        return 0.0f;
    CDAC_NPC* pTarget = vecUnits[0];
    KeyValues kv("modifier_treant_leech_seed");
    kv.SetFloat("duration", GetRemainingTime());
    kv.SetFloat("damage_interval", m_flDamageInterval);
    kv.SetInt("leech_damage", m_nLeechDamage);
    kv.SetInt("movement_slow", m_nMovementSlow);
    kv.SetInt("radius", m_nRadius);
    kv.SetInt("projectile_speed", m_nProjectileSpeed);
    pTarget->AddNewModifier(GetModifierCaster(this), GetModifierAbility(this), "modifier_treant_leech_seed", &kv, true);
    DACGameRules()->EmitSoundOnUnit(pTarget, true, "Hero_Treant.LeechSeed.Target", nullptr, false);
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_treant/treant_leech_seed.vpcf", 2, GetModifierCaster(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, GetModifierCaster(this), 5, "attach_attack1", vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 2, GetModifierCaster(this), 0, nullptr, vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, pTarget, 5, "attach_hitloc", vec3_invalid);
    GameParticleManager()->ReleaseParticleIndex(nFXIndex);
    return 0.0f;
}
