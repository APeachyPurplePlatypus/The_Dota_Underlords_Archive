// src: RTTI .?AVCDAC_HUD_ItemDisplay@@ (client.dll): constructor; str "file://{resources}/layout/dac_ui_hud_item_display.xml".
// Single-source link-time row: built alone with /GL and linked (work/toolchain/link_ltcg.sh); the shipped code keeps
// one symbol slot and one delegate slot per registration, which the plain compile of the same text does not.
// Area game: --toolset 14.29.30148 --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_event_registration.h"
#include "../../include/source2/client_dac_hud_item_display.h"

using namespace panorama;

// client.dll:0x0f02c0
CDAC_HUD_ItemDisplay::CDAC_HUD_ItemDisplay(CPanel2D* pParent, const char* pchPanelID)
    : CPanel2D(pParent, pchPanelID)
{
    m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_hud_item_display.xml", false, false);
    RegisterForUnhandledEvent(g_Event_DACHudUpdate, this, &CDAC_HUD_ItemDisplay::OnUpdate);
    RegisterForUnhandledEvent(g_Event_DACMainUpdate, this, &CDAC_HUD_ItemDisplay::OnUpdate);
    RegisterForUnhandledEvent(g_Event_DACStartDraggingItem, this, &CDAC_HUD_ItemDisplay::OnStartDraggingItem);
    RegisterForUnhandledEvent(g_Event_DACStopDraggingItem, this, &CDAC_HUD_ItemDisplay::OnStopDraggingItem);
    RegisterForUnhandledEvent(g_Event_DACSelectedPlayerChanged, this, &CDAC_HUD_ItemDisplay::OnSelectedPlayerChanged);
    RegisterForUnhandledEvent(g_Event_DACClickedMapProp, this, &CDAC_HUD_ItemDisplay::OnClickedMapProp);
}
