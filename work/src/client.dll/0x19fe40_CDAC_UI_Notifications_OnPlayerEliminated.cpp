// src: RTTI .?AVCDAC_UI_Notifications@@ (vtable client.dll:0xd36830, constructor FUN_0019f170)
// src: str "DACPlayerEliminated" (event registered at client.dll:0xec40, RTTI
//      .?AV?$CUIEvent5@IVPlayerSlot_t@@IV1@_N@panorama@@), str "PlayerEliminated", "DAC_Place_%d",
//      "final_position", "player_slot"
// CDAC_UI_Notifications::OnPlayerEliminated (client.dll:0x19fe40): handler the constructor registers
// for DACPlayerEliminated. guess: handler and helper names; the parameter roles come from the strings
// the helpers use ("notification%d", "PlayerAvatar").
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/cdac_ui_notifications_handlers.h"
#include "include/w162_fmtstr.h"

bool CDAC_UI_Notifications::OnPlayerEliminated(uint32_t nNotificationID, PlayerSlot_t playerSlot,
                                               uint32_t nFinalPosition, PlayerSlot_t eliminatorSlot,
                                               bool bKnockout)
{
    panorama::CPanel2D* pNotification = CreateNotification("PlayerEliminated", nNotificationID);
    if (pNotification) {
        SetDialogVariableLocString("final_position", CFmtStr("DAC_Place_%d", nFinalPosition));
        pNotification->SetDialogVariableInt("player_slot", playerSlot.m_nSlot);
        SetupPlayerAvatar(pNotification, playerSlot);
    }
    return true;
}
