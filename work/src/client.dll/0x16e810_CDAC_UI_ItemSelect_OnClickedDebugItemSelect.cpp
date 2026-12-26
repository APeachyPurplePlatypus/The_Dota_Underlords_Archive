// src: event "DACClickedDebugItemSelect" (handler registered by client.dll:0x16de10); str "itemID"; event type client.dll:0x10a8e1c
//      (str "DACSelectItemRewardChoice"), RTTI .?AV?$CUIEvent2@HH@panorama@@
// Area game: --toolset 14.29.30148 --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_panorama_panel_state_handlers.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"
#include "source2/panorama_event.h"

// guess: class shape (as in 0x18ed20_DACSelectItemRewardChoice_CreateEventFromString.cpp); name from the registered event string.
class DACSelectItemRewardChoice {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a8e1c

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int nChoiceSetID, int nChoice) {
        return new panorama::CUIEvent2<int, int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, nChoiceSetID, nChoice);
    }
};

// guess: name. The number of items offered at a time.
const int k_nItemChoices = 3;

// client.dll:0x16e810
bool CDAC_UI_ItemSelect::OnClickedDebugItemSelect(panorama::CPanel2D* pPanel) {
    const uint32_t nItemID = pPanel->m_pPanel->GetAttribute("itemID", 0u);
    m_pItemChoicesContainer->m_pPanel->RemoveAndDeleteChildren();
    for (int i = 0; i < k_nItemChoices; ++i) {
        const DACItemDef* pItemDef = g_pDACGameManager->FindItemDefinition(nItemID);
        if (pItemDef) {
            panorama::CPanel2D* pChoicePanel = CreateItemChoicePanel(i, pItemDef);
            pChoicePanel->SetOnActivate(DACSelectItemRewardChoice::MakeEvent(pChoicePanel, nItemID, i));
        }
    }
    m_bChoicesAccepted = true;
    return true;
}
