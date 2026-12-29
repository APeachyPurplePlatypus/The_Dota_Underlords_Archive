#pragma once
// src: RTTI client.dll ICameraManager, CBaseCameraManager, CDACCameraManager
#include "gameeventlistener.h"
#include "gamemessage_hooks.h"
#include "client_base_camera_ops.h"
#include "client_dac_input.h"
#include "mathlib/vector.h"
#include "networkvar.h"
#include "client_dac_camera_view_two_combatants.h"

// After the entity headers the timer is the shared class with the SDK's member functions. A unit without them (tus/utility_scalar_dtors.cpp
// also holds server classes, which client_entities.h does not go with) gets the layout only.
#ifdef SOURCE2_MATHLIB_VECTOR_HAS_SDK_ASSIGN
#include "client_countdown_timer.h"
#else
// src: schema CountdownTimer, client vtable 0xe5fd18 (see also server_timers.h).
class CSchemaClassBinding;
class CountdownTimer {
public:
    virtual CSchemaClassBinding* Schema_DynamicBinding();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();

    CountdownTimer() : m_duration(0.0f), m_timestamp(-1.0f) {}
    void Invalidate() { m_timestamp = -1.0f; }

    CNetworkVar(float, m_duration);
    CNetworkVar(float, m_timestamp);
};
static_assert(sizeof(CountdownTimer) == 0x10, "client timer");
#endif

namespace panorama { class CPanel2D; }
class CSimpleCamera;
class CUserMessageCameraTransition; // usermessages.proto

class ICameraManager {
public:
    virtual ~ICameraManager();
    virtual void v01();
    virtual void Update(); // slot 2 (+0x10): client.dll:0x816ed0; guess: name
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual float GetCurrentTime();                                           // slot 8 (+0x40): client.dll:0x817ba0 guess: name
    virtual void TransitionToCamera(CBaseCamera* pCamera, float flDuration); // slot 9 (+0x48): client.dll:0x816e6a guess: name
    virtual void SetCamera(CBaseCamera* pCamera);                            // slot 10 (+0x50): client.dll:0x816e62 guess: name
    virtual void ResetToDefaultCamera();                                     // slot 11 (+0x58): client.dll:0x8172e0 calls SetCamera(m_pDefaultCamera); guess: name
    virtual void v12();
    virtual void v13();
    virtual bool IsTransitioning(); // slot 14 (+0x70): client.dll:0x8172f0 guess: name
    virtual bool IsDefaultCamera(CBaseCamera* pCamera); // slot 15 (+0x78): client.dll:0x817300; guess: name
    virtual void v16();
    virtual float GetTransitionFraction(); // slot 17 (+0x88): called by client.dll:0x8174a1 guess: name
    virtual void v18();
    virtual void v19();
    virtual const Vector& GetCameraPosition(); // slot 20 (+0xa0): client.dll:0x817400 guess: name
    virtual const Vector& GetCameraTarget();   // slot 21 (+0xa8): client.dll:0x817540 guess: name
    virtual const QAngle& GetCameraAngles();   // slot 22 (+0xb0): client.dll:0x817680 guess: name
    virtual void v23();
    virtual float GetCameraFOV();              // slot 24 (+0xc0): client.dll:0x817890 guess: name
    virtual float ScaleFogStart(float flStart); // slot 25 (+0xc8): client.dll:0x63b560, called by GetFogStart 0x8ab413 guess: name
    virtual float ScaleFogEnd(float flEnd);     // slot 26 (+0xd0): client.dll:0x63b5b0, called by GetFogEnd 0x8ab5a3 guess: name
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual CBaseCamera* GetActiveCamera() = 0; // slot 30, client.dll:0x817b90
    virtual void v31();
    virtual void v32();
    virtual void GetDepthOfFieldParams(float* pParams); // slot 33 (+0x108): client.dll:0x817bf0 guess: name
};

class CBaseCameraManager : public ICameraManager, public CGameEventListener {
public:
    ~CBaseCameraManager() override;
    void Update() override; // src: client.dll:0x816ed0
    void FireGameEvent(IGameEvent*) override;
    CBaseCamera* GetActiveCamera() override;
    const Vector& GetCameraPosition() override;
    const Vector& GetCameraTarget() override;
    const QAngle& GetCameraAngles() override;
    virtual void v34();
    virtual bool InitCamera(CBaseCamera* pCamera, unsigned int nCameraType, const CUserMessageCameraTransition& msg); // slot 35 (+0x118): client.dll:0x816e36 guess: name
    virtual void v36();
    virtual void v37();
    void OnCameraTransition(const CUserMessageCameraTransition& msg); // client.dll:0x816de0 guess: name; handler registered at 0x818037
    virtual void OnGameActivate();   // src: str client.dll:0xe7d6d0 (slot 38, +0x130)
    virtual void OnGameDeactivate(); // src: guess - RTTI CBaseCameraManager/CDACCameraManager slot 39 (+0x138), client.dll:0x63b270

    // src: guess - default camera creation and demo_skip registration at 0x817e70.
    int m_nDefaultCamera;
    CBaseCamera* m_pDefaultCamera;
    CBaseCamera* m_pActiveCamera;
    CBaseCamera* m_pPreviousCamera;
    bool m_bTransitioning;           // +0x38
    float m_flTransitionStartTime;   // +0x3c
    float m_flTransitionDuration;    // +0x40
    float m_flTransitionFraction;    // +0x44
    int m_nDemoSkipListener;         // +0x48
    CAutoGameMessageHooks m_MessageHooks; // +0x50..+0x70
};
static_assert(offsetof(CBaseCameraManager, m_bTransitioning) == 0x38, "CBaseCameraManager::m_bTransitioning");
static_assert(offsetof(CBaseCameraManager, m_MessageHooks) == 0x50, "CBaseCameraManager::m_MessageHooks");
static_assert(sizeof(CBaseCameraManager) == 0x70, "input handler follows base manager");

// The state of a camera that the views blend. guess: names; src: client.dll:0x63e0a0 fills it from a camera (two records of the
// camera manager, +0xb0 and +0x168), 0x63e260 writes it to a camera.
struct DACCameraParams {
    DACCameraParams() // expanded in client.dll:0x63b8f0
        : m_vecOrigin(vec3_origin), m_vecTarget(vec3_origin), m_flFOV(0.0f), m_bUnknown1c(false), m_flZNear(0.0f), m_flZFar(0.0f),
          m_flDofNearBlurry(0.0f), m_flDofNearCrisp(0.0f), m_flDofFarCrisp(0.0f), m_flDofFarBlurry(0.0f),
          m_flDofTiltToGround(0.0f), m_flUnknown3c(0.0f), m_flUnknown40(0.0f) {}
    void SetFromCamera(CBaseCamera* pCamera); // src: client.dll:0x63e0a0

    Vector m_vecOrigin;         // +0x00
    Vector m_vecTarget;         // +0x0c the point on the ground (z = 0) that the camera looks at
    float m_flFOV;              // +0x18
    bool m_bUnknown1c;          // +0x1c CBaseCamera +0x70
    float m_flZNear;            // +0x20
    float m_flZFar;             // +0x24
    float m_flDofNearBlurry;    // +0x28
    float m_flDofNearCrisp;     // +0x2c
    float m_flDofFarCrisp;      // +0x30
    float m_flDofFarBlurry;     // +0x34
    float m_flDofTiltToGround;  // +0x38
    float m_flUnknown3c;        // +0x3c CBaseCamera +0x74
    float m_flUnknown40;        // +0x40 CBaseCamera +0x78
};
static_assert(sizeof(DACCameraParams) == 0x44, "DACCameraParams size");

void BlendDACCameraParams(const DACCameraParams& from, const DACCameraParams& to, float flFraction,
                          DACCameraParams* pOut); // src: client.dll:0x63e550; guess: name
void ApplyDACCameraParams(CSimpleCamera* pCamera, const DACCameraParams& params); // src: client.dll:0x63e260; guess: name

// src: RTTI CDACCameraViewTraveling, client.dll
class CDACCameraViewTraveling : public CDACCameraView {
public:
    void OnEnter() override;
    void OnExit() override;                              // src: client.dll:0x63b770
    void ApplyToCamera(CSimpleCamera* pCamera) override; // src: client.dll:0x63b7a0
    int m_nTarget; // src: guess - reset to -1 at 0x63b8e0
    float m_flStartTime;
    float m_flDuration; // elapsed time comparison at 0x63b88b
};
static_assert(sizeof(CDACCameraViewTraveling) == 0x18, "deleting destructor at 0x63afc0");
class CDACCameraParamsBlender {
public:
    virtual ~CDACCameraParamsBlender();
    CUtlVector<CDACCameraView*> m_Views;
    Vector m_vecOffset;
    bool m_bBlending;
    DACCameraParams m_Params;
};
static_assert(sizeof(CDACCameraParamsBlender) == 0x78, "CDACCameraParamsBlender size");

// src: RTTI .?AVCDACCameraViewGame@@ (vtable client.dll:0xe2f5a0). guess: every member name.
class CDACCameraViewGame : public CDACCameraView {
public:
    void ApplyToCamera(CSimpleCamera* pCamera) override; // src: client.dll:0x639c20
    float GetZoom() const; // src: client.dll:0x638cf0

    int32_t m_nUnknown08;                             // +0x08 -1
    CDACCameraParamsBlender m_Blender;                // +0x10 the 0x78 bytes of the base class
    CountdownTimer m_ZoomTimer;                       // +0x88
    float m_flZoom;                                   // +0x98 0..1, the value at the end of the timer
    float m_flZoomStart;                              // +0x9c the value at its start
    float m_flBlendStartTime;                         // +0xa0
    float m_flBlendDuration;                          // +0xa4
    float m_flBlendFraction;                          // +0xa8
};
static_assert(offsetof(CDACCameraViewGame, m_ZoomTimer) == 0x88, "CDACCameraViewGame::m_ZoomTimer");
static_assert(offsetof(CDACCameraViewGame, m_flBlendFraction) == 0xa8, "CDACCameraViewGame::m_flBlendFraction");

// src: RTTI primary vtable 0xe2f638, IInputHandler +0x70.
// src: guess - field names from construction (0x638e30) and view switching (0x63b330).
class CDACCameraManager : public CBaseCameraManager, public IInputHandler {
public:
    CDACCameraManager();
    ~CDACCameraManager() override;
    void OnGameActivate() override;
    void Update() override; // src: client.dll:0x63b330 (slot 2)

    CDACCameraView* SetCurrentView(int nView, float flBlendTime); // src: client.dll:0x63b600; guess: name
    void UpdateView();                                            // src: client.dll:0x63b8f0; guess: name
    void UpdateHudPanel(panorama::CPanel2D* pPanel);              // src: client.dll:0x63bca0; guess: name
    void ScrollCamera(int nDelta);                                // src: client.dll:0x63c2a0; guess: name (dac_scroll_camera_up)
    CDACCameraView* GetView(int nView) const { // guess: name
        CDACCameraView* pView = nullptr;
        if (nView < m_Views.Count())
            pView = m_Views[nView];
        return pView;
    }

    int32_t OnInputEvent(const void* pEvent, int32_t nFlags) override;
    void UpdateTouchTilt(const void* pEvent); // src: guess - client.dll:0x63b040 reads cursor position and updates camera tilt

    bool m_bHandlingInput;
    CDACCameraParamsBlender m_Blender;
    CUtlVector<CDACCameraView*> m_Views;
    int m_nCurrentView;
    CountdownTimer m_ViewTimer;
    Vector m_vecTarget;
    float m_flViewPitch;   // +0x134 atan2 of the view direction (client.dll:0x63b4e1)
    int m_nTarget;         // +0x138
    Vector m_vecFocus;     // +0x13c
    float m_flPitch;       // +0x148
    float m_flYaw;         // +0x14c
    bool m_bTracking;      // +0x150 cleared by "-dac_tilt_camera_modifier" (client.dll:0x63c505)
    CountdownTimer m_TrackingTimer;
    DACCameraParams m_TrackingParams; // +0x168
    int m_eTrackingEase;              // +0x1ac guess: name (1..3 select the curve of the blend, client.dll:0x63bbc5)
};
static_assert(offsetof(CDACCameraManager, m_Views) == 0xf8, "view list");
static_assert(offsetof(CDACCameraManager, m_bTracking) == 0x150, "CDACCameraManager::m_bTracking");
static_assert(offsetof(CDACCameraManager, m_TrackingTimer) == 0x158, "CDACCameraManager::m_TrackingTimer");
static_assert(offsetof(CDACCameraManager, m_ViewTimer) == 0x118, "view timer");
static_assert(offsetof(CBaseCamera, m_flFOV) == 0x50, "camera FOV");
static_assert(sizeof(CDACCameraManager) == 0x1b0, "deleting destructor at 0x63a760");

CDACCameraManager* GetDACCameraManager(int nSplitSlot); // src: client.dll:0x638e30
