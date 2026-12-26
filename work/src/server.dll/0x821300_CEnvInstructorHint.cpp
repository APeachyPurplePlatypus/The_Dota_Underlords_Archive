// src: RTTI (.?AVCEnvInstructorHint@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_env_instructor_hint.h);
//      str ("instructor_server_hint_stop", "hint_name", "hint_entindex");
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CEnvInstructorHint scalar deleting destructor (1 RVA / 208 B):
//   ~CEnvInstructorHint (0x821300, 208 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_env_instructor_hint.h"

// server.dll:0x821300 (208 B, ??_GCEnvInstructorHint@@UEAAPEAXI@Z)
CEnvInstructorHint::~CEnvInstructorHint() {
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
