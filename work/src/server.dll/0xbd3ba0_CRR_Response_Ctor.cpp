// src: public Source SDK responserules/runtime/response_types.cpp CRR_Response::CRR_Response; schema CRR_Response
//      server.dll:0xbd3ba0 (367 B), client.dll:0xbf42b0 (367 B)
// Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#include "source2/response_types.h"
#include "source2/vscript_concmd_g13.h"

inline void CResponseScriptHandle::Release() {
    if (m_hScript) {
        g_pVScriptVM->ReleaseScript(m_hScript);
        m_hScript = nullptr;
    }
}

// server.dll:0xbd3ba0, client.dll:0xbf42b0
CRR_Response::CRR_Response()
    : m_hScript{nullptr}
    , m_Params()
    , m_Followup(ResponseFollowup{nullptr, nullptr, 0.0f, nullptr, nullptr, nullptr, 0.0f, false}) {
    m_Type = RESPONSE_NONE;
    m_szResponseName[0] = '\0';
    m_szMatchingRule[0] = '\0';
    m_hScript.Release();
    m_fMatchScore = 0.0f;
    m_szSpeakerContext = nullptr;
    m_szWorldContext = nullptr;
}
