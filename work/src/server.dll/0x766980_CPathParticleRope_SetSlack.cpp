// src: RTTI CPathParticleRope; str "InputSetSlack", "SetSlack"
// Input handler reached through the CPathParticleRope datadesc table (xref 0x763eeb); the declaration has no Input* member for it,
// so it is a file-local function taking the entity (guess: function name).
#include "include/w143_float_inputs.h"

// server.dll:0x766980
void PathParticleRope_SetSlack(CPathParticleRope* pThis, const CEntityInputData& in) {
    float v = (in.m_Value.m_nFieldType == FIELD_TYPE_FLOAT64) ? (float)in.m_Value.m_dValue : in.m_Value.m_flValue;
    if (v != pThis->m_flSlack) {
        pThis->NetworkStateChanged(offsetof(CPathParticleRope, m_flSlack), -1, ChangeAccessorFieldPathIndex_t());
        pThis->m_flSlack = v;
    }
}
