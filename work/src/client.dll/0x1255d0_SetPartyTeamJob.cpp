// The client job "Set Party Team": sends one party request and shows the error of the answer in a popup.
// src: RTTI .?AV?$GCClientJobLambda@V<lambda_...>@@@GCSDK@@ (slot 7); started by client.dll:0x1c98e0. The closure is a structure here,
//      because the name of a lambda is a hash of its source file. guess: the names of the closure and its members
#include "../../include/source2/client_dac_play_controller.h"
#include "../../include/source2/client_ui_message_popup.h"
#include "../../include/source2/gcsdk_job_lambda.h"

// client.dll:0x1255d0 (288 B)
struct SetPartyTeamJob {
    uint64_t m_ulPartyID;
    uint32_t m_unTeam;

    void operator()() const {
        const char* pszError = YieldingSetPartyTeam(m_ulPartyID, m_unTeam);
        if (pszError && *pszError)
            ShowMessagePopup(GetActivePopupManager(), "#DAC_PartyAction_ErrorTitle", pszError);
    }
};
template class GCSDK::GCClientJobLambda<SetPartyTeamJob>;
