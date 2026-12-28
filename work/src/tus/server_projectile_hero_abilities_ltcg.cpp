// src: RTTI CDAC_ProjectileManager and the abilities named below; modifier, particle and sound names
// Two abilities whose hero flies as a linear projectile, with the function of the manager that ends the tracking projectiles on their way to it (0x2f23e0).
// The shipped calls do not pass the manager, a global object, nor the unread parameters of 0x2a2d00:
// the bodies are in this link as they were there. As an object 0x2f23e0 reads the vector through `this`, shipped from the global object.
#include "server_linear_projectile_callers_ltcg.cpp"
#include "server_remove_modifier_by_name_ltcg.cpp"
#include "source2/server_dac_attack_records.h"
#include "source2/server_entity_effects.h"
#include "../server.dll/include/h4_dac_board_cell.h"
#include "source2/dac_pathfinder.h"

// src: server.dll:0x2a5700 (ecx = modifierfunction, rdx = parameters): calls every handler of the event. guess: name
void DispatchModifierEvent(modifierfunction eEvent, const CModifierParams& params);

// server.dll:0x2f23e0 (805 B). guess: name, after MODIFIER_EVENT_ON_PROJECTILE_DODGE. Every dodgeable tracking projectile that flies to the unit loses its
// target; an attack that sent it fails as evaded.
void CDAC_ProjectileManager::ProjectileDodge(CEntityHandle hUnit)
{
    for (int i = 0; i < m_vecTracking.Count(); ++i) {
        DACTrackingProjectile* pProjectile = m_vecTracking[i];
        if (EntityFromHandle(pProjectile->m_hTarget) != EntityFromHandle(hUnit))
            continue;
        if (!pProjectile->m_bDodgeable)
            continue;
        CModifierParams params;
        SetHandlePartsFromEntity(params.htarget, EntityFromHandle(pProjectile->m_hTarget));
        params.bRangedAttack = pProjectile->m_bAttack;
        if (pProjectile->m_pAttackRecord)
            params.fDamage = pProjectile->m_pAttackRecord->m_flDamagePhysical;
        DispatchModifierEvent(MODIFIER_EVENT_ON_PROJECTILE_DODGE, params);
        if (pProjectile->m_pAttackRecord) {
            params.iRecord = pProjectile->m_pAttackRecord->m_iRecord;
            params.iFailType = DAC_ATTACK_RECORD_FAIL_TARGET_EVADED;
            SetHandlePartsFromEntity(params.hattacker, EntityFromHandle(pProjectile->m_pAttackRecord->m_hSource));
            DispatchModifierEvent(MODIFIER_EVENT_ON_ATTACK_FAIL, params);
        }
        pProjectile->m_hTarget = CEntityHandle();
        pProjectile->m_bDodged = true;
    }
}

class CDAC_Ability_Morphling_Waveform : public CDAC_Ability {
public:
    void OnSpellStart() override;

    int32_t m_nProjectileID;           // +0x538 (schema)
    Vector m_vProjectileLocation;      // +0x53c (schema)
    CEntityHandle m_hHitHero;          // +0x548 (schema)
    CUtlVector<int32_t> m_vecSpeed;    // +0x550 guess: name
    CUtlVector<int32_t> m_vecWidth;    // +0x568 guess: name
    CUtlVector<int32_t> m_vecUnk580;   // +0x580 not read here
    CUtlVector<int32_t> m_vecUnk598;   // +0x598 not read here
};

// server.dll:0xe2820 (2189 B, slot 245). The unit turns into the projectile: hidden until it arrives, its target cell reserved.
void CDAC_Ability_Morphling_Waveform::OnSpellStart()
{
    m_hHitHero = CEntityHandle();
    CDAC_NPC* pCaster = GetAbilityCaster(this);
    if (!pCaster)
        return;

    g_DACProjectileManager.DestroyLinearProjectile(m_nProjectileID);
    RemoveModifierByName(GetOwnerUnit(this)->m_pModifierManager, "modifier_morphling_waveform");
    RemoveEffects(GetOwnerUnit(this), EF_NODRAW);
    m_vProjectileLocation = UnitOrigin(pCaster);

    int32_t nWidth = GetLevelSpecialValue(m_vecWidth, m_iLevel);
    int32_t nSpeed = GetLevelSpecialValue(m_vecSpeed, m_iLevel);
    Vector vecTarget = m_vCastPosition;
    Vector vecDirection;
    VectorSubtract(vecTarget, UnitOrigin(pCaster), vecDirection);
    vecDirection.z = 0.0f;
    float flDistance = VectorNormalize(vecDirection);
    if (flDistance < 0.01f)
        AngleVectors(UnitAngles(pCaster), &vecDirection, nullptr, nullptr);
    float flSpeed = (float)nSpeed;
    Vector vecVelocity;
    VectorScale(vecDirection, flSpeed, vecVelocity);
    float flTravelDistance = (vecTarget - UnitOrigin(pCaster)).Length2D();

    KeyValues kv("modifier_morphling_waveform");
    pCaster->AddNewModifier(pCaster, this, "modifier_morphling_waveform", &kv, false);
    ReserveCellForUnit(pCaster, vecTarget, flDistance / flSpeed);

    DACLinearProjectileInfo_t info;
    info.m_pszEffectName = "particles/units/heroes/hero_morphling/morphling_waveform.vpcf";
    info.m_pAbility = this;
    info.m_vSpawnOrigin = UnitOrigin(pCaster);
    info.m_vVelocity = vecVelocity;
    info.m_flDistance = flTravelDistance;
    info.m_flStartRadius = (float)nWidth;
    info.m_flEndRadius = (float)nWidth;
    SetHandlePartsFromEntity(info.m_hSource, pCaster);
    info.m_nTargetTeam = 2;
    info.m_nTargetType = 0x13;
    info.m_nTargetFlags = 0x4000000;
    info.m_bHasFrontalCone = false;
    m_nProjectileID = g_DACProjectileManager.CreateLinearProjectile(info);

    AddEffects(GetOwnerUnit(this), EF_NODRAW);
    DACGameRules()->EmitSoundOnUnit(GetAbilityCaster(this), true, "Hero_Morphling.Waveform", nullptr, false);
    CEntityHandle hCaster;
    SetHandlePartsFromEntity(hCaster, pCaster);
    g_DACProjectileManager.ProjectileDodge(hCaster);
}


// as in server_dac_find_units_w5a_ltcg.cpp
static inline DACBoardPosition_t ToBoardPosition(DACBoardCell_t cell)
{
    DACBoardPosition_t pos;
    pos.x = cell.m_nRow;
    pos.y = cell.m_nColumn;
    return pos;
}

class CDAC_Ability_Storm_Spirit_Ball_Lightning : public CDAC_Ability {
public:
    void OnSpellStart() override;

    int32_t m_nProjectileID;           // +0x538 (schema)
    Vector m_vProjectileLocation;      // +0x53c (schema)
    CEntityHandle m_hHitHero;          // +0x548 (schema)
    DACBoardPosition_t m_startCell;    // +0x54c guess: name; the cell the unit left
    CUtlVector<int32_t> m_vecSpeed;    // +0x558 guess: name
    CUtlVector<int32_t> m_vecWidth;    // +0x570 guess: name
    CUtlVector<int32_t> m_vecUnk588;   // +0x588 .. +0x5b8 not read here
    CUtlVector<int32_t> m_vecUnk5a0;
    CUtlVector<int32_t> m_vecUnk5b8;
};

// server.dll:0x15e290 (2455 B, slot 245; not matching, 4 forms). The unit turns into the projectile: hidden until it arrives, its target cell reserved.
void CDAC_Ability_Storm_Spirit_Ball_Lightning::OnSpellStart()
{
    m_hHitHero = CEntityHandle();
    CDAC_NPC* pCaster = GetAbilityCaster(this);
    if (!pCaster)
        return;

    g_DACProjectileManager.DestroyLinearProjectile(m_nProjectileID);
    RemoveModifierByName(GetOwnerUnit(this)->m_pModifierManager, "modifier_storm_spirit_ball_lightning");
    RemoveEffects(GetOwnerUnit(this), EF_NODRAW);
    m_vProjectileLocation = UnitOrigin(pCaster);

    int32_t nWidth = GetLevelSpecialValue(m_vecWidth, m_iLevel);
    int32_t nSpeed = GetLevelSpecialValue(m_vecSpeed, m_iLevel);
    Vector vecTarget = m_vCastPosition;
    Vector vecDirection;
    VectorSubtract(vecTarget, UnitOrigin(pCaster), vecDirection);
    vecDirection.z = 0.0f;
    float flDistance = VectorNormalize(vecDirection);
    if (flDistance < 0.01f)
        AngleVectors(UnitAngles(pCaster), &vecDirection, nullptr, nullptr);
    float flSpeed = (float)nSpeed;
    Vector vecVelocity;
    VectorScale(vecDirection, flSpeed, vecVelocity);
    float flTravelDistance = (vecTarget - UnitOrigin(pCaster)).Length2D();

    KeyValues kv("modifier_storm_spirit_ball_lightning");
    pCaster->AddNewModifier(pCaster, this, "modifier_storm_spirit_ball_lightning", &kv, false);
    ReserveCellForUnit(pCaster, vecTarget, flDistance / flSpeed);
    m_startCell = ToBoardPosition(WorldToBoardCell(UnitOrigin(pCaster)));

    DACLinearProjectileInfo_t info;
    info.m_pszEffectName = nullptr;
    info.m_pAbility = this;
    info.m_vSpawnOrigin = UnitOrigin(pCaster);
    info.m_vVelocity = vecVelocity;
    info.m_flDistance = flTravelDistance;
    info.m_flStartRadius = (float)nWidth;
    info.m_flEndRadius = (float)nWidth;
    SetHandlePartsFromEntity(info.m_hSource, pCaster);
    info.m_nTargetTeam = 2;
    info.m_nTargetType = 0x13;
    info.m_nTargetFlags = 0x4000000;
    info.m_bHasFrontalCone = false;
    m_nProjectileID = g_DACProjectileManager.CreateLinearProjectile(info);

    AddEffects(GetOwnerUnit(this), EF_NODRAW);
    DACGameRules()->EmitSoundOnUnit(GetAbilityCaster(this), true, "Hero_StormSpirit.BallLightning", nullptr, false);
    CEntityHandle hCaster;
    SetHandlePartsFromEntity(hCaster, pCaster);
    g_DACProjectileManager.ProjectileDodge(hCaster);
}
