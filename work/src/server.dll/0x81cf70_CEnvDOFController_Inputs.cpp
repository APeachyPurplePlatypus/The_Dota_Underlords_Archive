// src: RTTI CEnvDOFController; str "SetNearBlurDepth", "SetNearFocusDepth", "SetFarFocusDepth", "SetFarBlurDepth"
// Input handlers reached through the CEnvDOFController datadesc table (xref 0x81c4b5).
// Compiler: MSVC 14.29.30037 (--profile valve), flags /d2OptimizeMagicStatics-.
// The entity declaration (own header, schema layout) has no Input* members, so the handlers are file-local functions.
#include "include/env_dof_controller.h"

static float InputToFloat(const CEntityInputData& in) {
    if (in.m_Value.m_nFieldType == FIELD_TYPE_FLOAT64)
        return (float)in.m_Value.m_dValue;
    return in.m_Value.m_flValue;
}

// server.dll:0x81cf70
void EnvDOF_SetNearBlurDepth(CEnvDOFController* pThis, const CEntityInputData& in) {
    float v = InputToFloat(in);
    if (v != pThis->m_flNearBlurDepth) {
        pThis->NetworkStateChanged(offsetof(CEnvDOFController, m_flNearBlurDepth), -1, ChangeAccessorFieldPathIndex_t());
        pThis->m_flNearBlurDepth = v;
    }
}

// server.dll:0x81cfd0
void EnvDOF_SetNearFocusDepth(CEnvDOFController* pThis, const CEntityInputData& in) {
    float v = InputToFloat(in);
    if (v != pThis->m_flNearFocusDepth) {
        pThis->NetworkStateChanged(offsetof(CEnvDOFController, m_flNearFocusDepth), -1, ChangeAccessorFieldPathIndex_t());
        pThis->m_flNearFocusDepth = v;
    }
}

// server.dll:0x81d030
void EnvDOF_SetFarFocusDepth(CEnvDOFController* pThis, const CEntityInputData& in) {
    float v = InputToFloat(in);
    if (v != pThis->m_flFarFocusDepth) {
        pThis->NetworkStateChanged(offsetof(CEnvDOFController, m_flFarFocusDepth), -1, ChangeAccessorFieldPathIndex_t());
        pThis->m_flFarFocusDepth = v;
    }
}

// server.dll:0x81d090
void EnvDOF_SetFarBlurDepth(CEnvDOFController* pThis, const CEntityInputData& in) {
    float v = InputToFloat(in);
    if (v != pThis->m_flFarBlurDepth) {
        pThis->NetworkStateChanged(offsetof(CEnvDOFController, m_flFarBlurDepth), -1, ChangeAccessorFieldPathIndex_t());
        pThis->m_flFarBlurDepth = v;
    }
}
