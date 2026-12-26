#pragma once
// src: RTTI (.?AVCGenericConstraint@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CGenericConstraint 0x5c0 [48 fields], base CPhysConstraint 0x498);
//      reads server_phys_constraint.h and server_entities.h read-only.
// Standalone Source 2 server CGenericConstraint header.

#include <stddef.h>
#include <stdint.h>

#include "server_phys_constraint.h"

class CGenericConstraint;

struct CGenericConstraintNotifyDelegate;

class IPhysGenericConstraint {
public:
    virtual void Pg00(); virtual void Pg01(); virtual void Pg02(); virtual void Pg03(); virtual void Pg04();
    virtual void Pg05(); virtual void Pg06(); virtual void Pg07(); virtual void Pg08(); virtual void Pg09();
    virtual void Pg10(); virtual void Pg11(); virtual void Pg12(); virtual void Pg13(); virtual void Pg14();
    virtual void Pg15(); virtual void Pg16(); virtual void Pg17(); virtual void Pg18(); virtual void Pg19();
    virtual void Pg20(); virtual void Pg21(); virtual void Pg22(); virtual void Pg23(); virtual void Pg24();
    virtual void Pg25(); virtual void Pg26(); virtual void Pg27(); virtual void Pg28(); virtual void Pg29();
    virtual void Pg30(); virtual void Pg31(); virtual void Pg32(); virtual void Pg33(); virtual void Pg34();
    virtual void Pg35(); virtual void Pg36(); virtual void Pg37(); virtual void Pg38(); virtual void Pg39();
    virtual void Pg40(); virtual void Pg41(); virtual void Pg42(); virtual void Pg43(); virtual void Pg44();
    virtual void Pg45(); virtual void Pg46(); virtual void Pg47(); virtual void Pg48(); virtual void Pg49();
    virtual void SetNotifyDelegate(const CGenericConstraintNotifyDelegate& cb); // slot 50 (+0x190)
};

void Server_PhysConstraintActivateBase(CPhysConstraint* pSelf); // src: server.dll:0x8a4760

// ---- CGenericConstraint (schema server.dll.json: sizeof 0x5c0, 48 fields, base CPhysConstraint 0x498) ----
class CGenericConstraint : public CPhysConstraint {
public:
    CGenericConstraint();        // server.dll:0x8ae010
    void OnNotifyForceReached(); // src: server.dll:0x8a2c40
    void Activate();             // server.dll:0x8ae780 (58 B)
    void UpdateThink();          // server.dll:0x8ae570; name: data description (0x8ac940)
    // server.dll:0x8ae310 guess: names. Fires the output of one axis; returns whether the axis counts as notified.
    bool CheckNotifyForce(float& flLastTime, float flMinTime, float flForce, float flNotifyForce, CEntityOutput& output, bool bAxisNotified);
    // server.dll:0x8ae470 guess: names. Breaks the constraint when one axis stayed over its threshold for the given time.
    void CheckBreakAfterTime(float flBreakAfterTime, float flForce, float flThreshold, float& flStartTime);

    int32_t m_nLinearMotionX;              // +0x498
    int32_t m_nLinearMotionY;              // +0x49c
    int32_t m_nLinearMotionZ;              // +0x4a0
    float m_flLinearFrequencyX;            // +0x4a4
    float m_flLinearFrequencyY;            // +0x4a8
    float m_flLinearFrequencyZ;            // +0x4ac
    float m_flLinearDampingRatioX;         // +0x4b0
    float m_flLinearDampingRatioY;         // +0x4b4
    float m_flLinearDampingRatioZ;         // +0x4b8
    float m_flMaxLinearImpulseX;           // +0x4bc
    float m_flMaxLinearImpulseY;           // +0x4c0
    float m_flMaxLinearImpulseZ;           // +0x4c4
    float m_flBreakAfterTimeX;             // +0x4c8
    float m_flBreakAfterTimeY;             // +0x4cc
    float m_flBreakAfterTimeZ;             // +0x4d0
    float m_flBreakAfterTimeStartTimeX;    // +0x4d4
    float m_flBreakAfterTimeStartTimeY;    // +0x4d8
    float m_flBreakAfterTimeStartTimeZ;    // +0x4dc
    float m_flBreakAfterTimeThresholdX;    // +0x4e0
    float m_flBreakAfterTimeThresholdY;    // +0x4e4
    float m_flBreakAfterTimeThresholdZ;    // +0x4e8
    float m_flNotifyForceX;                // +0x4ec
    float m_flNotifyForceY;                // +0x4f0
    float m_flNotifyForceZ;                // +0x4f4
    float m_flNotifyForceMinTimeX;         // +0x4f8
    float m_flNotifyForceMinTimeY;         // +0x4fc
    float m_flNotifyForceMinTimeZ;         // +0x500
    float m_flNotifyForceLastTimeX;        // +0x504
    float m_flNotifyForceLastTimeY;        // +0x508
    float m_flNotifyForceLastTimeZ;        // +0x50c
    bool m_bAxisNotifiedX;                 // +0x510
    bool m_bAxisNotifiedY;                 // +0x511
    bool m_bAxisNotifiedZ;                 // +0x512
    uint8_t m_nAxisNotifiedPad;            // +0x513
    int32_t m_nAngularMotionX;             // +0x514
    int32_t m_nAngularMotionY;             // +0x518
    int32_t m_nAngularMotionZ;             // +0x51c
    float m_flAngularFrequencyX;           // +0x520
    float m_flAngularFrequencyY;           // +0x524
    float m_flAngularFrequencyZ;           // +0x528
    float m_flAngularDampingRatioX;        // +0x52c
    float m_flAngularDampingRatioY;        // +0x530
    float m_flAngularDampingRatioZ;        // +0x534
    float m_flMaxAngularImpulseX;          // +0x538
    float m_flMaxAngularImpulseY;          // +0x53c
    float m_flMaxAngularImpulseZ;          // +0x540
    uint32_t m_nAngularImpulsePad;         // +0x544
    CEntityOutput m_NotifyForceReachedX;   // +0x548
    CEntityOutput m_NotifyForceReachedY;   // +0x570
    CEntityOutput m_NotifyForceReachedZ;   // +0x598
};
static_assert(offsetof(CGenericConstraint, m_nLinearMotionX) == 0x498, "CGenericConstraint::m_nLinearMotionX");
static_assert(offsetof(CGenericConstraint, m_bAxisNotifiedZ) == 0x512, "CGenericConstraint::m_bAxisNotifiedZ");
static_assert(offsetof(CGenericConstraint, m_nAngularMotionX) == 0x514, "CGenericConstraint::m_nAngularMotionX");
static_assert(offsetof(CGenericConstraint, m_NotifyForceReachedX) == 0x548, "CGenericConstraint::m_NotifyForceReachedX");
static_assert(offsetof(CGenericConstraint, m_NotifyForceReachedZ) == 0x598, "CGenericConstraint::m_NotifyForceReachedZ");
static_assert(sizeof(CGenericConstraint) == 0x5c0, "CGenericConstraint size");

struct CGenericConstraintNotifyDelegate {
    CGenericConstraint* m_pObject;
    void (CGenericConstraint::*m_pfnCallback)();
};
static_assert(sizeof(CGenericConstraintNotifyDelegate) == 0x10, "CGenericConstraintNotifyDelegate size");
