// src: RTTI .?AVCDAC_UI_Main@@ (called by its constructor client.dll:0x178ed0 and by the handler of CMsgGCToClientDevMMStatus,
//      0x0f6d40); str "mmStatus", " %u in queue", " %u in queue (+%u)"
#include "dac_gcmessages_client.pb.h"
#include "source2/client_dac_play_controller.h"
#include "source2/client_ui_main.h"
#include "source2/panorama_dialogvars_p22.h"
#include "source2/tier1/fmtstr.h"

extern uint32_t g_unCompatVersion; // src: client.dll:0x1157534 (compared with the field compat_version of a party); guess: name

// client.dll:0x17c640 (265 B)
void CDAC_UI_Main::UpdateDevMMStatus() {
    const CDAC_PlayController* pController = DACPlayController();
    uint32_t unTotalPlayers = 0;
    uint32_t unMatchingPlayers = 0;
    for (const CMsgGCToClientDevMMStatus_Party& party : m_DevMMStatus.parties()) {
        unTotalPlayers += party.party_size();
        if (party.compat_version() != g_unCompatVersion)
            continue;
        if (pController->m_eGameMode == 0 ||
            (party.game_mode() == pController->m_eGameMode && party.match_mode() == pController->m_eMatchMode))
            unMatchingPlayers += party.party_size();
    }

    panorama::CPanel2DDialogVarOps* pDialogVars = static_cast<panorama::CPanel2DDialogVarOps*>(static_cast<panorama::CPanel2D*>(this));
    if (unTotalPlayers == 0)
        pDialogVars->SetDialogVariable("mmStatus", "");
    else if (unTotalPlayers == unMatchingPlayers)
        pDialogVars->SetDialogVariable("mmStatus", CFmtStr(" %u in queue", unMatchingPlayers));
    else
        pDialogVars->SetDialogVariable("mmStatus", CFmtStr(" %u in queue (+%u)", unMatchingPlayers, unTotalPlayers - unMatchingPlayers));
}
