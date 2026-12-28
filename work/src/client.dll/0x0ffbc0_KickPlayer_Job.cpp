// src: called by the job body in vtable slot 7 of a GCSDK::GCClientJobLambda (client.dll RTTI)
#include "source2/client_dac_play_controller.h"
#include "source2/client_ui_message_popup.h"

// guess: names. The captures of the lambda of the job.
struct PartyMemberRequest_t {
    uint64_t m_ulPartyID;
    uint32_t m_unAccountID;
    void Run() const;
};
// client.dll:0x0ffbc0
void PartyMemberRequest_t::Run() const {
    const char* pszError = YieldingKickPlayer(m_ulPartyID, m_unAccountID);
    if (pszError && pszError[0])
        ShowMessagePopup(GetActivePopupManager(), "#DAC_PartyAction_ErrorTitle", pszError);
    else
        DACPlayController()->m_vecInvitedAccounts.FindAndFastRemove(m_unAccountID);
}
