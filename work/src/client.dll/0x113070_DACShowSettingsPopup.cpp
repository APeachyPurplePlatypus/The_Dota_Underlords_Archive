// src: RTTI .?AVCUI_Popup@@ (vtable client.dll:0xebc380), .?AVCDAC_UI_PopupSettings@@ (vtable 0xd40a18); str "Hidden",
//      "file://{resources}/layout/popups/popup_settings.xml"
#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_event_registration.h"
#include "source2/client_dac_ui.h"
#include "source2/client_ui_popup_manager.h"
#include "source2/client_ui_popup_settings.h"

extern panorama::CPanoramaSymbol g_Event_UIPopupButtonClicked; // src: client.dll:0x10c9cb8
extern panorama::CPanoramaSymbol g_Event_UIPopupButtonClickedEvent; // src: client.dll:0x10c9bdc

CUI_PopupManager* GetActivePopupManager(); // src: client.dll:0x1c34e0

// guess: name. The handle of a panel, or the invalid handle for null
static inline CPanelHandle PanelHandle(panorama::CPanel2D* pClient) {
    panorama::IUIPanel* pPanel = pClient ? pClient->UIPanel() : nullptr;
    return pPanel ? panorama::UIEngine()->GetPanelHandle(pPanel) : g_InvalidPanelHandle;
}

// client.dll:0x93f200, expanded below; not a recorded match by itself (its two delegates have separate stack slots, a link-time form)
CUI_Popup::CUI_Popup(panorama::CPanel2D* pParent, const char* pchPanelID, panorama::CPanel2D* pInvokingPanel)
    : panorama::CPanel2D(pParent, pchPanelID)
    , m_hInvokingPanel(PanelHandle(pInvokingPanel))
    , m_bPopupFlagA(false)
    , m_bPopupFlagB(false)
    , m_pPopupContext(nullptr)
    , m_nPopupState(0)
{
    m_pPanel->SetAcceptsFocus(true);
    m_pPanel->AddClass("Hidden");
    RegisterEventHandler(g_Event_UIPopupButtonClicked, this, this, &CUI_Popup::OnPopupButtonClicked);
    RegisterEventHandler(g_Event_UIPopupButtonClickedEvent, this, this, &CUI_Popup::OnPopupButtonClickedEvent);
}

// client.dll:0x113070, event "DACShowSettingsPopup"
bool CDACDashboardEventListener::OnShowSettingsPopup() {
    CUI_PopupManager* pManager = GetActivePopupManager();
    if (!pManager)
        return false;

    panorama::CPanel2D* pPopup = new CDAC_UI_PopupSettings(pManager, nullptr);
    static_cast<CUI_PopupManager*>(pPopup->GetParentClient())->AddPopup(static_cast<CUI_Popup*>(pPopup));
    return false;
}
