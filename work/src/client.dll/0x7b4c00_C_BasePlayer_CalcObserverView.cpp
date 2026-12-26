// src: RTTI (.?AVC_BasePlayer@@ in client.dll); public Source SDK 2013 c_baseplayer.cpp
//      CalcObserverView (client.dll:0x7b4c00, 236 B).
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#include "source2/client_entities.h"

enum {
    OBS_MODE_NONE = 0,
    OBS_MODE_DEATHCAM,
    OBS_MODE_FREEZECAM,
    OBS_MODE_FIXED,
    OBS_MODE_IN_EYE,
    OBS_MODE_CHASE,
    OBS_MODE_ROAMING,
};

// client.dll:0x7b4c00 (236 B)
void C_BasePlayer::CalcObserverView(Vector& eyeOrigin, QAngle& eyeAngles, float& fov) {
    switch (GetObserverMode()) {
    case OBS_MODE_NONE:
        break;
    case OBS_MODE_DEATHCAM:
        CalcDeathCamView(eyeOrigin, eyeAngles, fov);
        break;
    case OBS_MODE_ROAMING:
    case OBS_MODE_FIXED:
        CalcRoamingView(eyeOrigin, eyeAngles, fov);
        break;
    case OBS_MODE_IN_EYE:
        CalcInEyeCamView(eyeOrigin, eyeAngles, fov);
        break;
    case OBS_MODE_CHASE:
        CalcChaseCamView(eyeOrigin, eyeAngles, fov);
        break;
    case OBS_MODE_FREEZECAM:
        CalcFreezeCamView(eyeOrigin, eyeAngles, fov);
        break;
    }
}
