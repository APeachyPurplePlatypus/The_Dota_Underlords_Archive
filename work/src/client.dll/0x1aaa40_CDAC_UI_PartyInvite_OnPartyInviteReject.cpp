// src: event "DACPartyInviteReject", job "Accept Party Invite" (the shipped name, although the job rejects)
#define SOURCE2_NO_GLOBAL_DELETE
#include "include/p3_dac_ui_factory_panels.h"
#include "../../include/source2/client_dac_play_controller.h"
#include "../../include/source2/client_ui_active_popup_manager.h"
#include "../../include/source2/client_ui_message_popup.h"
#include "../../include/source2/gcsdk_job_lambda.h"

// The controller is fetched and not read: the called method does not use it.
// client.dll:0x1aaa40
bool CDAC_UI_PartyInvite::OnPartyInviteReject() {
    PartyID_t partyID = m_PartyID;
    DACPlayController();
    GCSDK::StartLambdaJob("Accept Party Invite", [partyID] {
        const char* pszError = YieldingRejectPartyInvite(partyID.m_ulPartyID);
        if (pszError && *pszError)
            ShowMessagePopup(GetActivePopupManager(), "#DAC_PartyAction_ErrorTitle", pszError);
    });
    return true;
}
