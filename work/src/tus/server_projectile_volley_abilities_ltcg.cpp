// src: RTTI and schema of the abilities named below; particle and sound names; public SDK utlvector.h
// An ability that sends one tracking projectile to every unit in range. The shipped calls of CreateTrackingProjectile (0x2ef230) do not pass the manager,
// a global object, and registers are kept over the calls of FindUnitsInCellRange and 0x0cc320: all these bodies were known, as in this link.
#include "server_area_effect_callers_ltcg.cpp"
#include "server_tracking_projectile_ltcg.cpp"

// server.dll:0x107530 (1305 B, slot 245)
void CDAC_QueenOfPain_ScreamOfPain::OnSpellStart()
{
    int32_t nRadius = GetLevelSpecialValue(m_vecRadius, m_iLevel);
    CUtlVector<CDAC_NPC*> vecEnemies = FindUnitsInCellRange(GetAbilityCaster(this)->m_iTeamNum, UnitOrigin(GetAbilityCaster(this)), nRadius, 2, 0x37, 0x4000000, FIND_ANY_ORDER);
    DACTrackingProjectileInfo_t info;
    info.m_pAbility = this;
    info.m_pszEffectName = "particles/units/heroes/hero_queenofpain/queen_scream_of_pain.vpcf";
    info.m_nSpeed = GetLevelSpecialValue(m_vecProjectileSpeed, m_iLevel);
    SetHandleFromEntity(info.m_hSource, GetAbilityCaster(this));
    info.m_bDodgeable = false;
    for (CDAC_NPC* pEnemy : vecEnemies) {
        SetHandleFromEntity(info.m_hTarget, pEnemy);
        g_DACProjectileManager.CreateTrackingProjectile(info);
    }
    ParticleIndex_t nCasterFX = GameParticleManager()->CreateParticle("particles/units/heroes/hero_queenofpain/queen_scream_of_pain_owner.vpcf", 1, GetAbilityCaster(this));
    GameParticleManager()->ReleaseParticleIndex(nCasterFX);
    DACGameRules()->EmitSoundOnUnit(GetAbilityCaster(this), true, "Hero_QueenOfPain.ScreamOfPain", nullptr, false);
}
