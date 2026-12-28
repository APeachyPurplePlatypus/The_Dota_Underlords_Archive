// Dagon. src: RTTI CDAC_Item_Dagon; str "particles/items_fx/dagon.vpcf", "particles/items_fx/dagon_ti7.vpcf"
// The bodies of 0x0cae00 (FindUnits), 0x723500 and 0x725f60 come from the included sources: the shipped calls do not pass their unread parameters.
#include "server_particle_control_callers_ltcg.cpp"
#include "server_find_units_callers_ltcg.cpp"
#include "source2/dac_item_lists.h"
#include "../server.dll/include/dac_ability_move_parent.h"

// server.dll:0x25a7d0 (639 B, vtable slot 218): the first enemy whose health is below the trigger percentage
void* CDAC_Item_Dagon::FindBestTarget()
{
    CUtlVector<CDAC_NPC*> vecEnemies;
    vecEnemies = FindUnits(GetAbilityCaster(this)->m_iTeamNum, 2, 0, 0, vec3_invalid, FIND_ANY_ORDER);
    if (vecEnemies.Count() == 0)
        return nullptr;

    int nTriggerPercentage = GetLevelSpecialValue(m_vecHealthTriggerPercentage, m_iLevel);
    for (CDAC_NPC* pEnemy : vecEnemies) {
        if (GetHealthPercent(pEnemy) < nTriggerPercentage)
            return pEnemy;
    }
    return nullptr;
}

// server.dll:0x259df0 (2524 B, vtable slot 245): damages the target; with the defensive gem it heals the weakest ally by the same amount
void CDAC_Item_Dagon::OnSpellStart()
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(m_hCastTarget));
    if (!pTarget)
        return;

    int nDamage = GetLevelSpecialValue(m_vecAbilityDamage, m_iLevel);
    if (HasOffensiveGem())
        nDamage += GetLevelSpecialValue(m_vecOffensiveBonusDamage, m_iLevel);

    CUtlString strDamageParticle("particles/items_fx/dagon.vpcf");
    CUtlString strHealParticle("particles/items_fx/dagon_ti7.vpcf");

    CDAC_NPC* pCaster = GetAbilityCaster(this);
    const char* pszParticle = strDamageParticle.Get();
    ParticleIndex_t nDamageFX = GameParticleManager()->CreateParticle(pszParticle, 2, pCaster, nullptr, GetAbilityCaster(this));
    GameParticleManager()->SetParticleControlEnt(nDamageFX, 0, GetAbilityMoveParent(this), 5, "attach_attack1", UnitOrigin(GetAbilityMoveParent(this)));
    GameParticleManager()->SetParticleControlEnt(nDamageFX, 1, pTarget, 5, "attach_hitloc", UnitOrigin(pTarget));
    GameParticleManager()->SetParticleControl(nDamageFX.m_Data, 2, Vector(nDamage, nDamage, nDamage));
    GameParticleManager()->ReleaseParticleIndex(nDamageFX);

    if (HasDefensiveGem()) {
        CUtlVector<CDAC_NPC*> vecAllies;
        vecAllies = FindUnits(GetAbilityCaster(this)->m_iTeamNum, 1, 0, 0, vec3_invalid, FIND_ANY_ORDER);
        CDAC_NPC* pWeakest = nullptr;
        float flLowest = 1.0f;
        for (CDAC_NPC* pAlly : vecAllies) {
            if (static_cast<double>(pAlly->m_iHealth) / pAlly->GetMaxHealth() < flLowest) {
                pWeakest = pAlly;
                flLowest = static_cast<double>(pAlly->m_iHealth) / pAlly->GetMaxHealth();
            }
        }
        if (pWeakest) {
            DAC_HealUnit(pWeakest, nDamage, this, false, true, GetAbilityCaster(this));

            CDAC_NPC* pHealer = GetAbilityCaster(this);
            const char* pszHealParticle = strHealParticle.Get();
            ParticleIndex_t nHealFX = GameParticleManager()->CreateParticle(pszHealParticle, 2, pHealer, nullptr, GetAbilityCaster(this));
            GameParticleManager()->SetParticleControlEnt(nHealFX, 0, GetAbilityMoveParent(this), 5, "attach_attack1", UnitOrigin(GetAbilityMoveParent(this)));
            GameParticleManager()->SetParticleControlEnt(nHealFX, 1, pWeakest, 5, "attach_hitloc", UnitOrigin(pWeakest));
            GameParticleManager()->SetParticleControlEnt(nHealFX, 1, pWeakest, 5, "attach_hitloc", UnitOrigin(pWeakest));
            GameParticleManager()->SetParticleControl(nHealFX.m_Data, 2, Vector(nDamage, nDamage, nDamage));
            GameParticleManager()->ReleaseParticleIndex(nHealFX);
        }
    }

    FUN_2b65f0(GetAbilityCaster(this), pTarget, this, nDamage, 2, 0, 0);
}
