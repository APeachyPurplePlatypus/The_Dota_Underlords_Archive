#pragma once
// src: RTTI .?AVIMotionEvent@@ (Source SDK vphysics name). One slot; secondary base of CTriggerPhysics (+0x7e0),
//      CKeepUpright (+0x440) and base of CConstantForceController (embedded in CPhysForce at +0x460).
// NOTE: client_entity_dissolve.h declares a client IMotionEvent with the SDK Simulate signature: do not include both.

class IPhysicsMotionController;
class IPhysicsObjectBody;
class Vector;

class IMotionEvent {
public:
    enum simresult_e {
        SIM_NOTHING = 0,
        SIM_LOCAL_ACCELERATION,
        SIM_LOCAL_FORCE,
        SIM_GLOBAL_ACCELERATION,
        SIM_GLOBAL_FORCE,
        SIM_GLOBAL_VELOCITY, // src: server.dll:0x9848a2 (returns 5); guess: name
    };

    virtual simresult_e Simulate(IPhysicsMotionController* pController, IPhysicsObjectBody* pObject, float deltaTime, Vector& linear, Vector& angular); // slot 0 (+0x00)
};
static_assert(sizeof(IMotionEvent) == 0x08, "IMotionEvent size");
