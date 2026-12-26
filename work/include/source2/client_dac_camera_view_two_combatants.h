#pragma once
// src: RTTI (.?AVCDACCameraViewTrackingTwoCombatants@@, .?AVCDACCameraView@@ in client.dll)
//      client.dll:0x63a600, 0x63a690
// Canonical Source 2 CDACCameraViewTrackingTwoCombatants header (reads tier0_memalloc.h read-only).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "tier0_memalloc.h"
#include "client_simple_camera.h"

struct CDacCamVec3 {
    float x;
    float y;
    float z;
};
static_assert(sizeof(CDacCamVec3) == 0x0c, "CDacCamVec3 size");

class IDacTrackedCombatantCamera {
public:
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual void Update();                     // slot 3 (+0x18)
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual const CDacCamVec3& GetOrigin();    // slot 12 (+0x60)
    virtual void v13();
    virtual const CDacCamVec3& GetAngles();    // slot 14 (+0x70)
    virtual float GetFOV();                    // slot 15 (+0x78)
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual float GetZFar(float flDefault);    // slot 19 (+0x98)
    virtual float GetZNear(float flDefault);   // slot 20 (+0xa0)
};

class CDACCameraView {
public:
    virtual ~CDACCameraView() {}
    // src: guess - entry and exit callbacks at 0x63b720 and 0x63b770.
    virtual void OnEnter();
    virtual void OnExit();
    virtual void ApplyToCamera(CSimpleCamera* pCamera); // slot 3: client.dll:0x63b7a0 uses the camera's slots 12 and 14; guess: name
    virtual void v04();
    virtual void OnLayoutChanged(); // src: guess - HUD callbacks 0x1534f0 and 0x153570 call slot 5
};
static_assert(sizeof(CDACCameraView) == 0x08, "CDACCameraView size");

class CDACCameraViewTrackingTwoCombatants : public CDACCameraView {
public:
    IDacTrackedCombatantCamera* m_pCombatantA; // +0x08
    IDacTrackedCombatantCamera* m_pCombatantB; // +0x10
    int32_t m_nActiveTarget;                   // +0x18

    ~CDACCameraViewTrackingTwoCombatants() override;
    void ApplyToCamera(CSimpleCamera* pCamera) override; // src: client.dll:0x63a690
};
static_assert(offsetof(CDACCameraViewTrackingTwoCombatants, m_pCombatantA) == 0x08, "CDACCameraViewTrackingTwoCombatants::m_pCombatantA");
static_assert(offsetof(CDACCameraViewTrackingTwoCombatants, m_pCombatantB) == 0x10, "CDACCameraViewTrackingTwoCombatants::m_pCombatantB");
static_assert(offsetof(CDACCameraViewTrackingTwoCombatants, m_nActiveTarget) == 0x18, "CDACCameraViewTrackingTwoCombatants::m_nActiveTarget");
static_assert(sizeof(CDACCameraViewTrackingTwoCombatants) == 0x20, "CDACCameraViewTrackingTwoCombatants size");
