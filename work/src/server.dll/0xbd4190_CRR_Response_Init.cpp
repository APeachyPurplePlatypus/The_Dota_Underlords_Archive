// src: public Source SDK responserules/runtime/response_types.cpp CRR_Response::Init (server.dll:0xbd4190); schema CRR_Response
#define SOURCE2_NO_GLOBAL_DELETE
#include <string.h>

#include "source2/response_types.h"
#include "source2/tier0_memalloc.h"

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int nMaxLen); // src: imp:tier0.dll!_V_strncpy

inline char* CopyResponseContextString(const char* pszString) {
    if (pszString && *pszString) {
        char* pszCopy = new char[(int)strlen(pszString) + 1];
        return strcpy(pszCopy, pszString);
    }
    return nullptr;
}

inline char* ReplaceResponseContextString(char* pszOld, const char* pszNew) {
    if (pszOld)
        delete[] pszOld;
    return CopyResponseContextString(pszNew);
}

// server.dll:0xbd4190
void CRR_Response_Init(CRR_Response* pResponse, uint8_t type, const char* pszResponseName,
                       const ResponseParams& params, const char* pszMatchingRule,
                       const char* pszSpeakerContext, const char* pszWorldContext) {
    pResponse->m_Type = type;
    _V_strncpy(pResponse->m_szResponseName, pszResponseName, sizeof(pResponse->m_szResponseName));
    _V_strncpy(pResponse->m_szMatchingRule, pszMatchingRule ? pszMatchingRule : "NULL", sizeof(pResponse->m_szMatchingRule));
    pResponse->m_Params = params;
    pResponse->m_szSpeakerContext = ReplaceResponseContextString(pResponse->m_szSpeakerContext, pszSpeakerContext);
    pResponse->m_szWorldContext = ReplaceResponseContextString(pResponse->m_szWorldContext, pszWorldContext);
    pResponse->m_pchCriteriaNames.RemoveAll();
    pResponse->m_pchCriteriaValues.RemoveAll();
}
