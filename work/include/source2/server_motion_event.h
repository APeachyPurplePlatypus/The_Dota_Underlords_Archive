#pragma once
// src: RTTI .?AVIMotionEvent@@ (Source SDK vphysics name). One slot; secondary base of CTriggerPhysics (+0x7e0),
//      CKeepUpright (+0x440) and base of CConstantForceController (embedded in CPhysForce at +0x460).
// NOTE: client_entity_dissolve.h declares a client IMotionEvent with the SDK Simulate signature: do not include both.

class IMotionEvent {
public:
    virtual void Simulate(); // slot 0 (+0x00)
};
static_assert(sizeof(IMotionEvent) == 0x08, "IMotionEvent size");
