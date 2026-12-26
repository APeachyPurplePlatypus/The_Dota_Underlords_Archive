// src: RTTI (.?AVCPoseController@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_pose_controller.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CPoseController methods (2 RVAs / 287 B):
//   Spawn                     (0x900a70, 188 B)
//   InputSetPoseParameterName (0x9010e0, 99 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_pose_controller.h"

static int32_t s_nPoseControllerTransmitDepth; // src: server.dll:0x1298bdc

// server.dll:0x900a70 (188 B)
void CPoseController::Spawn(CEntityKeyValues* pKV) {
    CBaseEntity::Spawn(pKV);
    m_iEFlags |= 0x80;
    if (m_pEntity && !m_NetworkTransmitComponent.m_bTransmitStateCached) {
        ++s_nPoseControllerTransmitDepth;
        UpdateTransmitState();
        --s_nPoseControllerTransmitDepth;
    }
    SetThink(&PoseControllerDetail::PoseControllerThinkThunk, 0.0f, nullptr, nullptr);
    float flCurTime = gpGlobals ? gpGlobals->GetCurTime() : 0.0f;
    SetNextThink(flCurTime + 1.0f, nullptr);
}

// server.dll:0x9010e0 (99 B)
void CPoseController::InputSetPoseParameterName(const PoseControllerDetail::CPoseInputData& in) {
    const char* pszName;
    if (in.m_Value.m_nFieldType == 0x1e) {
        pszName = in.m_Value.m_pszValue;
    } else if (in.m_Value.m_nFieldType == 2) {
        pszName = in.m_Value.m_pszValue ? in.m_Value.m_pszValue : "";
    } else {
        pszName = PoseControllerDetail::g_szPoseVariantScratch;
        PoseControllerDetail::VariantToString(&in.m_Value, PoseControllerDetail::g_szPoseVariantScratch, 512);
    }
    SetPoseParameterName(pszName);
}
