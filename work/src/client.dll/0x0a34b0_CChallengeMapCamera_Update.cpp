// src: disasm client.dll:0x0a34b0 (393 B); caller CDAC_DB_Page_Challenge_World_Map::Update (client.dll:0x0aa7d6);
//      globals g_pClientGlobalVars (0x105fa28); callees client.dll:0x0a3640, client.dll:0x0a3c00.
//      Class/method names: guess, matching CChallengeMapCamera in work/include/source2/client_dac_db_page_world_map.h.
#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"
#include "source2/mathlib/vector.h"
#include "source2/mathlib/vector_inlines.h"

class CDAC_UI_ScenePanel;

// src: guess - camera pose/transition sub-record copied in CChallengeMapCamera::MoveTo (client.dll:0x0a4830)
struct ChallengeMapCameraKeyframe_t {
    Vector m_vOrigin;          // +0x00
    QAngle m_angView;          // +0x0c
    float m_flPitch;           // +0x18
    float m_flYaw;             // +0x1c
    float m_flDistance;        // +0x20
    float m_flFOV;             // +0x24
    bool m_bHasOverride;       // +0x28
    float m_flLerpParam0;      // +0x2c
    float m_flLerpParam1;      // +0x30
    float m_flLerpParam2;      // +0x34
    float m_flLerpParam3;      // +0x38
    float m_flLerpParam4;      // +0x3c
    float m_flLerpParam5;      // +0x40
    float m_flLerpParam6;      // +0x44
    float m_flLerpParam7;      // +0x48
    float m_flExtra0;          // +0x4c
    float m_flExtra1;          // +0x50
    float m_flExtra2;          // +0x54
    float m_flExtra3;          // +0x58
    float m_flExtra4;          // +0x5c
};
static_assert(sizeof(ChallengeMapCameraKeyframe_t) == 0x60, "ChallengeMapCameraKeyframe_t size");

// src: guess - world map camera controller (0x328 B, allocated in client.dll:0x0aa784)
class CChallengeMapCamera {
public:
    // src: guess - advances spring/zoom interpolation and returns true if position moved > 0.01f
    bool Update();
    // src: guess - integrates camera position and velocity over flDeltaTime (client.dll:0x0a3640)
    void StepPosition(float flDeltaTime, Vector* pvPosition, Vector* pvVelocity);
    // src: guess - applies updated camera transform to scene panel (client.dll:0x0a3c00)
    void ApplyToScene();

    CDAC_UI_ScenePanel* m_pScene;                        // +0x000
    int32_t m_nMode;                                     // +0x008
    Vector m_vPosition;                                  // +0x00c
    Vector m_vVelocity;                                  // +0x018
    float m_flTargetZoom;                                // +0x024
    float m_flCurrentZoom;                               // +0x028
    float m_flMinZoom;                                   // +0x02c
    float m_flMaxZoom;                                   // +0x030
    Vector m_vFocusPoint;                                // +0x034
    Vector m_vTargetFocus;                               // +0x040
    QAngle m_angCurrent;                                 // +0x04c
    QAngle m_angTarget;                                  // +0x058
    Vector m_vPanOffset;                                 // +0x064
    Vector m_vSceneOrigin;                               // +0x070
    QAngle m_angSceneAngles;                             // +0x07c
    Vector m_vDragStart;                                 // +0x088
    Vector m_vDragCurrent;                               // +0x094
    Vector m_vInertia;                                   // +0x0a0
    Vector m_vClampOffset;                               // +0x0ac
    ChallengeMapCameraKeyframe_t m_StartKeyframe;        // +0x0b8..+0x118
    ChallengeMapCameraKeyframe_t m_TargetKeyframe;       // +0x118..+0x178
    ChallengeMapCameraKeyframe_t m_MidKeyframe;          // +0x178..+0x1d8
    ChallengeMapCameraKeyframe_t m_PrevKeyframe;         // +0x1d8..+0x238
    Vector m_vSplineTangent0;                            // +0x238
    Vector m_vSplineTangent1;                            // +0x244
    float m_flSplineWeight0;                             // +0x250
    float m_flSplineWeight1;                             // +0x254
    ChallengeMapCameraKeyframe_t m_ActiveKeyframe;       // +0x258..+0x2b8
    float m_flTransitionStartTime;                       // +0x2b8
    float m_flTransitionDuration;                        // +0x2bc
    float m_flTransitionElapsed;                         // +0x2c0
    float m_flTransitionAlpha;                           // +0x2c4
    float m_flTransitionEase;                            // +0x2c8
    float m_flLastUpdateTime;                            // +0x2cc
    float m_flZoomVelocity;                              // +0x2d0
    float m_flZoomAccel;                                 // +0x2d4
    float m_flPanSpeed;                                  // +0x2d8
    float m_flPanDamping;                                // +0x2dc
    float m_flEdgeMarginX;                               // +0x2e0
    float m_flEdgeMarginY;                               // +0x2e4
    float m_flTiltMin;                                   // +0x2e8
    float m_flTiltMax;                                   // +0x2ec
    float m_flYawMin;                                    // +0x2f0
    float m_flYawMax;                                    // +0x2f4
    Vector m_vBoundsMin;                                 // +0x2f8
    Vector m_vBoundsMax;                                 // +0x304
    void* m_pArrivalCallback;                            // +0x310
    void* m_pArrivalUserData;                            // +0x318
    float m_flArrivalDelay;                              // +0x320
    float m_flArrivalElapsed;                            // +0x324
};
static_assert(offsetof(CChallengeMapCamera, m_vPosition) == 0x0c, "m_vPosition");
static_assert(offsetof(CChallengeMapCamera, m_vVelocity) == 0x18, "m_vVelocity");
static_assert(offsetof(CChallengeMapCamera, m_flTargetZoom) == 0x24, "m_flTargetZoom");
static_assert(offsetof(CChallengeMapCamera, m_flCurrentZoom) == 0x28, "m_flCurrentZoom");
static_assert(offsetof(CChallengeMapCamera, m_flLastUpdateTime) == 0x2cc, "m_flLastUpdateTime");
static_assert(sizeof(CChallengeMapCamera) == 0x328, "CChallengeMapCamera size");

bool CChallengeMapCamera::Update() {
    float flDeltaTime = ReadClientCurTime() - m_flLastUpdateTime;
    if (flDeltaTime <= 0.0f) {
        m_flLastUpdateTime = ReadClientCurTime();
        return false;
    }
    m_flLastUpdateTime = ReadClientCurTime();

    Vector vOldPos = m_vPosition;
    StepPosition(flDeltaTime, &m_vPosition, &m_vVelocity);

    float flZoom = m_flCurrentZoom;
    float flTarget = m_flTargetZoom;
    m_flCurrentZoom = flZoom + fabsf(flZoom - flTarget) * flDeltaTime * ((flTarget - flZoom) * 15.0f);

    ApplyToScene();
    return vOldPos.DistTo(m_vPosition) > 0.01f;
}
