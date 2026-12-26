// src: disasm server.dll:0xbd4300; schema CRR_Response / ResponseParams / ResponseFollowup layouts
// (work/include/source2/response_types.h). Points m_Params.m_pFollowup at the embedded m_Followup and fills
// its concept/contexts/target strings from the shared response string pool.
#include "source2/response_types.h"

// src: guess - server.dll:0xbd7c10, returns the pooled copy of a string (null stays null, "" maps to a shared empty).
const char* PoolResponseString(const char* pszString);

// src: guess - name
void CRR_Response_SetFollowup(CRR_Response* pResponse, const char* pszTarget, const char* pszConcept, float flDelay,
                              const char* pszContexts) {
    ResponseFollowup* pFollowup = &pResponse->m_Followup;
    pResponse->m_Params.m_pFollowup = pFollowup;
    pResponse->m_Followup.followup_target = PoolResponseString(pszTarget);
    pFollowup->followup_concept = PoolResponseString(pszConcept);
    pResponse->m_Followup.followup_contexts = PoolResponseString(pszContexts);
    pResponse->m_Followup.followup_delay = flDelay;
}
