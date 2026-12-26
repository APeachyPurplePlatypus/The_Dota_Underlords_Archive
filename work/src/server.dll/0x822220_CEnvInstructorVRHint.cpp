// src: RTTI (.?AVCEnvInstructorVRHint@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_env_instructor_vr_hint.h);
//      str ("instructor_server_hint_stop", "hint_name", "hint_entindex");
//      reads server_env_instructor_hint.h read-only.
// Reconstructed Source 2 server CEnvInstructorVRHint scalar deleting destructor (1 RVA / 208 B):
//   ~CEnvInstructorVRHint (0x822220, 208 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_env_instructor_vr_hint.h"

// server.dll:0x822220 (208 B, ??_GCEnvInstructorVRHint@@UEAAPEAXI@Z)
CEnvInstructorVRHint::~CEnvInstructorVRHint() {
    IHintGameEvent* pEvent = g_pHintGameEventManager->CreateEvent(
        "instructor_server_hint_stop", false, &EnvInstructorVRHintDetail::g_nVRHintStopEventCookie);
    if (pEvent) {
        const char* pszName = m_iszName.m_pString;
        pEvent->SetString("hint_name", pszName ? pszName : "");
        int32_t nEntIndex;
        QueryEntIndex(&nEntIndex);
        pEvent->SetInt("hint_entindex", nEntIndex);
        g_pHintGameEventManager->FireEvent(pEvent, false);
    }
}
