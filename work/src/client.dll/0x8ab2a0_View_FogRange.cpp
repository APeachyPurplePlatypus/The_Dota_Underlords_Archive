// src: public Source SDK 2013 game/client/view.cpp (GetFogStart, GetFogEnd: names and bodies); the camera manager call at
//   the end is this game's own (RTTI CDACCameraManager slots 25 and 26)
//   the clock is the globals field +0x20 (render time by this use; client_entities.h names it a frame time as a guess)
//   GetFogStart 0x8ab2a0 (398 B), GetFogEnd 0x8ab430 (398 B)
#define CLIENT_DLL
#include "../../include/source2/client_entities.h"
#include "../../include/source2/client_dac_camera_manager.h"
#include "../../include/source2/client_fog_values.h"
#include "../../include/source2/tier1/convar.h"

extern ConVar fog_override; // src: client.dll:0x117d190
extern ConVar fog_start;    // src: client.dll:0x117d220
extern ConVar fog_end;      // src: client.dll:0x117d2b0

CDACCameraManager* GetDACCameraManager(int nSplitSlot); // src: client.dll:0x638e30

// src: public Source SDK mathlib.h
inline float FLerp(float f1, float f2, float t) { return f1 + (f2 - f1) * t; }

// client.dll:0x8ab2a0 (398 B)
float GetFogStart(FogValues_t* pFogParams, bool ignoreOverride) {
    if (!pFogParams)
        return 0.0f;

    if (fog_override.GetInt() && !ignoreOverride) {
        if (fog_start.GetFloat() == -1.0f)
            return pFogParams->start;
        else
            return fog_start.GetFloat();
    } else {
        if (pFogParams->lerptime > ReadClientFrameTime()) {
            if (pFogParams->start != pFogParams->startLerpTo) {
                if (pFogParams->lerptime > ReadClientFrameTime()) {
                    float flPercent = 1.0f - ((pFogParams->lerptime - ReadClientFrameTime()) / pFogParams->duration);

                    return FLerp(pFogParams->start, pFogParams->startLerpTo, flPercent);
                } else {
                    if (pFogParams->start != pFogParams->startLerpTo) {
                        pFogParams->start = pFogParams->startLerpTo;
                    }
                }
            }
        }

        return GetDACCameraManager(-1)->ScaleFogStart(pFogParams->start);
    }
}

// client.dll:0x8ab430 (398 B)
float GetFogEnd(FogValues_t* pFogParams, bool ignoreOverride) {
    if (!pFogParams)
        return 0.0f;

    if (fog_override.GetInt() && !ignoreOverride) {
        if (fog_end.GetFloat() == -1.0f)
            return pFogParams->end;
        else
            return fog_end.GetFloat();
    } else {
        if (pFogParams->lerptime > ReadClientFrameTime()) {
            if (pFogParams->end != pFogParams->endLerpTo) {
                if (pFogParams->lerptime > ReadClientFrameTime()) {
                    float flPercent = 1.0f - ((pFogParams->lerptime - ReadClientFrameTime()) / pFogParams->duration);

                    return FLerp(pFogParams->end, pFogParams->endLerpTo, flPercent);
                } else {
                    if (pFogParams->end != pFogParams->endLerpTo) {
                        pFogParams->end = pFogParams->endLerpTo;
                    }
                }
            }
        }

        return GetDACCameraManager(-1)->ScaleFogEnd(pFogParams->end);
    }
}
