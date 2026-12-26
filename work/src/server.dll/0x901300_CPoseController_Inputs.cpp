// src: RTTI CPoseController; str "SetFModType"
// Input handler reached through the entity I/O table of CPoseController (datadesc xref 0x8fffe5).
// Compiler: MSVC 14.29.30037 (--profile valve), flags /d2OptimizeMagicStatics-.
// The shared CPoseController declaration has no Input* members, so the handler is a file-local function.
#include "include/pose_controller_inputs.h"

static int InputToInt(const CEntityInputData& in) {
    if (in.m_Value.m_nFieldType == FIELD_TYPE_FLOAT32)
        return (int)in.m_Value.m_flValue;
    if (in.m_Value.m_nFieldType == FIELD_TYPE_FLOAT64)
        return (int)in.m_Value.m_dValue;
    return in.m_Value.m_nValue;
}

// server.dll:0x901300
void PoseController_SetFModType(CPoseController* pThis, const CEntityInputData& in) {
    unsigned int nType = InputToInt(in);
    if (nType <= 5 && pThis->m_nFModType != nType) {
        pThis->NetworkStateChanged(offsetof(CPoseController, m_nFModType), -1, ChangeAccessorFieldPathIndex_t());
        pThis->m_nFModType = nType;
    }
}
