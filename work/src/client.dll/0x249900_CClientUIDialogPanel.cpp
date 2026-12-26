// src: RTTI .?AVCClientUIDialogPanel@@ (client.dll): constructor (no layout file; three event registrations).
// Single-source link-time row: built alone with /GL and linked (work/toolchain/link_ltcg.sh); the shipped code keeps
// one symbol slot and one delegate slot per registration, which the plain compile of the same text does not.
// Area game: --toolset 14.29.30148 --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_event_registration.h"
#include "../../include/source2/client_ui_dialog_panel.h"

using namespace panorama;

// client.dll:0x249900
CClientUIDialogPanel::CClientUIDialogPanel(CPanel2D* pParent, const char* pchPanelID)
    : CPanel2D(pParent, pchPanelID), m_nDialogID(-1), m_pResource(nullptr), m_bActive(false), m_bModal(false)
{
    RegisterEventHandler(g_Event_ClientUI_CloseDialog, this, this, &CClientUIDialogPanel::OnCloseDialog);
    RegisterEventHandler(g_Event_ClientUI_FireOutput, this, this, &CClientUIDialogPanel::OnFireOutput);
    RegisterEventHandler(g_Event_ClientUI_FireOutputStr, this, this, &CClientUIDialogPanel::OnFireOutputStr);
}
