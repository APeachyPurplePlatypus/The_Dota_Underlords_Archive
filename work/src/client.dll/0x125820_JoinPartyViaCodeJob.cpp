// The client job "Join Party": sends one party request and shows the error of the answer in a popup.
// src: RTTI .?AV?$GCClientJobLambda@V<lambda_...>@@@GCSDK@@ (slot 7); started by client.dll:0x1a9930. The closure is a structure here,
//      because the name of a lambda is a hash of its source file. guess: the names of the closure and its members
#include "../../include/source2/client_dac_play_controller.h"
#include "../../include/source2/client_ui_message_popup.h"
#include "../../include/source2/gcsdk_job_lambda.h"
#include "../../include/source2/tier1/utlstring.h"

// client.dll:0x125820 (292 B)
struct JoinPartyViaCodeJob {
    CUtlString m_strPartyCode;

    void operator()() const {
        const char* pszError = YieldingJoinPartyViaCode(m_strPartyCode);
        if (pszError && *pszError)
            ShowMessagePopup(GetActivePopupManager(), "#DAC_JoinParty_ErrorTitle", pszError);
    }
};
template class GCSDK::GCClientJobLambda<JoinPartyViaCodeJob>;
