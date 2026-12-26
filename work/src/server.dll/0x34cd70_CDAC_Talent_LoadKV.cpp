// src: RTTI CDAC_Talent (vtable slot 16, server.dll:0x34cd70); str "auto_apply_modifier", "modifier_name",
//      "apply_after_keywords", "affects_friendly_team", "affects_enemy_team", "affects_random_unit", "affects_underlord",
//      "affects_units_with_keyword".
// Reads the talent's optional auto-apply modifier settings from its item definition KeyValues.
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "../../include/source2/server_dac_talent.h"
#include "../../include/source2/tier1/keyvalues.h"
#include "../../include/source2/tier1/splitstring.h"

void CDAC_Talent::LoadKV()
{
    if (!m_pTalentKV || !m_pTalentKV->GetInt("auto_apply_modifier", 0))
        return;

    CUtlString strModifierName(m_pTalentKV->GetString("modifier_name", ""));
    if (strModifierName.IsEmpty())
        return;

    m_AutoApply.m_strAutoApplyModifierName = strModifierName;
    m_AutoApply.m_bApplyAfterKeywords = m_pTalentKV->GetInt("apply_after_keywords", 1) != 0;

    if (m_pTalentKV->FindKey("affects_friendly_team"))
        m_AutoApply.m_nAutoApplyTeam = 1;
    else if (m_pTalentKV->FindKey("affects_enemy_team"))
        m_AutoApply.m_nAutoApplyTeam = 2;

    m_AutoApply.m_bAffectsRandomUnit = m_pTalentKV->FindKey("affects_random_unit") != nullptr;
    m_AutoApply.m_bAffectsUnderlord = m_pTalentKV->FindKey("affects_underlord") != nullptr;

    if (KeyValues* pKeywords = m_pTalentKV->FindKey("affects_units_with_keyword")) {
        CSplitString keywords(pKeywords->GetString(nullptr, ""), ",");
        for (int i = 0; i < keywords.Count(); ++i)
            m_AutoApply.m_vecAffectedKeywords.AddToTail(FUN_230640(keywords[i]));
    }

    m_AutoApply.m_bAutoApplyModifier = true;
}
