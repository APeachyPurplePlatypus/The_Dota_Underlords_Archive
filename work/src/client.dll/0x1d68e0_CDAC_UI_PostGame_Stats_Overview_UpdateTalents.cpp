// src: str "PlayerAvatar", "dac_underlord_picker_%d_build_%d_title", "build_title", "AbilitySnippet", "HasTalents" (client.dll:0x1d68e0)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include "source2/client_ui_postgame_stats_overview.h"
#include "source2/client_dac_ui_player_avatar.h"
#include "source2/client_ui_notification_items.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"
#include "source2/dac_shareddefs.h"
#include "source2/econ_item_schema.h"
#include "source2/econ_item_view_styles.h"
#include "source2/tier1/fmtstr.h"

// guess: name. Sets the dialog variables of an ability ("ability_name", the values per level); true when it has values per level.
bool SetAbilityDialogVariables(const char* pszAbility, panorama::CPanel2D* pPanel, const class CMsgPublicPlayerState* pPlayerState); // src: client.dll:0x6c9580

// client.dll:0x1d68e0
void CDAC_UI_PostGame_Stats_Overview::UpdateTalents() {
    m_pTalents->m_pPanel->RemoveAndDeleteChildren();

    CDAC_UI_PlayerAvatar* pAvatar = static_cast<CDAC_UI_PlayerAvatar*>(FindChildInLayoutFileRequired("PlayerAvatar"));
    UnderlordID_t underlordID;
    underlordID.m_Value = m_Stats.underlord_id();
    pAvatar->SetUnderlord(underlordID, 0, 0);

    const UnderlordBuild_t* pBuild = g_pDACGameManager->FindUnderlordBuild(m_Stats.underlord_id(), m_Stats.underlord_build_id());
    CFmtStr strTitle("dac_underlord_picker_%d_build_%d_title", m_Stats.underlord_id(), m_Stats.underlord_build_id());
    SetDialogVariableLocString("build_title", strTitle);

    if (pBuild && pBuild->m_vecTalents.Count() > 0) {
        const int nItemDefIndex = pBuild->m_vecTalents[0].m_nItemDefIndex;
        const CDACItemDefinition* pTalentDef = static_cast<const CDACItemDefinition*>(GetItemSchema()->GetItemDefinition(nItemDefIndex, false));
        if (pTalentDef && pTalentDef->m_bIsTalent) {
            const char* pszAbility = pTalentDef->m_strTalentAbility.Get();
            if (m_pTalents) {
                m_pTalents->m_pPanel->RemoveAndDeleteChildren();
                panorama::CPanel2D* pAbility = ::new panorama::CPanel2D(m_pTalents, CFmtStr("Ability_%s", pszAbility));
                pAbility->m_pPanel->LoadLayoutSnippet("AbilitySnippet");
                SetAbilityDialogVariables(pszAbility, pAbility, nullptr);
                pAbility->SetDialogVariableLocString("ability_name", CFmtStr("dac_ability_%s", pszAbility));
                pAbility->SetDialogVariableLocString("ability_description", CFmtStr("dac_underlord_picker_%d_build_%d_ability_desc",
                                                                                    m_Stats.underlord_id(), m_Stats.underlord_build_id()));
                panorama::CImagePanel* pIcon = GetChildImage(pAbility, "AbilityIcon");
                SetImageSource(pIcon, CFmtStr("file://{images}/heroes/spellicons/%s.png", pszAbility));
            }
        }
    }
    const bool bHasTalents = m_pTalents->GetChildCount() > 0;
    m_pPanel->SetHasClass("HasTalents", bHasTalents);
}
