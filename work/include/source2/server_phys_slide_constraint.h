#pragma once
// src: RTTI .?AVCPhysSlideConstraint@@; schema (work/schemas/server.dll.json: CPhysSlideConstraint 0x550, base
//      CPhysConstraint 0x498); data description server.dll:0x8a92e0 (names of the inputs)
#include "server_phys_hinge.h"

// The slide joint view of a constraint (stack object of 0x10 bytes). guess: class and method names; the counterpart of
// IPhysHingeMotor.
class IPhysSlideMotor {
public:
    virtual void Sm0(); virtual void Sm1(); virtual void Sm2(); virtual void Sm3(); virtual void Sm4(); virtual void Sm5(); virtual void Sm6();
    virtual void SetMotorMode(PhysMotorMode_t eMode);       // slot 7 (+0x38)
    virtual void Sm8();
    virtual void SetMotorTargetOffset(float flOffset);      // slot 9 (+0x48)
    virtual void Sm10();
    virtual void SetMotorFrequency(float flFrequency);      // slot 11 (+0x58)
    virtual void Sm12();
    virtual void SetMotorDampingRatio(float flDampingRatio); // slot 13 (+0x68)
    virtual void Sm14();
    virtual void SetMotorTargetVelocity(float flVelocity);  // slot 15 (+0x78)
    virtual void Sm16(); virtual void Sm17(); virtual void Sm18();
    virtual void ApplyFriction(float flFriction);           // slot 19 (+0x98)
    virtual void Sm20(); virtual void Sm21();
    virtual bool IsSlideActive();                           // slot 22 (+0xb0), server.dll:0x8aa31d; guess: name
    virtual void Sm23();
    virtual void GetLimits(PhysJointLimits_t& limits);      // slot 24 (+0xc0)
    virtual void GetSlideOrigin();                          // slot 25 (+0xc8); guess: unused vtable slot
    virtual void GetSlideVelocity();                        // slot 26 (+0xd0); guess: unused vtable slot
    virtual Vector GetWorldAxis();                          // slot 27 (+0xd8), server.dll:0x8aa39e; guess: name
};

struct CPhysSlideMotor : public IPhysSlideMotor {
    explicit CPhysSlideMotor(IPhysConstraintHandle* pConstraint); // src: server.dll:0xbcee90

    IPhysConstraintHandle* m_pConstraint; // +0x08
};
static_assert(sizeof(CPhysSlideMotor) == 0x10, "CPhysSlideMotor size");

class CPhysSlideConstraint : public CPhysConstraint, public IVPhysicsWatcher {
public:
    void Activate(int nActivateType) override; // slot 9, server.dll:0x8aa040 (1010 B)
    IPhysConstraintHandle* CreateConstraint(const hl_constraint_info_t& info) override; // slot 212, server.dll:0x8a99d0 (1322 B)
    void SoundThink();                         // server.dll:0x8a9f00 (data desc server.dll:0x8a92e0)
    void InputSetOffset(inputdata_t& inputdata);   // server.dll:0x8a8c80
    void InputSetVelocity(inputdata_t& inputdata); // server.dll:0x8a8df0
    void InputSetSlideFriction(inputdata_t& inputdata); // server.dll:0x8a8eb0

    Vector m_axisEnd;                 // +0x4a0
    float m_slideFriction;            // +0x4ac
    float m_systemLoadScale;          // +0x4b0
    float m_initialOffset;            // +0x4b4
    bool m_bEnableLinearConstraint;   // +0x4b8
    bool m_bEnableAngularConstraint;  // +0x4b9
    float m_flMotorFrequency;         // +0x4bc
    float m_flMotorDampingRatio;      // +0x4c0
    bool m_bUseEntityPivot;           // +0x4c4
    ConstraintSoundInfo m_soundInfo;  // +0x4c8
};
static_assert(offsetof(CPhysSlideConstraint, m_flMotorFrequency) == 0x4bc, "CPhysSlideConstraint::m_flMotorFrequency");
static_assert(sizeof(CPhysSlideConstraint) == 0x550, "CPhysSlideConstraint size");
