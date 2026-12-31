// src: str "DACDebugToggleItemChoiceRewardPicker" registered by CDAC_UI_ItemSelect at client.dll:0x16de10
#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_panorama_panel_state_handlers.h"
#include "source2/client_panorama_hud_gameplay_event_parsers.h"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/dac_definitions.h"

bool CDAC_UI_ItemSelect::OnDebugToggleItemChoiceRewardPicker()
{
    using namespace panorama;
    CPanel2D* pPicker = FindChildInLayoutFileRequired("DebugItemPicker");
    pPicker->m_pPanel->RemoveAndDeleteChildren();
    if (m_pPanel->HasClass("ItemSelectVisible")) {
        m_pPanel->RemoveClass("ItemSelectVisible");
        m_pPanel->RemoveClass("ShowDebugOptions");
        m_pItemChoicesContainer->m_pPanel->RemoveAndDeleteChildren();
    } else {
        ResetItemChoices();
        AddClass("ShowDebugOptions");
        constexpr int firstDebugItemID = 10011;
        constexpr int debugChoiceCount = 3;
        for (int i = 0; i < debugChoiceCount; ++i) {
            const DACItemDef* pItem = g_pDACGameManager->FindItemDefinition(firstDebugItemID + i);
            if (!pItem)
                continue;

            CPanel2D* pChoice = CreateItemChoicePanel(i, pItem);
            const int itemID = pItem->m_nID.m_Value;
            pChoice->SetOnActivate(new CUIEvent2<int, int>(
                g_EventType_DACSelectItemRewardChoice, pChoice ? pChoice->UIPanel() : nullptr, itemID, i));
        }
        m_bChoicesAccepted = true;

        pPicker->SetOnMouseOver(CreateUIEvent_DACDebugCombinedDropdownMouseOver(this));
        pPicker->SetOnMouseOut(CreateUIEvent_DACDebugCombinedDropdownMouseOut(this));
        g_pDACUIHud->PopulateDebugItemPicker(pPicker);
        {
            std::function<int(IUIPanelClient*, IUIPanelClient*)> compare = SortPanelsBySortName;
            pPicker->m_pPanel->SortChildren(compare);
        }

        for (int i = 0; i < pPicker->GetChildCount(); ++i) {
            CPanel2D* pChild = pPicker->GetChild(i);
            pChild->SetOnActivate(new CUIEvent1<CPanel2D*>(
                g_EventType_DACClickedDebugItemSelect, UIPanel(), pChild));
            pChild->SetOnDblClick(nullptr);
        }
    }
    return true;
}
