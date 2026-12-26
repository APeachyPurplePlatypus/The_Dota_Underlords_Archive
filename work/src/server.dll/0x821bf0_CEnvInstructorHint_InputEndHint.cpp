// src: RTTI CEnvInstructorHint / CEnvInstructorVRHint; datadesc str "InputEndHint" / "EndHint" (builder server.dll:0x8206b0);
//      str "instructor_server_hint_stop", "hint_name", "hint_entindex"; public SDK env_instructor_hint.cpp.
// EndHint input of the two instructor hint entities: fires the stop event for this hint (same body as each destructor).
// Recipe: game area (14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast).

#include "../../include/source2/server_env_instructor_hint.h"
#include "../../include/source2/server_env_instructor_vr_hint.h"

// ---- server.dll:0x821bf0 (156 B) ----
void CEnvInstructorHint::InputEndHint(inputdata_t& inputdata)
{
    IHintGameEvent* pEvent = g_pHintGameEventManager->CreateEvent("instructor_server_hint_stop", false, &g_nHintStopEventCookie);
    if (pEvent) {
        const char* pszName = m_iszName.m_pString;
        pEvent->SetString("hint_name", pszName ? pszName : "");
        int32_t nEntIndex;
        QueryEntIndex(&nEntIndex);
        pEvent->SetInt("hint_entindex", nEntIndex);
        g_pHintGameEventManager->FireEvent(pEvent, false);
    }
}

// ---- server.dll:0x8225b0 (156 B) ----
void CEnvInstructorVRHint::InputEndHint(inputdata_t& inputdata)
{
    IHintGameEvent* pEvent = g_pHintGameEventManager->CreateEvent("instructor_server_hint_stop", false, &EnvInstructorVRHintDetail::g_nVRHintStopEventCookie);
    if (pEvent) {
        const char* pszName = m_iszName.m_pString;
        pEvent->SetString("hint_name", pszName ? pszName : "");
        int32_t nEntIndex;
        QueryEntIndex(&nEntIndex);
        pEvent->SetInt("hint_entindex", nEntIndex);
        g_pHintGameEventManager->FireEvent(pEvent, false);
    }
}
