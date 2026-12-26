// src: RTTI (.?AVCPointCamera@@ in server.dll); datadesc str "InputChangeFOV" / "ChangeFOV" (server.dll:0x3d2150);
//      think str "ChangeFOVThink" (server.dll:0x3d1d70).
// Reconstructed CPointCamera::InputChangeFOV (server.dll:0x3d1bf0, 380 B).
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/point_camera_g13.h"
#include "source2/entity_io.h"

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen); // src: imp:tier0.dll!_V_strncpy
extern "C" char* strtok(char* pStr, const char* pDelim); // src: ucrt server.dll:0xc1b77c
extern "C" double atof(const char* pszValue);            // src: ucrt server.dll:0xc18c4c

// server.dll:0x3d1bf0 (380 B)
void CPointCamera::InputChangeFOV(inputdata_t& inputdata)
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
        void (CPointCamera::*pmf)();
        void (*pfn)();
    } thinkFn = { &CPointCamera::ChangeFOVThink };
    SetThink(thinkFn.pfn, 0.0f, nullptr, nullptr);
    SetNextThink(!gpGlobals ? 0.0f : gpGlobals->GetCurTime(), nullptr);
}
