// src: C_PointCamera data description client.dll:0x28f8f0 ("InputChangeFOV" / "ChangeFOV"); schema C_PointCamera; twin of
//      server.dll:0x3d1bf0 (CPointCamera::InputChangeFOV)
#include "include/w156_client_point_camera.h"
#include "../../include/source2/entity_io.h"

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen); // src: imp:tier0.dll!_V_strncpy
extern "C" char* strtok(char* pStr, const char* pDelim); // src: ucrt client.dll:0xc458b4
extern "C" double atof(const char* pszValue);            // src: ucrt client.dll:0xc41b24

// client.dll:0x28f4e0 (380 B)
void C_PointCamera::InputChangeFOV(inputdata_t& inputdata)
{
    const char* pszValue = InputValueString(inputdata.value);
    char szBuf[256];
    _V_strncpy(szBuf, pszValue, 255);

    char* pTok = strtok(szBuf, " ");
    float flTarget;
    if (pTok) {
        flTarget = (float)atof(pTok);
        if (flTarget < 0.0f) {
            flTarget = 0.0f;
        }
        if (flTarget > 180.0f) {
            flTarget = 180.0f;
        }
    } else {
        flTarget = m_FOV;
    }
    m_TargetFOV = flTarget;

    pTok = strtok(nullptr, " ");
    float flTime;
    if (pTok) {
        double d = (float)atof(pTok);
        if (d < 0.05) {
            d = 0.05;
        }
        flTime = (float)d;
    } else {
        flTime = 1.0f;
    }

    m_DegreesPerSecond = (m_TargetFOV - m_FOV) / flTime;

    union {
        void (C_PointCamera::*pmf)();
        void* pfn;
    } thinkFn = { &C_PointCamera::ChangeFOVThink };
    FUN_25ba60(this, thinkFn.pfn, 0.0f, nullptr, nullptr);
    FUN_25bd40(this, ReadClientCurTime(), nullptr);
}
