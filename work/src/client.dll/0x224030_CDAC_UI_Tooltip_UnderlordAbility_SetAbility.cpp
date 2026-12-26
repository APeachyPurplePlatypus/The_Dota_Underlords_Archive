// src: RTTI .?AVCDAC_UI_Tooltip_UnderlordAbility@@ (called by its show handler client.dll:0x2202a0); str "CooldownLabel",
//      "#dac_talent_cooldown", "ability_cooldown", "HasAbilityPerLevel", "Underlord%d"
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_ui_tooltip_underlord_ability.h"
#include "source2/dac_ability_data.h"
#include "source2/dac_client_player_lookup.h"
#include "source2/dac_game_manager.h"
#include "source2/econ_item_schema.h"
#include "source2/econ_item_view_styles.h"
#include "source2/tier1/fmtstr.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED // Vector / QAngle come from dac_client_simulation.h
#include "source2/color.h"
#include "source2/tier1/kv3.h"

// guess: names. Both set the dialog variables of an ability; the first tells whether it has values per level.
bool SetAbilityDialogVariables(const char* pszAbility, panorama::CPanel2D* pPanel, const CMsgPublicPlayerState* pPlayerState); // src: client.dll:0x6c9580
bool SetTalentDialogVariables(const CDACItemDefinition* pTalentDef, panorama::CPanel2D* pPanel, const CMsgPublicPlayerState* pPlayerState); // src: client.dll:0x6c9c50

// client.dll:0x224030
void CDAC_UI_Tooltip_UnderlordAbility::SetAbility(const char* pchAbility, PlayerSlot_t nPlayerSlot) {
    m_strAbility = pchAbility;
    m_nPlayerSlot = nPlayerSlot;
    const CMsgPublicPlayerState* pPlayerState = FindPublicPlayerState(nPlayerSlot);
    const DAC_AbilityData_t* pAbilityDef = g_pDACGameManager->FindAbilityDefinitionByName(pchAbility);
    if (!pAbilityDef)
        return;

    const int nCooldown = pAbilityDef->m_pKVData->GetMemberInt(CKV3MemberName(0xfec90d22, "cooldown"), 0);
    m_unUnderlordID = pAbilityDef->m_pKVData->GetMemberInt(CKV3MemberName(0x36b550c3, "underlord_id"), 0);

    panorama::CLabel* pCooldownLabel = static_cast<panorama::CLabel*>(m_pContents->FindChildInLayoutFileRequired("CooldownLabel"));
    pCooldownLabel->SetText(nCooldown == 0 ? "" : "#dac_talent_cooldown", 0);
    SetDialogVariable("ability_cooldown", nCooldown);

    const bool bHasAbilityPerLevel = SetAbilityDialogVariables(m_strAbility.Get(), this, pPlayerState);
    m_pPanel->SetHasClass("HasAbilityPerLevel", bHasAbilityPerLevel);
    m_pContents->SwitchClass("Underlord", CFmtStr("Underlord%d", m_unUnderlordID));

    if (pPlayerState) {
        for (uint32_t nTalent : pPlayerState->underlord_selected_talents()) {
            const CDACItemDefinition* pTalentDef = static_cast<const CDACItemDefinition*>(GetItemSchema()->GetItemDefinition(nTalent, false));
            if (pTalentDef && strcmp(pchAbility, pTalentDef->m_strTalentName.Get()) == 0)
                SetTalentDialogVariables(pTalentDef, this, pPlayerState);
        }
    }
}
