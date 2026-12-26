#pragma once
// src: RTTI (.?AVCEnvInstructorVRHint@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CEnvInstructorVRHint 0x480 [9 fields], base CPointEntity 0x440);
//      str ("instructor_server_hint_stop", "hint_name", "hint_entindex");
//      reads server_env_instructor_hint.h read-only.
// Standalone Source 2 server CEnvInstructorVRHint header.

#include <stddef.h>
#include <stdint.h>

#include "server_env_instructor_hint.h"

namespace EnvInstructorVRHintDetail {

extern uint32_t g_nVRHintStopEventCookie; // src: server.dll:0x12b56d8

} // namespace EnvInstructorVRHintDetail

// ---- CEnvInstructorVRHint (schema server.dll.json: sizeof 0x480, 9 fields, base CPointEntity 0x440) ----
class CEnvInstructorVRHint : public EnvInstructorHintDetail::CPointEntityDtorBase {
public:
    virtual ~CEnvInstructorVRHint() override; // server.dll:0x822220 (208 B, ??_GCEnvInstructorVRHint)
    void InputEndHint(inputdata_t& inputdata); // server.dll:0x8225b0 (156 B; input handler in the datadesc built by server.dll:0x821ca0)

    CUtlSymbolLarge m_iszName;             // +0x440
    CUtlSymbolLarge m_iszHintTargetEntity; // +0x448
    int32_t m_iTimeout;                    // +0x450
    CUtlSymbolLarge m_iszCaption;          // +0x458
    CUtlSymbolLarge m_iszStartSound;       // +0x460
    int32_t m_iLayoutFileType;             // +0x468
    CUtlSymbolLarge m_iszCustomLayoutFile; // +0x470
    int32_t m_iAttachType;                 // +0x478
    float m_flHeightOffset;                // +0x47c
};
static_assert(offsetof(CEnvInstructorVRHint, m_iszName) == 0x440, "m_iszName");
static_assert(offsetof(CEnvInstructorVRHint, m_iTimeout) == 0x450, "m_iTimeout");
static_assert(offsetof(CEnvInstructorVRHint, m_iszCaption) == 0x458, "m_iszCaption");
static_assert(offsetof(CEnvInstructorVRHint, m_iLayoutFileType) == 0x468, "m_iLayoutFileType");
static_assert(offsetof(CEnvInstructorVRHint, m_iszCustomLayoutFile) == 0x470, "m_iszCustomLayoutFile");
static_assert(offsetof(CEnvInstructorVRHint, m_flHeightOffset) == 0x47c, "m_flHeightOffset");
static_assert(sizeof(CEnvInstructorVRHint) == 0x480, "CEnvInstructorVRHint size");
