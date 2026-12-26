// src: RTTI .?AVCDAC_UI_ItemSelect@@ (client.dll): constructor; str "TimerBar".
// Single-source link-time row: built alone with /GL and linked (work/toolchain/link_ltcg.sh); the shipped code keeps
// one symbol slot and one delegate slot per registration, which the plain compile of the same text does not.
// Area game: --toolset 14.29.30148 --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_event_registration.h"
#include "../../include/source2/client_panorama_panel_state_handlers.h"

using namespace panorama;

// client.dll:0x16de10
CDAC_UI_ItemSelect::CDAC_UI_ItemSelect(CPanel2D* pParent, const char* pchPanelID)
    : CPanel2D(pParent, pchPanelID), m_bChoicesAccepted(false), m_nChoiceSetID(-1), m_bCollapseItemChoices(false)
{
    m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_item_select.xml", false, false);
    RegisterEventHandler(g_Event_DACSelectItemRewardChoice, this, this, &CDAC_UI_ItemSelect::OnSelectItemRewardChoice);
    RegisterEventHandler(g_Event_DACItemSelectAcceptChoices, this, this, &CDAC_UI_ItemSelect::OnItemSelectAcceptChoices);
    RegisterEventHandler(g_Event_DACClickedDebugItemSelect, this, this, &CDAC_UI_ItemSelect::OnClickedDebugItemSelect);
    RegisterForUnhandledEvent(g_Event_DACToggleItemChoiceVisibility, this, &CDAC_UI_ItemSelect::OnToggleCollapseItemChoices);
    RegisterForUnhandledEvent(g_Event_DACItemMulligan, this, &CDAC_UI_ItemSelect::OnItemMulligan);
    RegisterForUnhandledEvent(g_Event_DACUpdateLocalPlayerData, this, &CDAC_UI_ItemSelect::OnUpdateLocalPlayerData);
    RegisterForUnhandledEvent(g_Event_DACPrivatePlayerStateUpdated, this, &CDAC_UI_ItemSelect::OnUpdateLocalPlayerData);
    RegisterForUnhandledEvent(g_Event_DACSelectedPlayerChanged, this, &CDAC_UI_ItemSelect::OnSelectedPlayerChanged);
    RegisterForUnhandledEvent(g_Event_DACDebugToggleItemChoiceRewardPicker, this, &CDAC_UI_ItemSelect::OnDebugToggleItemChoiceRewardPicker);
    RegisterForUnhandledEvent(g_Event_DACHotkeySelectItemRewardChoice, this, &CDAC_UI_ItemSelect::OnHotkeySelectItemRewardChoice);
    RegisterForUnhandledEvent(g_Event_DACTimerChanged, this, &CDAC_UI_ItemSelect::OnTimerChanged);
    panorama::IUIPanel* pItemChoicesContainer = m_pPanel->FindChildInLayoutFileRequired("ItemChoicesContainer");
    m_pItemChoicesContainer = pItemChoicesContainer ? static_cast<CPanel2D*>(pItemChoicesContainer->ClientPtr()) : nullptr;
    panorama::IUIPanel* pTimerBar = m_pPanel->FindChildInLayoutFile("TimerBar");
    m_pTimerBar = pTimerBar ? static_cast<CPanel2D*>(pTimerBar->ClientPtr()) : nullptr;
}
