#pragma once
// The description of a hinge between two physics bodies. Filled in the same way by client.dll:0x5dca10 (break command
// "break_create_joint_revolute"), server.dll:0x8a7590 (hinge entity) and 0x8a0a60 (motor), each of which hands it to slot 109 of the world.
// guess: all names without another source.
#include <stddef.h>
#include <stdint.h>

#include "source2/mathlib_types.h"

extern const Quaternion quat_identity; // src: client.dll:0x104a850, server.dll:0x1134be0; public SDK name

class IPhysicsJointBody { // guess: name; the body with only the slots that the three functions use
public:
    virtual void BodySlot0(); virtual void BodySlot1(); virtual void BodySlot2(); virtual void SetMotionType(int nMotionType); /* slot 3 (+0x18) */ virtual void BodySlot4();
    virtual void BodySlot5(); virtual void BodySlot6(); virtual void BodySlot7(); virtual void BodySlot8(); virtual void BodySlot9();
    virtual void BodySlot10(); virtual void BodySlot11(); virtual void BodySlot12(); virtual void BodySlot13(); virtual void BodySlot14(); virtual void BodySlot15();
    virtual void BodySlot16(); virtual void BodySlot17(); virtual void BodySlot18(); virtual void BodySlot19(); virtual void BodySlot20(); virtual void BodySlot21();
    virtual void BodySlot22(); virtual void BodySlot23(); virtual void BodySlot24(); virtual void BodySlot25(); virtual void BodySlot26(); virtual void BodySlot27();
    virtual void BodySlot28(); virtual void BodySlot29(); virtual void BodySlot30(); virtual void BodySlot31(); virtual void BodySlot32(); virtual void BodySlot33();
    virtual void BodySlot34(); virtual void BodySlot35(); virtual void BodySlot36(); virtual void SetSleepThreshold(float flThreshold); /* slot 37 (+0x128) */ virtual void BodySlot38(); virtual void BodySlot39();
    virtual void BodySlot40(); virtual void BodySlot41(); virtual void BodySlot42(); virtual void BodySlot43(); virtual void BodySlot44(); virtual void BodySlot45();
    virtual void BodySlot46(); virtual void BodySlot47(); virtual void SetTargetPosition(const Vector& vecPos); /* slot 48 (+0x180) */ virtual void BodySlot49(); virtual void BodySlot50();
    virtual Quaternion GetOrientation() const; // src: guess - slot 51 (+0x198), client.dll:0x5d7fc8 and 0x5d80e7
    virtual void BodySlot52(); virtual void BodySlot53(); virtual void BodySlot54(); virtual void BodySlot55(); virtual void BodySlot56(); virtual void BodySlot57();
    virtual void BodySlot58(); virtual void BodySlot59(); virtual void BodySlot60(); virtual void BodySlot61(); virtual void BodySlot62(); virtual void BodySlot63();
    virtual void BodySlot64(); virtual void BodySlot65(); virtual void BodySlot66(); virtual void BodySlot67(); virtual void BodySlot68(); virtual void BodySlot69();
    virtual void BodySlot70(); virtual void BodySlot71(); virtual void BodySlot72(); virtual void BodySlot73(); virtual void BodySlot74(); virtual void BodySlot75();
    virtual void BodySlot76(); virtual void BodySlot77(); virtual void BodySlot78(); virtual void BodySlot79(); virtual void BodySlot80(); virtual void BodySlot81();
    virtual void BodySlot82(); virtual void BodySlot83(); virtual void BodySlot84(); virtual void BodySlot85(); virtual void BodySlot86(); virtual void BodySlot87();
    virtual void BodySlot88(); virtual void BodySlot89(); virtual void BodySlot90(); virtual void BodySlot91(); virtual void BodySlot92(); virtual void BodySlot93();
    virtual void BodySlot94(); virtual void BodySlot95(); virtual void BodySlot96(); virtual void BodySlot97(); virtual void BodySlot98(); virtual void BodySlot99();
    virtual void BodySlot100(); virtual void BodySlot101(); virtual void BodySlot102(); virtual void BodySlot103(); virtual void BodySlot104(); virtual void BodySlot105();
    virtual void BodySlot106(); virtual void BodySlot107(); virtual void BodySlot108(); virtual void BodySlot109(); virtual void BodySlot110();
    virtual Vector WorldToLocalPoint(const Vector& vecWorld) const; // slot 111 (+0x378): client.dll:0x5dceb8, server.dll:0x8a76e4
};

// The place and direction of the joint in one of its bodies
struct PhysJointFrame_t {
    PhysJointFrame_t() : m_qRotation(quat_identity) {}

    Vector m_vecOrigin;     // +0x00 result of slot 111
    Quaternion m_qRotation; // +0x0c
};
static_assert(sizeof(PhysJointFrame_t) == 0x1c, "PhysJointFrame_t size");

struct PhysRevoluteJointDesc_t {
    enum { TYPE_REVOLUTE = 3 };  // PHYS_JOINT_HINGE of server_phys_constraint.h
    enum { MOTOR_OFF = 2 };      // PHYS_MOTOR_OFF of server_phys_constraint.h

    PhysRevoluteJointDesc_t(IPhysicsJointBody* pBody0, IPhysicsJointBody* pBody1, const Vector& vecAnchor)
        : m_nType(TYPE_REVOLUTE), m_bUnknown50(true), m_bUnknown51(false), m_flFriction(0.0f), m_flUnknown58(0.0f), m_flUnknown5C(0.0f),
          m_vUnknown60(0.0f, 0.0f, 0.0f, 0.0f), m_bUnknown70(false), m_nMotorMode(MOTOR_OFF), m_flMotorTargetAngle(0.0f), m_flMotorFrequency(0.0f),
          m_flMotorDampingRatio(0.0f), m_flMotorTargetVelocity(0.0f), m_flMotorMaxTorque(0.0f), m_bEnableLimit(false), m_flMinAngle(0.0f),
          m_flMaxAngle(0.0f) {
        m_pBodies[0] = pBody0;
        m_pBodies[1] = pBody1;
        m_Frames[0].m_vecOrigin = pBody0->WorldToLocalPoint(vecAnchor);
        m_Frames[1].m_vecOrigin = m_pBodies[1]->WorldToLocalPoint(vecAnchor);
    }

    void SetAxis(const Vector& vecAxis); // client.dll:0x5d7ee0, server.dll:0x6e3fb0: the rotation of both frames from the axis of the hinge

    int32_t m_nType;                 // +0x00
    IPhysicsJointBody* m_pBodies[2]; // +0x08
    PhysJointFrame_t m_Frames[2];    // +0x18
    bool m_bUnknown50;               // +0x50 set to 1 by all three
    bool m_bUnknown51;               // +0x51
    float m_flFriction;              // +0x54 "friction" (client.dll:0x5dcfbb)
    float m_flUnknown58;             // +0x58 cleared, no other use seen
    float m_flUnknown5C;             // +0x5c
    Quaternion m_vUnknown60;         // +0x60 four floats, cleared
    bool m_bUnknown70;               // +0x70 a console variable of the server (0x8a7775)
    int32_t m_nMotorMode;            // +0x74 the motor, by the order of IPhysHingeMotor in server_phys_hinge.h
    float m_flMotorTargetAngle;      // +0x78
    float m_flMotorFrequency;        // +0x7c
    float m_flMotorDampingRatio;     // +0x80
    float m_flMotorTargetVelocity;   // +0x84
    float m_flMotorMaxTorque;        // +0x88
    bool m_bEnableLimit;             // +0x8c "enable_limit"
    float m_flMinAngle;              // +0x90 "min_angle"
    float m_flMaxAngle;              // +0x94 "max_angle"
};
static_assert(offsetof(PhysRevoluteJointDesc_t, m_bUnknown50) == 0x50, "PhysRevoluteJointDesc_t::m_bUnknown50");
static_assert(offsetof(PhysRevoluteJointDesc_t, m_nMotorMode) == 0x74, "PhysRevoluteJointDesc_t::m_nMotorMode");
static_assert(sizeof(PhysRevoluteJointDesc_t) == 0x98, "PhysRevoluteJointDesc_t size");

struct PhysSphericalJointDesc_t {
    enum { TYPE_SPHERICAL = 6 };

    PhysSphericalJointDesc_t(IPhysicsJointBody* pBody0, IPhysicsJointBody* pBody1, const Vector& vecAnchor)
        : m_nType(TYPE_SPHERICAL), m_pBodies{ pBody0, pBody1 }, m_bUnknown50(true), m_bUnknown51(false), m_flFriction(0.0f),
          m_flUnknown58(0.0f), m_flUnknown5C(0.0f), m_pUserData0(nullptr), m_pUserData1(nullptr), m_bUnknown70(false),
          m_flLinearFreq(0.0f), m_flLinearDamping(0.0f), m_flAngularFreq(0.0f), m_flAngularDamping(0.0f),
          m_flMaxForce(0.0f), m_flMaxTorque(0.0f) {
        m_Frames[0].m_vecOrigin = m_pBodies[0]->WorldToLocalPoint(vecAnchor);
        m_Frames[1].m_vecOrigin = m_pBodies[1]->WorldToLocalPoint(vecAnchor);
    }

    int32_t m_nType;                 // +0x00
    IPhysicsJointBody* m_pBodies[2]; // +0x08
    PhysJointFrame_t m_Frames[2];    // +0x18
    bool m_bUnknown50;               // +0x50
    bool m_bUnknown51;               // +0x51
    float m_flFriction;              // +0x54
    float m_flUnknown58;             // +0x58
    float m_flUnknown5C;             // +0x5c
    void* m_pUserData0;              // +0x60
    void* m_pUserData1;              // +0x68
    bool m_bUnknown70;               // +0x70
    float m_flLinearFreq;            // +0x74
    float m_flLinearDamping;         // +0x78
    float m_flAngularFreq;           // +0x7c
    float m_flAngularDamping;        // +0x80
    float m_flMaxForce;              // +0x84
    float m_flMaxTorque;             // +0x88
};
static_assert(offsetof(PhysSphericalJointDesc_t, m_bUnknown50) == 0x50, "PhysSphericalJointDesc_t::m_bUnknown50");
static_assert(offsetof(PhysSphericalJointDesc_t, m_flLinearFreq) == 0x74, "PhysSphericalJointDesc_t::m_flLinearFreq");
static_assert(sizeof(PhysSphericalJointDesc_t) == 0x90, "PhysSphericalJointDesc_t size");

class IPhysicsJointWorld { // guess: name; the world with only the slot that the three functions use
public:
    virtual void WorldSlot0(); virtual void WorldSlot1(); virtual void WorldSlot2(); virtual void WorldSlot3(); virtual void WorldSlot4(); virtual void WorldSlot5();
    virtual void WorldSlot6(); virtual void WorldSlot7(); virtual void WorldSlot8(); virtual void WorldSlot9(); virtual void WorldSlot10(); virtual void WorldSlot11();
    virtual void WorldSlot12(); virtual void WorldSlot13(); virtual void WorldSlot14(); virtual void WorldSlot15(); virtual void WorldSlot16(); virtual void WorldSlot17();
    virtual void WorldSlot18(); virtual void WorldSlot19(); virtual void WorldSlot20(); virtual void WorldSlot21(); virtual void WorldSlot22(); virtual void WorldSlot23();
    virtual void WorldSlot24(); virtual void WorldSlot25(); virtual void WorldSlot26(); virtual void WorldSlot27(); virtual void WorldSlot28(); virtual void WorldSlot29();
    virtual void WorldSlot30(); virtual void WorldSlot31(); virtual void WorldSlot32(); virtual void WorldSlot33(); virtual void WorldSlot34(); virtual void WorldSlot35();
    virtual void WorldSlot36(); virtual void WorldSlot37(); virtual void WorldSlot38(); virtual void WorldSlot39(); virtual void WorldSlot40(); virtual void WorldSlot41();
    virtual void WorldSlot42(); virtual void WorldSlot43(); virtual void WorldSlot44(); virtual void WorldSlot45(); virtual void WorldSlot46(); virtual void WorldSlot47();
    virtual void WorldSlot48(); virtual void WorldSlot49(); virtual void WorldSlot50(); virtual void WorldSlot51(); virtual void WorldSlot52(); virtual void WorldSlot53();
    virtual void WorldSlot54(); virtual void WorldSlot55(); virtual void WorldSlot56(); virtual void WorldSlot57(); virtual void WorldSlot58(); virtual void WorldSlot59();
    virtual void WorldSlot60(); virtual void WorldSlot61(); virtual void WorldSlot62(); virtual void WorldSlot63(); virtual void WorldSlot64(); virtual void WorldSlot65();
    virtual void WorldSlot66(); virtual void WorldSlot67(); virtual void WorldSlot68(); virtual void WorldSlot69(); virtual void WorldSlot70(); virtual void WorldSlot71();
    virtual void WorldSlot72(); virtual void WorldSlot73(); virtual void WorldSlot74(); virtual void WorldSlot75(); virtual void WorldSlot76(); virtual void WorldSlot77();
    virtual void WorldSlot78(); virtual void WorldSlot79(); virtual void WorldSlot80(); virtual void WorldSlot81(); virtual void WorldSlot82(); virtual void WorldSlot83();
    virtual void WorldSlot84(); virtual void WorldSlot85(); virtual void WorldSlot86(); virtual void WorldSlot87(); virtual void WorldSlot88(); virtual void WorldSlot89();
    virtual void WorldSlot90(); virtual IPhysicsJointBody* CreateBody(); /* slot 91 (+0x2d8) */ virtual void WorldSlot92(); virtual void WorldSlot93(); virtual void WorldSlot94(); virtual void WorldSlot95();
    virtual void WorldSlot96(); virtual void WorldSlot97(); virtual void WorldSlot98(); virtual void WorldSlot99(); virtual void WorldSlot100(); virtual void WorldSlot101();
    virtual void WorldSlot102(); virtual void WorldSlot103(); virtual void WorldSlot104(); virtual void WorldSlot105(); virtual void WorldSlot106(); virtual void WorldSlot107();
    virtual void WorldSlot108();
    virtual void* AddRevoluteJoint(const PhysRevoluteJointDesc_t& desc); // slot 109 (+0x368) guess: name; returns the joint (server.dll:0x8a77ae)
    virtual void* AddPrismaticJoint(const void* pDesc);                  // slot 110 (+0x370) guess: name
    virtual void* AddMotorJoint(const void* pDesc);                      // slot 111 (+0x378) guess: name
    virtual void* AddSphericalJoint(const PhysSphericalJointDesc_t& desc); // slot 112 (+0x380) guess: name; returns the joint (server.dll:0x3ee90d, client.dll:0x2aea7d)
};
