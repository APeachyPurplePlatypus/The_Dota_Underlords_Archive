// src: RTTI CEnvDOFController; str "InputSetNearBlurRadius", "InputSetFarBlurRadius" (datadesc registration, server.dll:0x81c4b5)
// Set a blur radius, then refresh m_bDOFEnabled (on while either radius is positive).
// Compiler: MSVC 14.29.30037 (--profile valve), flags /d2OptimizeMagicStatics- /fp:fast.
#include "include/w164_env_dof_controller.h"

static inline float InputToFloat(const CEntityInputData& in) {
    if (in.m_Value.m_nFieldType == FIELD_TYPE_FLOAT64)
        return (float)in.m_Value.m_dValue;
    return in.m_Value.m_flValue;
}

// server.dll:0x81d0f0 (188 B)
void CEnvDOFController::InputSetNearBlurRadius(const CEntityInputData& inputdata) {
    m_flNearBlurRadius.Set(InputToFloat(inputdata));
    m_bDOFEnabled.Set(m_flNearBlurRadius.Get() > 0.0f || m_flFarBlurRadius.Get() > 0.0f);
}

// server.dll:0x81d1b0 (188 B)
void CEnvDOFController::InputSetFarBlurRadius(const CEntityInputData& inputdata) {
    m_flFarBlurRadius.Set(InputToFloat(inputdata));
    m_bDOFEnabled.Set(m_flNearBlurRadius.Get() > 0.0f || m_flFarBlurRadius.Get() > 0.0f);
}
