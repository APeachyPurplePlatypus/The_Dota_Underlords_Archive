#pragma once
// src: RTTI (.?AVCPhysHinge@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CPhysHinge 0x630, ConstraintSoundInfo 0x88,
//              VelocitySampler 0x14, SimpleConstraintSoundProfile 0x20,
//              constraint_hingeparams_t 0x40, constraint_axislimit_t 0x10, constraint_breakableparams_t 0x18,
//              base CPhysConstraint 0x498);
//      reads server_phys_constraint.h & server_entities.h read-only.
// Standalone Source 2 server CPhysHinge header.

#include <stddef.h>
#include <stdint.h>

#include "server_phys_constraint.h"

// src: RTTI .?AVIWatcherCallback@@ / .?AVIVPhysicsWatcher@@ (Source SDK watcher.h names); CPhysHinge vtable 0xf4a998 at
//      +0x498 has 3 slots: destructor thunk, 0x8a5c30, 0x8a5ba0.
class IWatcherCallback {
public:
    virtual ~IWatcherCallback(); // slot 0
};
class IVPhysicsWatcher : public IWatcherCallback {
public:
    virtual void NotifyVPhysicsStateChanged(void* pPhysics, CBaseEntity* pEntity, bool bAwake) = 0; // slot 1: CPhysHinge 0x8a5c30; guess: SDK name and argument list
    virtual void OnHingePhysicsUpdate(void* pContext, bool bApplyFriction) = 0; // slot 2: CPhysHinge 0x8a5ba0 (name of the recorded override; guess)
};
static_assert(sizeof(IVPhysicsWatcher) == 0x08, "IVPhysicsWatcher size");
typedef IVPhysicsWatcher IPhysHingeCallback; // older spelling of this header

// guess: type and member names
struct PhysJointLimits_t {
    float m_flMin; // +0x00
    float m_flMax; // +0x04
};

class IPhysHingeMotor {
public:
    // guess: all method names, from the use in the CPhysHinge inputs (server.dll:0x8a5590, 0x8a5700, 0x8a59e0)
    virtual void Hm0();
    virtual IPhysConstraintHandle* GetConstraint();          // slot 1 (+0x08): tested for null
    virtual void Hm2(); virtual void Hm3(); virtual void Hm4(); virtual void Hm5(); virtual void Hm6();
    virtual void Hm7(); virtual void Hm8(); virtual void Hm9(); virtual void Hm10();
    virtual void SetMotorMode(PhysMotorMode_t eMode);        // slot 11 (+0x58)
    virtual void Hm12();
    virtual void SetMotorTargetAngle(float flAngle);         // slot 13 (+0x68)
    virtual void Hm14();
    virtual void SetMotorFrequency(float flFrequency);       // slot 15 (+0x78)
    virtual void Hm16();
    virtual void SetMotorDampingRatio(float flDampingRatio); // slot 17 (+0x88)
    virtual void Hm18();
    virtual void SetMotorTargetVelocity(float flVelocity);   // slot 19 (+0x98): radians per second
    virtual void Hm20();
    virtual void SetMotorMaxTorque(float flTorque);          // slot 21 (+0xa8)
    virtual void Hm22();
    virtual void ApplyFriction(float flFriction); // slot 23 (+0xb8)
    virtual void Hm24(); virtual void Hm25(); virtual void Hm26();
    virtual void SetLimits(const PhysJointLimits_t& limits); // slot 27 (+0xd8)
    virtual void GetLimits(PhysJointLimits_t& limits);       // slot 28 (+0xe0)
    virtual float GetAngle();                                // slot 29 (+0xe8) server.dll:0x8a8110 compares it with both limits; guess: name
};

struct CPhysHingeMotor : public IPhysHingeMotor {
    explicit CPhysHingeMotor(IPhysConstraintHandle* pConstraint); // src: server.dll:0xbceee0

    IPhysConstraintHandle* m_pConstraint; // +0x08
};
static_assert(sizeof(CPhysHingeMotor) == 0x10, "CPhysHingeMotor size");

// ---- VelocitySampler (schema server.dll.json: sizeof 0x14, 3 fields) ----
struct VelocitySampler {
    Vector m_prevSample;       // +0x00
    float m_fPrevSampleTime;   // +0x0c
    float m_fIdealSampleRate;  // +0x10
};
static_assert(sizeof(VelocitySampler) == 0x14, "VelocitySampler size");

// ---- SimpleConstraintSoundProfile (schema server.dll.json: sizeof 0x20, 3 fields) ----
struct SimpleConstraintSoundProfile {
    virtual ~SimpleConstraintSoundProfile();

    uint32_t eKeypoints;                 // +0x08
    float m_keyPoints[2];                // +0x0c
    float m_reversalSoundThresholds[3];  // +0x14
};
static_assert(offsetof(SimpleConstraintSoundProfile, eKeypoints) == 0x08, "eKeypoints");
static_assert(offsetof(SimpleConstraintSoundProfile, m_reversalSoundThresholds) == 0x14, "m_reversalSoundThresholds");
static_assert(sizeof(SimpleConstraintSoundProfile) == 0x20, "SimpleConstraintSoundProfile size");

// ---- ConstraintSoundInfo (schema server.dll.json: sizeof 0x88, 8 fields) ----
struct ConstraintSoundInfo {
    virtual ~ConstraintSoundInfo();

    void OnActivate(CBaseEntity* pEntity); // server.dll:0x8af280; guess: name (initializes sound profile & sampler on entity activation)

    VelocitySampler m_vSampler;                 // +0x08 (0x14 B)
    uint32_t m_nSamplerAlign;                   // +0x1c
    SimpleConstraintSoundProfile m_soundProfile;// +0x20 (0x20 B)
    Vector m_forwardAxis;                       // +0x40 (0x0c B)
    uint32_t m_nForwardAxisAlign;               // +0x4c
    CUtlSymbolLarge m_iszTravelSoundFwd;        // +0x50
    CUtlSymbolLarge m_iszTravelSoundBack;       // +0x58
    uint64_t m_nTravelSoundBackExtra;           // +0x60
    CUtlSymbolLarge m_iszReversalSounds[3];     // +0x68 (0x18 B)
    bool m_bPlayTravelSound;                    // +0x80
    bool m_bPlayReversalSound;                  // +0x81
    uint8_t m_nPlaySoundAlign[6];               // +0x82
};
static_assert(offsetof(ConstraintSoundInfo, m_soundProfile) == 0x20, "m_soundProfile");
static_assert(offsetof(ConstraintSoundInfo, m_iszTravelSoundFwd) == 0x50, "m_iszTravelSoundFwd");
static_assert(offsetof(ConstraintSoundInfo, m_iszReversalSounds) == 0x68, "m_iszReversalSounds");
static_assert(offsetof(ConstraintSoundInfo, m_bPlayTravelSound) == 0x80, "m_bPlayTravelSound");
static_assert(sizeof(ConstraintSoundInfo) == 0x88, "ConstraintSoundInfo size");

// ---- constraint_axislimit_t (schema server.dll.json: sizeof 0x10, 4 fields) ----
struct constraint_axislimit_t {
    float flMinRotation;         // +0x00
    float flMaxRotation;         // +0x04
    float flMotorTargetAngSpeed; // +0x08
    float flMotorMaxTorque;      // +0x0c
};
static_assert(sizeof(constraint_axislimit_t) == 0x10, "constraint_axislimit_t size");

// ---- constraint_breakableparams_t (schema server.dll.json: sizeof 0x18, 5 fields) ----
struct constraint_breakableparams_t {
    float strength;         // +0x00
    float forceLimit;       // +0x04
    float torqueLimit;      // +0x08
    float bodyMassScale[2]; // +0x0c
    bool isActive;          // +0x14
    uint8_t m_nActiveAlign[3]; // +0x15
};
static_assert(offsetof(constraint_breakableparams_t, isActive) == 0x14, "isActive");
static_assert(sizeof(constraint_breakableparams_t) == 0x18, "constraint_breakableparams_t size");

// ---- constraint_hingeparams_t (schema server.dll.json: sizeof 0x40, 4 fields) ----
struct constraint_hingeparams_t {
    Vector worldPosition;                    // +0x00
    Vector worldAxisDirection;               // +0x0c
    constraint_axislimit_t hingeAxis;        // +0x18
    constraint_breakableparams_t constraint; // +0x28
};
static_assert(offsetof(constraint_hingeparams_t, hingeAxis) == 0x18, "hingeAxis");
static_assert(offsetof(constraint_hingeparams_t, constraint) == 0x28, "constraint");
static_assert(sizeof(constraint_hingeparams_t) == 0x40, "constraint_hingeparams_t size");

// ---- CPhysHinge (schema server.dll.json: sizeof 0x630, base CPhysConstraint 0x498, MI IPhysHingeCallback @ +0x498) ----
class CPhysHinge : public CPhysConstraint, public IVPhysicsWatcher {
public:
    void LimitThink();                                     // server.dll:0x8a8110, named in the function table (0x8a62e0)
    void InputSetMotorTargetAngle(inputdata_t& inputdata); // server.dll:0x8a5590
    void InputSetVelocity(inputdata_t& inputdata);         // server.dll:0x8a5700
    void InputSetHingeFriction(inputdata_t& inputdata);    // server.dll:0x8a5930
    void InputSetMinLimit(inputdata_t& inputdata);         // server.dll:0x8a59e0
    void InputSetMaxLimit(inputdata_t& inputdata);         // server.dll:0x8a5ac0
    void OnConstraintSetup(hl_constraint_info_t& info) override; // slot 211, server.dll:0x8a61b0 (275 B)
    CPhysHinge(); // server.dll:0x8afcb0 (called by the schema class ops of CPhysHingeAlias_phys_hinge_local 0x8affa0)
    void NotifyVPhysicsStateChanged(void* pPhysics, CBaseEntity* pEntity, bool bAwake) override; // server.dll:0x8a5c30
    void OnHingePhysicsUpdate(void* pContext, bool bApplyFriction) override; // server.dll:0x8a5ba0 (132 B; this = the IVPhysicsWatcher side)

    ConstraintSoundInfo m_soundInfo;          // +0x4a0..+0x528
    CEntityOutput m_NotifyMinLimitReached;    // +0x528
    CEntityOutput m_NotifyMaxLimitReached;    // +0x550
    bool m_bAtMinLimit;                       // +0x578
    bool m_bAtMaxLimit;                       // +0x579
    uint16_t m_nLimitAlign;                   // +0x57a
    constraint_hingeparams_t m_hinge;         // +0x57c..+0x5bc
    float m_hingeFriction;                    // +0x5bc
    float m_systemLoadScale;                  // +0x5c0
    uint32_t m_bIsAxisLocal;                  // +0x5c4
    float m_flMinRotation;                    // +0x5c8
    float m_flMaxRotation;                    // +0x5cc
    float m_flInitialRotation;                // +0x5d0
    float m_flMotorFrequency;                 // +0x5d4
    float m_flMotorDampingRatio;              // +0x5d8
    float m_flAngleSpeed;                     // +0x5dc
    CEntityOutput m_OnStartMoving;            // +0x5e0
    CEntityOutput m_OnStopMoving;             // +0x608
};
static_assert(offsetof(CPhysHinge, m_soundInfo) == 0x4a0, "CPhysHinge::m_soundInfo");
static_assert(offsetof(CPhysHinge, m_NotifyMinLimitReached) == 0x528, "CPhysHinge::m_NotifyMinLimitReached");
static_assert(offsetof(CPhysHinge, m_hinge) == 0x57c, "CPhysHinge::m_hinge");
static_assert(offsetof(CPhysHinge, m_hingeFriction) == 0x5bc, "CPhysHinge::m_hingeFriction");
static_assert(offsetof(CPhysHinge, m_OnStartMoving) == 0x5e0, "CPhysHinge::m_OnStartMoving");
static_assert(sizeof(CPhysHinge) == 0x630, "CPhysHinge size");
DECLARE_ENTITY_CLASS_ALIAS(phys_hinge_local, CPhysHinge); // RTTI; schema class ops 0x8affa0
