// src: str "dac_test_support_grant_credits", "<amount> <description> Tests the support grant credits interface" (client.dll:0x19560)
#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_command_args.h"
#include "source2/concommand.h"
#include "source2/client_ui_main.h"
#include "source2/client_ui_popup_manager.h"
#include "source2/client_ui_popup_support_grant.h"

// client.dll:0x1d1b60
CON_COMMAND(dac_test_support_grant_credits, "<amount> <description> Tests the support grant credits interface") {
    if (args.ArgC() < 3)
        return;
    CUI_PopupManager* pManager = g_pDACUIMain->m_pPopupManager;
    CDAC_UI_Popup_Support_Grant* pPopup = new CDAC_UI_Popup_Support_Grant(pManager, "TestPopup");
    pPopup->m_bTest = true;
    pPopup->SetGrant(V_atoi(args[1]), args[2]);
    pManager->AddPopup(pPopup);
}
