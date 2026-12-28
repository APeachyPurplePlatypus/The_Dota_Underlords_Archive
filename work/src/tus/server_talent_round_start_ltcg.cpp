// src: RTTI CDAC_Talent, CRandomManaStartCombatTalent (slot 4, server.dll vtable 0xde5318); str "mana_grant"
// Two more callers of FindUnits (0x0cae00) beside the recorded callers of the included source.
#include "server_dac_find_units_w5f_ltcg.cpp"
#include "source2/server_dac_talent_factory.h"

static const int k_nBothTeams = 3;                 // src: TalentAutoApply_t::m_nAutoApplyTeam, bits friendly 1 and enemy 2
static const int k_nHeroTypeFilter = 0x37;         // guess: name, the value of the other callers; shipped callers do not pass it
static const int k_nManaGrantFlagFilter = 0x10;    // guess: name
static const int k_nFirstCombatTeam = 2;
static const int k_nLastCombatTeam = 3;
static const float k_flPercentToFraction = 0.01f;

// server.dll:0x34d050 (485 B)
void CDAC_Talent::ChooseRandomAffectedUnit(int32_t nTeam)
{
    if (!m_pTalentKV || !m_AutoApply.m_bAutoApplyModifier)
        return;
    m_AutoApply.m_vecAffectedEntIndices.Purge();
    if (!m_AutoApply.m_bAffectsRandomUnit)
        return;
    CUtlVector<CDAC_NPC*> vecUnits = FindUnits(nTeam, m_AutoApply.m_nAutoApplyTeam, k_nHeroTypeFilter, 0, vec3_invalid, FIND_ANY_ORDER);
    if (vecUnits.Count() > 0) {
        int32_t nEntIndex = vecUnits[0]->m_nEntIndex;
        m_AutoApply.m_vecAffectedEntIndices.AddToTail(nEntIndex);
    }
}

// server.dll:0x351690 (345 B): one unit of each team starts the combat with mana
void CRandomManaStartCombatTalent::OnRoundStart(int32_t nTeam)
{
    m_nTeam = nTeam;
    ChooseRandomAffectedUnit(nTeam);
    CUtlVector<CDAC_NPC*> vecUnits = FindUnits(nTeam, k_nBothTeams, k_nHeroTypeFilter, k_nManaGrantFlagFilter, vec3_invalid, FIND_ANY_ORDER);
    for (int nCombatTeam = k_nFirstCombatTeam; nCombatTeam <= k_nLastCombatTeam; ++nCombatTeam) {
        for (CDAC_NPC* pUnit : vecUnits) {
            if (pUnit->m_iTeamNum != nCombatTeam)
                continue;
            int nMana = (int)(m_pTalentKV->GetInt("mana_grant") * k_flPercentToFraction * pUnit->m_flMaxMana);
            FUN_2b4580(pUnit, (float)nMana);
            break;
        }
    }
}
