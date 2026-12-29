// src: str "SelectedLevel_%d", "ItemInspectorSnippetHandle", "QuickEquipButton", "RewardLevelStart%d", "BattlepassBackgroundImage"
//      (client.dll:0x9b480); class from the caller 0x99d10 (CDAC_DB_Control_BattlePass_RewardLine::SetSelectedPanel).
// Needs the link: a plain compile stores the null to +0x1b0 before it loads g_pMemAlloc for the new panel (0x9b54d).
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include "source2/client_db_control_battlepass_reward_line.h"
#include "source2/client_dac_ui_quick_equip_button.h"
#include "source2/client_ui_reward_item_scene_panel.h"
#include "source2/econ_item_schema.h"
#include "source2/econ_item_view_styles.h"
#include "source2/tier1/fmtstr.h"

// guess: names of the three helpers; each of them accepts a null panel. The last two take any panel; the shared class of the
// preview panel is not derived from CPanel2D yet.
// The first one sets the item's name, rarity and image on a panel ("uItemDefID" remembers the item).
void SetItemOnPanel(panorama::CPanel2D* pPanel, const CEconItemDefinition* pItemDef);                                    // src: client.dll:0x1118b0
void ClearBackgroundImage(CDAC_UI_RewardItemScenePanel* pPreview); // src: client.dll:0x112a80
void SetItemBackgroundImage(CDAC_UI_RewardItemScenePanel* pPreview, const CEconItemDefinition* pItemDef, bool bContain, bool bCenter); // src: client.dll:0x1123a0

// guess: name; expanded twice in client.dll:0x9b480
static inline void SetRewardLevel(panorama::CPanel2D* pPanel, int nLevel) {
    if (!pPanel)
        return;
    CFmtStr strLevelClass("RewardLevel%d", nLevel);
    pPanel->SetDialogVariable("reward_level", nLevel);
    pPanel->m_pPanel->AddClass(strLevelClass);
}

// guess: name; shows another item in a preview panel. Expanded here (0x9b712) and in client.dll:0x1c82cd.
static inline void SetRewardPreviewItem(CDAC_UI_RewardItemScenePanel* pPreview, item_definition_index_t nItemDef) {
    if (nItemDef.m_nValue && nItemDef.m_nValue != pPreview->m_nItemDefIndex) {
        pPreview->m_nItemDefIndex = nItemDef.m_nValue;
        const CEconItemDefinition* pItemDef = GetItemSchema()->GetItemDefinition(pPreview->m_nItemDefIndex, true);
        if (pPreview->m_bUse3DPreview)
            ClearBackgroundImage(pPreview);
        else
            SetItemBackgroundImage(pPreview, pItemDef, true, true);
        pPreview->m_bItemChanged = true;
    }
}

// client.dll:0x9b480
void CDAC_DB_Control_BattlePass_RewardLine::ShowSelectedItem(item_definition_index_t nItemDef, int nLevel) {
    const CEconItemDefinition* pItemDef = GetItemSchema()->GetItemDefinition(nItemDef.m_nValue, true);

    if (m_pItemInspectorSnippet) {
        m_pItemInspectorSnippet->m_pPanel->AddClass("Disappearing");
        m_pItemInspectorSnippet->DeleteAsync(1.0f);
    }
    SwitchClass("level", CFmtStr("SelectedLevel_%d", nLevel));

    panorama::CPanel2D* pSnippetParent = FindChildInLayoutFile("ItemInspectorSnippetHandle");
    m_pItemInspectorSnippet = nullptr;
    m_pItemInspectorSnippet = ::new panorama::CPanel2D(pSnippetParent, nullptr);
    m_pItemInspectorSnippet->m_pPanel->LoadLayoutSnippet("ItemInspectorSnippet");
    m_pItemInspectorSnippet->m_pPanel->AddClass("Appearing");
    SetRewardLevel(m_pItemInspectorSnippet, nLevel);
    SetItemOnPanel(m_pItemInspectorSnippet, pItemDef);

    CDAC_UI_QuickEquipButton* pQuickEquip =
        static_cast<CDAC_UI_QuickEquipButton*>(m_pItemInspectorSnippet->FindChildInLayoutFile("QuickEquipButton"));
    pQuickEquip->SetItemDef(nItemDef.m_nValue);

    if (m_bHasItemInspector) {
        panorama::CPanel2D* pInspector = FindChildInLayoutFile("ItemInspector");
        if (pInspector) {
            CFmtStr strLevelClass("RewardLevelStart%d", nLevel + 1);
            pInspector->m_pPanel->AddClass(strLevelClass);
            pInspector->SetDialogVariable("reward_level_range", CFmtStr("%d", nLevel + 1));
        }
        SetItemOnPanel(pInspector, pItemDef);
        // the shared header does not derive this class from CPanel2D
        CDAC_UI_RewardItemScenePanel* pPreview =
            reinterpret_cast<CDAC_UI_RewardItemScenePanel*>(pInspector->FindChildInLayoutFile("RewardPreviewScenePanel"));
        SetRewardPreviewItem(pPreview, nItemDef);
    }

    panorama::IUIPanel* pBackgroundPanel = m_pPanel->FindChild("BattlepassBackgroundImage");
    panorama::CPanel2D* pBackground = pBackgroundPanel ? static_cast<panorama::CPanel2D*>(pBackgroundPanel->ClientPtr()) : nullptr;
    SetItemOnPanel(pBackground, pItemDef);
    SetRewardLevel(pBackground, nLevel);
}
