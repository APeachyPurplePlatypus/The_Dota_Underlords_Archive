// src: RTTI CEnvProjectedTexture, CRopeKeyframe, CFuncAreaPortalWindow; schema (server.dll.json) for every field
// src: str "SetFarRange" "ScriptSetFarZ" "InputSetFOV" "InputSetScrollSpeed" "InputSetFadeEndDistance" (datadesc tables at 0x4397b2, 0x823d35, 0x9301d0, 0x83f9a0)
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast (area recipe flags).
// Networked float setters registered in the entity datadesc tables; the shared declarations have no Input* members,
// so the handlers are file-local functions taking the entity (guess: function names).
#include "include/pose_controller_inputs.h"
#include "../../include/source2/server_env_projected_texture.h"
#include "../../include/source2/server_rope_keyframe.h"
#include "../../include/source2/server_func_areaportal_window.h"

static float InputToFloat(const CEntityInputData& in) {
    if (in.m_Value.m_nFieldType == FIELD_TYPE_FLOAT64)
        return (float)in.m_Value.m_dValue;
    return in.m_Value.m_flValue;
}

// server.dll:0x825920 (71 B), script function SetFarRange(flRange)
void CEnvProjectedTexture_SetFarZ(CEnvProjectedTexture* pThis, float flFarZ) {
    if (flFarZ != pThis->m_flFarZ) {
        pThis->NetworkStateChanged(offsetof(CEnvProjectedTexture, m_flFarZ), -1, ChangeAccessorFieldPathIndex_t());
        pThis->m_flFarZ = flFarZ;
    }
}

// server.dll:0x825ba0 (91 B)
void CEnvProjectedTexture_InputSetFOV(CEnvProjectedTexture* pThis, const CEntityInputData& in) {
    float v = InputToFloat(in);
    if (v != pThis->m_flLightFOV) {
        pThis->NetworkStateChanged(offsetof(CEnvProjectedTexture, m_flLightFOV), -1, ChangeAccessorFieldPathIndex_t());
        pThis->m_flLightFOV = v;
    }
}

// server.dll:0x8403b0 (91 B)
void CFuncAreaPortalWindow_InputSetFadeEndDistance(CFuncAreaPortalWindow* pThis, const CEntityInputData& in) {
    float v = InputToFloat(in);
    if (v != pThis->m_flFadeDist) {
        pThis->NetworkStateChanged(offsetof(CFuncAreaPortalWindow, m_flFadeDist), -1, ChangeAccessorFieldPathIndex_t());
        pThis->m_flFadeDist = v;
    }
}

// server.dll:0x9336e0 (91 B)
void CRopeKeyframe_InputSetScrollSpeed(CRopeKeyframe* pThis, const CEntityInputData& in) {
    float v = InputToFloat(in);
    if (v != pThis->m_flScrollSpeed) {
        pThis->NetworkStateChanged(offsetof(CRopeKeyframe, m_flScrollSpeed), -1, ChangeAccessorFieldPathIndex_t());
        pThis->m_flScrollSpeed = v;
    }
}
