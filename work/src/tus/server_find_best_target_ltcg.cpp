// src: RTTI CDAC_Ability_Broodmother_Spawn_Spiderlings, CDAC_Ability_Slardar_Amplify_Damage, CDAC_Ability_Abaddon_AphoticShield
//      (vtable slot 218); str "modifier_slardar_amplify_damage", "modifier_abaddon_aphotic_shield"
// Callers of FindUnits (0x0cae00) and FindUnitsInCellRange (0x0cb2d0). Both searches, the unit filter and the sort stand here with their real
// bodies, and the recorded callers in the included source pass the other argument values.
#include "server_dac_find_units_w5f_ltcg.cpp"
#include "source2/server_dac_ability_abaddon_aphotic_shield.h"

static const int k_nTeamFilterFriendly = 1;    // src: guess - value that the callers of FindUnits pass to search the own team
static const int k_nTeamFilterEnemy = 2;       // src: guess - value that the callers of FindUnits pass to search the other team
static const int k_nTypeFilterAny = 0x37;      // src: guess - value in the macOS callers; not read by the unit filter
static const int k_nNoFlagFilter = 0;          // src: guess - no unit is left out by a flag

class CDAC_Ability_Broodmother_Spawn_Spiderlings : public CDAC_Ability {
public:
    void* FindBestTarget() override;
};

// server.dll:0x149500 (755 B)
void* CDAC_Ability_Broodmother_Spawn_Spiderlings::FindBestTarget()
{
    CUtlVector<CDAC_NPC*> vecEnemies = FindUnits(
        GetAbilityCaster(this)->m_iTeamNum, k_nTeamFilterEnemy, k_nTypeFilterAny, k_nNoFlagFilter, vec3_invalid, FIND_ANY_ORDER);
    if (vecEnemies.Count() == 0)
        return nullptr;
    if (GetAbilityCaster(this)->GetCurrentEnemy() && CanCastOnTarget(GetAbilityCaster(this)->GetCurrentEnemy()))
        return GetAbilityCaster(this)->GetCurrentEnemy();
    return vecEnemies[0];
}

class CDAC_Ability_Slardar_Amplify_Damage : public CDAC_Ability {
public:
    void* FindBestTarget() override;
};

// server.dll:0xebb40 (655 B)
void* CDAC_Ability_Slardar_Amplify_Damage::FindBestTarget()
{
    CUtlVector<CDAC_NPC*> vecEnemies = FindUnits(
        GetAbilityCaster(this)->m_iTeamNum, k_nTeamFilterEnemy, k_nTypeFilterAny, k_nNoFlagFilter, vec3_invalid, FIND_ANY_ORDER);
    for (int i = vecEnemies.Count() - 1; i >= 0; --i) {
        if (vecEnemies[i]->m_pModifierManager->FindModifierByName("modifier_slardar_amplify_damage", nullptr))
            vecEnemies.Remove(i);
    }
    if (vecEnemies.Count() == 0)
        return nullptr;

    CDAC_NPC* pCurrentEnemy = GetAbilityCaster(this)->GetCurrentEnemy();
    if (CanCastOnTarget(pCurrentEnemy) && vecEnemies.HasElement(pCurrentEnemy))
        return pCurrentEnemy;
    return vecEnemies[0];
}

// server.dll:0x127250 (712 B)
void* CDAC_Ability_Abaddon_AphoticShield::FindBestTarget()
{
    CUtlVector<CDAC_NPC*> vecAllies = FindUnits(
        GetAbilityCaster(this)->m_iTeamNum, k_nTeamFilterFriendly, k_nTypeFilterAny, k_nNoFlagFilter, vec3_invalid, FIND_ANY_ORDER);
    if (vecAllies.Count() == 0)
        return nullptr;

    bool bAllowSummon = IsRegularSummon(vecAllies[0]);
    int nLowestPct = 100;
    CDAC_NPC* pBest = nullptr;
    for (CDAC_NPC* pAlly : vecAllies) {
        int nHealthPct = GetHealthPercent(pAlly);
        if (pAlly->m_pModifierManager->FindModifierByName("modifier_abaddon_aphotic_shield", nullptr))
            continue;
        if (nHealthPct >= nLowestPct)
            continue;
        if (!bAllowSummon && IsRegularSummon(pAlly))
            continue;
        pBest = pAlly;
        nLowestPct = nHealthPct;
    }
    return pBest;
}
