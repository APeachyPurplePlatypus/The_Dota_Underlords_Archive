// src: public Source SDK responserules/runtime/response_types.cpp CRR_Response::operator=; schema CRR_Response
#define SOURCE2_NO_GLOBAL_DELETE // this module calls its out-of-line array delete (client.dll:0x286480)
#include <string.h>

#include "source2/response_types.h"
#include "source2/tier0_memalloc.h"
#include "source2/vscript_concmd_g13.h"

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int nMaxLen); // src: imp:tier0.dll!_V_strncpy

// guess: names of the two helpers; an empty string is stored as null.
inline char* CopyString(const char* pszString) {
    if (pszString && *pszString) {
        char* pszCopy = new char[(int)strlen(pszString) + 1];
        return strcpy(pszCopy, pszString);
    }
    return nullptr;
}

inline char* ReplaceString(char* pszOld, const char* pszNew) {
    if (pszOld)
        delete[] pszOld;
    return CopyString(pszNew);
}

inline void CResponseScriptHandle::Release() {
    if (m_hScript) {
        g_pVScriptVM->ReleaseScript(m_hScript);
        m_hScript = nullptr;
    }
}

inline void CResponseScriptHandle::Set(void* hNewScript) {
    Release();
    if (hNewScript)
        m_hScript = g_pVScriptVM->ReferenceScope(hNewScript);
}

// client.dll:0xbf4420, server.dll:0xbd3d10
CRR_Response::~CRR_Response() {
    if (m_szSpeakerContext)
        delete[] m_szSpeakerContext;
    m_szSpeakerContext = nullptr;
    if (m_szWorldContext)
        delete[] m_szWorldContext;
    m_szWorldContext = nullptr;
}

// client.dll:0xbf4590, the body of operator= (0xbf4570 calls it and returns *this). The two criteria vectors are not copied.
void CRR_Response::CopyFrom(const CRR_Response& from) {
    m_Type = from.m_Type;
    _V_strncpy(m_szResponseName, from.m_szResponseName, sizeof(m_szResponseName));
    _V_strncpy(m_szMatchingRule, from.m_szMatchingRule, sizeof(m_szMatchingRule));
    m_hScript.Set(from.m_hScript.m_hScript);
    m_Params = from.m_Params;
    m_fMatchScore = from.m_fMatchScore;
    m_szSpeakerContext = ReplaceString(m_szSpeakerContext, from.m_szSpeakerContext);
    m_szWorldContext = ReplaceString(m_szWorldContext, from.m_szWorldContext);
    m_Followup = from.m_Followup;
}
