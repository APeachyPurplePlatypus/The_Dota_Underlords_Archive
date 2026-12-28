// The client job "Set Party Role": sends one party request and shows the error of the answer in a popup.
// src: RTTI .?AV?$GCClientJobLambda@V<lambda_...>@@@GCSDK@@ (slot 7); started by client.dll:0x17e800. The closure is a structure here,
//      because the name of a lambda is a hash of its source file. guess: the names of the closure and its members
#include "../../include/source2/client_dac_play_controller.h"
#include "../../include/source2/client_ui_message_popup.h"
#include "../../include/source2/gcsdk_job_lambda.h"

// client.dll:0x1254b0 (288 B)
struct SetPartyRoleJob {
    uint64_t m_ulPartyID;
    int32_t m_nRole;

    void operator()() const {
        const char* pszError = YieldingSetPartyRole(m_ulPartyID, m_nRole);
        if (pszError && *pszError)
            ShowMessagePopup(GetActivePopupManager(), "#DAC_PartyAction_ErrorTitle", pszError);
    }
};
template class GCSDK::GCClientJobLambda<SetPartyRoleJob>;
