// src: RTTI CMaterialModifyControl; str "%s (%s) received StartAnimSequence input without correct parameters...",
//      "%s (%s) received StartFloatLerp input without correct parameters..." (Source SDK material_modify_control.cpp)
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
#include "include/w165_material_modify_control.h"

// server.dll:0x88fb80
void CMaterialModifyControl::InputStartAnimSequence(inputdata_t& inputdata) {
    char parseString[255];
    _V_strncpy(parseString, VariantString(inputdata.value), sizeof(parseString));

    // Get the start & end frames
    char* pszParam = strtok(parseString, " ");
    if (pszParam && pszParam[0]) {
        int iFrameStart = atoi(pszParam);

        pszParam = strtok(NULL, " ");
        if (pszParam && pszParam[0]) {
            int iFrameEnd = atoi(pszParam);

            pszParam = strtok(NULL, " ");
            if (pszParam && pszParam[0]) {
                float flFramerate = atof(pszParam);

                pszParam = strtok(NULL, " ");
                if (pszParam && pszParam[0]) {
                    bool bWrap = atoi(pszParam) != 0;

                    // Got all the parameters. Save 'em and return;
                    m_iFrameStart = iFrameStart;
                    m_iFrameEnd = iFrameEnd;
                    m_flFramerate = flFramerate;
                    m_bWrap = bWrap;
                    m_nModifyMode = MATERIAL_MODIFY_MODE_ANIM_SEQUENCE;
                    m_bNewAnimCommandsSemaphore = !m_bNewAnimCommandsSemaphore;
                    return;
                }
            }
        }
    }

    Warning("%s (%s) received StartAnimSequence input without correct parameters. Syntax: <Frame Start> <Frame End> <Frame Rate> <Loop>\nSetting <Frame End> to -1 uses the last frame of the texture. <Loop> should be 1 or 0.\n", GetClassname(), GetDebugName());
}

// server.dll:0x88fe30
void CMaterialModifyControl::InputStartFloatLerp(inputdata_t& inputdata) {
    char parseString[255];
    _V_strncpy(parseString, VariantString(inputdata.value), sizeof(parseString));

    // Get the start & end values
    char* pszParam = strtok(parseString, " ");
    if (pszParam && pszParam[0]) {
        float flStartValue = atof(pszParam);

        pszParam = strtok(NULL, " ");
        if (pszParam && pszParam[0]) {
            float flEndValue = atof(pszParam);

            pszParam = strtok(NULL, " ");
            if (pszParam && pszParam[0]) {
                float flTransitionTime = atof(pszParam);

                pszParam = strtok(NULL, " ");
                if (pszParam && pszParam[0]) {
                    // The loop flag is parsed but not implemented for float lerps.
                    bool bWrap = atoi(pszParam) != 0;
                    (void)bWrap;

                    // Got all the parameters. Save 'em and return;
                    m_flFloatLerpStartValue = flStartValue;
                    m_flFloatLerpEndValue = flEndValue;
                    m_flFloatLerpTransitionTime = flTransitionTime;
                    m_nModifyMode = MATERIAL_MODIFY_MODE_FLOAT_LERP;
                    m_bNewAnimCommandsSemaphore = !m_bNewAnimCommandsSemaphore;
                    return;
                }
            }
        }
    }

    Warning("%s (%s) received StartFloatLerp input without correct parameters. Syntax: <Start Value> <End Value> <Transition Time> <Loop>\n<Loop> should be 1 or 0.\n", GetClassname(), GetDebugName());
}
