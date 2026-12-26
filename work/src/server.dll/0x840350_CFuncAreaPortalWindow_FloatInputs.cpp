// src: RTTI CFuncAreaPortalWindow; str "InputSetFadeStartDistance", "SetFadeStartDistance"
// Input handler reached through the CFuncAreaPortalWindow datadesc table (xref 0x83f9a0).
#include "../../include/source2/server_func_areaportal_window.h"
#include "include/pose_controller_inputs.h"

static float InputToFloat(const CEntityInputData& in) {
    if (in.m_Value.m_nFieldType == FIELD_TYPE_FLOAT64)
        return (float)in.m_Value.m_dValue;
    return in.m_Value.m_flValue;
}

// server.dll:0x840350
void FuncAreaPortalWindow_SetFadeStartDistance(CFuncAreaPortalWindow* pThis, const CEntityInputData& in) {
    float v = InputToFloat(in);
    if (v != pThis->m_flFadeStartDist) {
        pThis->NetworkStateChanged(offsetof(CFuncAreaPortalWindow, m_flFadeStartDist), -1, ChangeAccessorFieldPathIndex_t());
        pThis->m_flFadeStartDist = v;
    }
}
