// src: RTTI CBeam; schema (m_fAmplitude +0x6ac); str "InputNoise" (datadesc table at 0x7f3400)
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast (area recipe flags).
// guess: function name; the shared declaration has no Input* members, so the handler is a file-local function.
#include "include/pose_controller_inputs.h"
#include "../../include/source2/server_env_beam.h"

// server.dll:0x7f5850 (91 B)
void CBeam_InputNoise(CBeam* pThis, const CEntityInputData& in) {
    float v = (in.m_Value.m_nFieldType == FIELD_TYPE_FLOAT64) ? (float)in.m_Value.m_dValue : in.m_Value.m_flValue;
    if (v != pThis->m_fAmplitude) {
        pThis->NetworkStateChanged(offsetof(CBeam, m_fAmplitude), -1, ChangeAccessorFieldPathIndex_t());
        pThis->m_fAmplitude = v;
    }
}
