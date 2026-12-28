#pragma once
#include <stddef.h>
#include "client_entities.h"
#include "client_dac_camera_manager.h"
#include "client_dac_ui_underlord_scene_panel.h" // CDAC_UI_ScenePanel
#include "client_countdown_timer.h"
#include "mathlib/vector_inlines.h"
#include "tier0/basetypes.h"
#include "tier0_memalloc.h"
#include "mathlib_types.h" // Vector2D

namespace panorama { class IUIEvent; }

// guess: name
struct MapBox_t {
    Vector m_vMins;
    Vector m_vMaxs;
};

// The camera of the map, 0x328 bytes from zeroed memory. guess: every name in this class.
class CChallengeMapCamera {
public:
    static void* operator new(size_t nSize) {
        void* pMem = g_pMemAlloc->Alloc(nSize);
        if (pMem)
            memset(pMem, 0, nSize);
        return pMem;
    }
    CChallengeMapCamera();                     // src: client.dll:0xa6d30
    void SetScene(CDAC_UI_ScenePanel* pScene); // src: client.dll:0xa3220
    // The event is sent when the camera arrives (client.dll:0xabed0 passes a DACChallengeWorldMapSelectChallenge). guess: name
    void MoveTo(Vector vTarget, float flZoom, float flDelay, float flDuration, panorama::IUIEvent* pArrivalEvent, float flEventDelay); // src: client.dll:0xa4830

    float GetZoomAt(const Vector& vPoint); // src: client.dll:0xa4da0; guess: name
    void ClampToBounds(Vector* pvPosition); // src: client.dll:0xa5590; guess: name
    float GetDistance(Vector vPoint); // src: client.dll:0xa5090; guess: name
    void Drag(Vector2D vPosition); // src: client.dll:0xa4a40; guess: name

    void EndTransition(); // src: client.dll:0xa5720; guess: name

    // guess: name. Expanded in client.dll:0xadd30.
    void OnMouseMove(Vector2D vPosition) {
        if (m_bDragging)
            Drag(vPosition);
    }

    // guess: name. Expanded in client.dll:0xae6e4. The camera goes on with the speed of the last step of the drag.
    void EndDrag(bool bDragging) {
        m_bDragging = bDragging;
        float flInvTime = 1.0f / Max(ReadClientCurTime() - m_flLastUpdateTime, 1.0f / 60.0f);
        m_vVelocity = m_vDragDelta * flInvTime;
    }

    bool Update();       // src: client.dll:0xa34b0; true when the position moved
    void StepPosition(float flDeltaTime, Vector* pvPosition, Vector* pvVelocity); // src: client.dll:0xa3640
    void GetParams(Vector vPosition, float flZoom, DACCameraParams* pParams); // src: client.dll:0xa39c0; guess: name
    void ApplyToScene(); // src: client.dll:0xa3c00

    CDAC_UI_ScenePanel* m_pScene;  // +0x000
    CBaseHandle m_hCamera;         // +0x008
    Vector m_vPosition;            // +0x00c
    Vector m_vVelocity;            // +0x018
    float m_flTargetZoom;          // +0x024
    float m_flCurrentZoom;         // +0x028
    DACCameraParams m_OverviewParams;    // +0x02c of the scene's own camera (client.dll:0xa3220)
    DACCameraParams m_CurrentParams;     // +0x070 what ApplyToScene writes to the scene
    float m_flStartZoom;                 // +0x0b4 a movement to a point: from here
    Vector m_vStartPosition;             // +0x0b8
    DACCameraParams m_StartParams;       // +0x0c4
    float m_flEndZoom;                   // +0x108 to here
    Vector m_vEndPosition;               // +0x10c
    DACCameraParams m_EndParams;         // +0x118
    CountdownTimer m_MoveTimer;          // +0x160
    DACCameraParams m_Unk170[3];         // +0x170 a second blend (client.dll:0xa3c00)
    CountdownTimer m_Unk240;             // +0x240
    CountdownTimer m_Unk250;             // +0x250
    bool m_bUnk260;                      // +0x260
    DACCameraParams m_BlendedParams;     // +0x264 where the next movement starts
    bool m_bDragging;              // +0x2a8
    Vector m_vDragDelta;           // +0x2ac
    Vector m_vDragPoint;           // +0x2b8 the point of the map under the mouse
    uint8_t m_Opaque2C4[0x08];     // +0x2c4..+0x2cc // RULE-EXCEPTION: filler-member, opaque camera state
    float m_flLastUpdateTime;      // +0x2cc
    const char* m_pszZoomedInCamera;  // +0x2d0 names of two cameras in the scene
    const char* m_pszZoomedOutCamera; // +0x2d8
    // The names of the cameras of an area: prefix, number of the area, suffix ("%s%d%s" in client.dll:0xa5290).
    const char* m_pszAreaCameraPrefix;      // +0x2e0 "cam_area_"; guess: name
    const char* m_pszAreaCameraStartSuffix; // +0x2e8 "_start"; guess: name
    const char* m_pszAreaCameraEndSuffix;   // +0x2f0 "_end"; guess: name
    MapBox_t m_Bounds;             // +0x2f8
    panorama::IUIEvent* m_pArrivalEvent; // +0x310 sent when a movement ends
    panorama::IUIEvent* m_pUnkEvent;     // +0x318
    float m_flArrivalEventDelay;         // +0x320 > 0: sent with a delay
};
static_assert(offsetof(CChallengeMapCamera, m_vPosition) == 0x0c, "m_vPosition");
static_assert(offsetof(CChallengeMapCamera, m_flCurrentZoom) == 0x28, "m_flCurrentZoom");
static_assert(offsetof(CChallengeMapCamera, m_MoveTimer) == 0x160, "m_MoveTimer");
static_assert(offsetof(CChallengeMapCamera, m_pArrivalEvent) == 0x310, "m_pArrivalEvent");
static_assert(offsetof(CChallengeMapCamera, m_bDragging) == 0x2a8, "m_bDragging");
static_assert(offsetof(CChallengeMapCamera, m_flLastUpdateTime) == 0x2cc, "m_flLastUpdateTime");
static_assert(offsetof(CChallengeMapCamera, m_pszAreaCameraPrefix) == 0x2e0, "m_pszAreaCameraPrefix");
static_assert(offsetof(CChallengeMapCamera, m_Bounds) == 0x2f8, "m_Bounds");
static_assert(sizeof(CChallengeMapCamera) == 0x328, "CChallengeMapCamera size");
