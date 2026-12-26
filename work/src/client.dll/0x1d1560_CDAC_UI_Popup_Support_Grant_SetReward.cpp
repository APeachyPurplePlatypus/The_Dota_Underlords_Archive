#define PANORAMA_GAME_INLINE_NEW
#include "source2/tier0_memalloc.h"
#include "source2/client_ui_popup.h"

// src: RTTI .?AVCDAC_UI_Popup_Support_Grant@@, str "SupportGrantPopup"
class CDAC_UI_Popup_Support_Grant : public CUI_Popup {
public:
    void SetReward(int amount, const char* reason);

private:
    bool m_bGrantFlag; // src: guess - cleared at +0x58 when the popup opens (0x1d1947)
};
static_assert(sizeof(CDAC_UI_Popup_Support_Grant) == 0x60, "Support grant popup size");

// src: guess - add the credit reward and show its localized reason (client.dll:0x1d1560)
void CDAC_UI_Popup_Support_Grant::SetReward(int amount, const char* reason)
{
    panorama::IUIPanel* container = m_pPanel->FindChildInLayoutFile("RewardContainer");
    auto* parent = container ? static_cast<panorama::CPanel2D*>(container->ClientPtr()) : nullptr;
    if (parent) {
        auto* credit = new panorama::CPanel2D(parent, nullptr);
        credit->m_pPanel->LoadLayoutSnippet("CreditSnippet");
        credit->SetDialogVariable("amount", amount);
    }

    const bool hasReason = reason && *reason;
    m_pPanel->SetHasClass("HasReason", hasReason);
    SetDialogVariableLocString("reason_string", reason);
}
