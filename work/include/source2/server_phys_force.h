#pragma once
// src: RTTI (.?AVCPhysForce@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CPhysForce 0x4a0 [6 fields], base CPointEntity);
//      reads server_entities.h read-only.
// Standalone Source 2 server CPhysForce header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "server_phys_world.h"

// src: RTTI .?AVCConstantForceController@@ : IMotionEvent (vtable 0xf4e898, 2 slots); SDK physconstraint.cpp
class CConstantForceController : public IMotionEvent {
public:
    virtual void ForceSlot1(); // guess: second slot of vtable 0xf4e898 (0x89e6e0), no caller named

    void SetConstantForce(const Vector& linear, const Vector& angular) {
        m_linear = linear;
        m_angular = angular;
        // cache these for scaling later
        m_linearSave = linear;
        m_angularSave = angular;
    }
    void ScaleConstantForce(float scale) {
        m_linear = m_linearSave * scale;
        m_angular = m_angularSave * scale;
    }

    int m_controlType;     // +0x08
    Vector m_linear;       // +0x0c
    Vector m_angular;      // +0x18
    Vector m_linearSave;   // +0x24
    Vector m_angularSave;  // +0x30
};
static_assert(sizeof(CConstantForceController) == 0x40, "CConstantForceController size");

// src: public Source SDK physconstraint.cpp
#define SF_THRUST_STARTACTIVE 0x0001
#define SF_THRUST_FORCE 0x0002
#define SF_THRUST_TORQUE 0x0004
#define SF_THRUST_LOCAL_ORIENTATION 0x0008
#define SF_THRUST_MASS_INDEPENDENT 0x0010
#define SF_THRUST_IGNORE_POS 0x0020


// ---- CPhysForce (schema server.dll.json: sizeof 0x4a0, 6 fields, base CPointEntity) ----
class CPhysForce : public CPointEntity {
public:
    // src: schema class ops server.dll:0x8a2080 / 0x8a21a0 (inline base constructor; SDK CPhysForce::CPhysForce)
    CPhysForce() {
        m_pController = nullptr;
        m_wasRestored = false;
    }
    typedef CPointEntity BaseClass;
    void Activate(int nActivateType) override; // slot 9, server.dll:0x89f080 (496 B)
    void UpdateOnRemove() override; // server.dll:0x89ef10 (93 B)
    void OnRestore() override; // slot 17, server.dll:0x89f040 (52 B)

    virtual void SetupForces(IPhysicsObjectBody* pPhys, Vector& linear, Vector& angular) = 0; // slot 210 (+0x690)
    virtual void OnActivate() {}                                                              // slot 211 (+0x698)
    void ForceOn();
    void ForceOff();      // server.dll:0x89f620 (think function)
    void ActivateForce(); // server.dll:0x89f460
    void ScaleForce(float scale);
    void InputActivate(inputdata_t& inputdata);   // server.dll:0x89f270 (data description 0x89e910)
    void InputForceScale(inputdata_t& inputdata); // server.dll:0x89f340 (data description 0x89e910)

    IPhysicsMotionController* m_pController; // +0x440
    CUtlSymbolLarge m_nameAttach = { nullptr }; // +0x448
    float m_force;                       // +0x450
    float m_forceTime;                   // +0x454
    CBaseHandle m_attachedObject;        // +0x458
    bool m_wasRestored;                  // +0x45c
    uint8_t m_nAlign45d[3];              // +0x45d..+0x460
    CConstantForceController m_integrator;  // +0x460..+0x4a0
};
static_assert(offsetof(CPhysForce, m_pController) == 0x440, "CPhysForce::m_pController");
static_assert(offsetof(CPhysForce, m_nameAttach) == 0x448, "CPhysForce::m_nameAttach");
static_assert(offsetof(CPhysForce, m_wasRestored) == 0x45c, "CPhysForce::m_wasRestored");
static_assert(offsetof(CPhysForce, m_integrator) == 0x460, "CPhysForce::m_integrator");
static_assert(sizeof(CPhysForce) == 0x4a0, "CPhysForce size");

// ---- CPhysThruster / CPhysTorque (schema server.dll.json: sizeof 0x4b0, 1 field each, base CPhysForce 0x4a0) ----
// src: RTTI .?AVCPhysThruster@@ (vtable 0xf4d4a0), .?AVCPhysTorque@@; SDK physconstraint.cpp
class CPhysThruster : public CPhysForce {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    void SetupForces(IPhysicsObjectBody* pPhys, Vector& linear, Vector& angular) override; // server.dll:0x89f8b0 (496 B)
    void OnActivate() override; // server.dll:0x89f770 (313 B)

    Vector m_localOrigin; // +0x4a0
};
static_assert(offsetof(CPhysThruster, m_localOrigin) == 0x4a0, "CPhysThruster::m_localOrigin");
static_assert(sizeof(CPhysThruster) == 0x4b0, "CPhysThruster size");

class CPhysTorque : public CPhysForce {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    void SetupForces(IPhysicsObjectBody* pPhys, Vector& linear, Vector& angular) override; // server.dll:0x89fc90

    Vector m_axis; // +0x4a0
};
static_assert(offsetof(CPhysTorque, m_axis) == 0x4a0, "CPhysTorque::m_axis");
static_assert(sizeof(CPhysTorque) == 0x4b0, "CPhysTorque size");
