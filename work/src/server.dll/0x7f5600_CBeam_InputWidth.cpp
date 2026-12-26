// src: RTTI CBeam; schema (m_fWidth +0x69c, m_fEndWidth +0x6a0); str "InputWidth" (datadesc registration lea at server.dll:0x7f3e4f)
// Compiler: MSVC 14.29.30037 (--profile valve), flags /d2OptimizeMagicStatics- /fp:fast.
#include "include/w164_beam.h"

static inline float InputToFloat(const CEntityInputData& in) {
    if (in.m_Value.m_nFieldType == FIELD_TYPE_FLOAT64)
        return (float)in.m_Value.m_dValue;
    return in.m_Value.m_flValue;
}

// server.dll:0x7f5600 (205 B)
void CBeam::InputWidth(const CEntityInputData& inputdata) {
    SetWidth(InputToFloat(inputdata));
    SetEndWidth(InputToFloat(inputdata));
}
