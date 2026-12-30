#pragma once
// src: RTTI (.?AVCPhysConstraint@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CPhysConstraint 0x498 [8 fields], base CBaseEntity 0x440);
//      reads server_entities.h read-only.
// Standalone Source 2 server CPhysConstraint header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

// guess: names; the values are compared or passed by the motor inputs (server.dll:0x8a35f0..0x8a8df0)
enum PhysJointType_t { PHYS_JOINT_SLIDE = 2, PHYS_JOINT_HINGE = 3 };
enum PhysMotionType_t { PHYS_MOTION_DYNAMIC = 2 };
enum PhysMotorMode_t { PHYS_MOTOR_POSITION = 0, PHYS_MOTOR_VELOCITY = 1, PHYS_MOTOR_OFF = 2 };

// guess: type and member names
struct PhysMassProperties_t {
    float m_aUnk[10];  // +0x00 // RULE-EXCEPTION: filler-member, the callers seen so far read only +0x28..+0x30
    Vector m_vInertia; // +0x28
};

class IPhysicsObjectBody;

class IPhysConstraintBody {
public:
    IPhysicsObjectBody* AsPhysicsObjectBody() { return reinterpret_cast<IPhysicsObjectBody*>(this); }
    virtual void Pb0(); virtual void Pb1(); virtual void Pb2(); virtual void Pb3();
    virtual int GetMotionType(); // slot 4 (+0x20) guess: name; compared with 2 by server.dll:0x8a5689
    virtual void Pb5(); virtual void Pb6(); virtual void Pb7(); virtual void Pb8(); virtual void Pb9(); virtual void Pb10(); virtual void Pb11(); virtual void Pb12();
    virtual void Pb13(); virtual void Pb14(); virtual void Pb15(); virtual void Pb16(); virtual void Pb17(); virtual void Pb18(); virtual void Pb19(); virtual void Pb20();
    virtual void Pb21(); virtual void Pb22(); virtual void Pb23(); virtual void Pb24(); virtual void Pb25(); virtual void Pb26(); virtual void Pb27(); virtual void Pb28();
    virtual void Pb29(); virtual void Pb30(); virtual void Pb31(); virtual void Pb32(); virtual void Pb33(); virtual void Pb34(); virtual void Pb35(); virtual void Pb36();
    virtual void Pb37(); virtual void Pb38(); virtual void Pb39(); virtual void Pb40(); virtual void Pb41(); virtual PhysMassProperties_t GetMassProperties(); /* slot 42 (+0x150): hidden result, server.dll:0x8a57d5 reads +0x28..+0x30 */ virtual void Pb43(); virtual void Pb44();
    virtual void Pb45(); virtual void Pb46(); virtual void Pb47(); virtual void Pb48(); virtual void Pb49(); virtual void Pb50(); virtual void Pb51(); virtual void Pb52();
    virtual void Pb53(); virtual void Pb54(); virtual void Pb55(); virtual void Pb56(); virtual void Pb57(); virtual void Pb58(); virtual void Pb59(); virtual void Pb60();
    virtual void Pb61(); virtual void Pb62(); virtual void Pb63(); virtual void Pb64(); virtual void Pb65(); virtual void Pb66(); virtual void Pb67(); virtual void Pb68();
    virtual void Pb69(); virtual void Pb70(); virtual void Pb71(); virtual void Pb72(); virtual void Pb73(); virtual void Pb74(); virtual void Pb75(); virtual void Pb76();
    virtual void Pb77(); virtual void Pb78(); virtual void Pb79(); virtual void Pb80(); virtual void Pb81(); virtual void Pb82(); virtual void Pb83(); virtual void Pb84();
    virtual void Pb85(); virtual void Pb86(); virtual void Pb87(); virtual void Pb88(); virtual void Pb89(); virtual void Pb90(); virtual void Pb91(); virtual void Pb92();
    virtual void Pb93(); virtual void Pb94(); virtual void Pb95(); virtual void Pb96(); virtual void Pb97(); virtual void Pb98(); virtual void Pb99(); virtual void Pb100();
    virtual void Pb101(); virtual float GetMass(); /* slot 102 (+0x330): guess: name, server.dll:0x8a580e drops the result */ virtual void Pb103(); virtual void Pb104(); virtual void Pb105(); virtual void Pb106(); virtual void Pb107(); virtual void Pb108();
    virtual void Pb109(); virtual void Pb110(); virtual void Pb111(); virtual void Pb112(); virtual void Pb113(); virtual void Pb114(); virtual void Pb115(); virtual void Pb116();
    virtual void Pb117(); virtual void Pb118(); virtual void Pb119(); virtual void Pb120(); virtual void Pb121(); virtual void Pb122(); virtual void Pb123(); virtual void Pb124();
    virtual void Pb125(); virtual void Pb126(); virtual void Pb127(); virtual void Pb128(); virtual void Pb129(); virtual void Pb130(); virtual void Pb131(); virtual void Pb132();
    virtual void Pb133(); virtual void Pb134(); virtual void Pb135();
    virtual uint32_t GetGameFlags();               // slot 136 (+0x440) src: public SDK vphysics_interface.h name
    virtual void SetGameFlags(uint32_t userFlags); // slot 137 (+0x448); 32-bit argument: server.dll:0x8a2b90 masks the result of slot 136 to 16 bits and passes it on
};

struct CPhysConstraintNotifyDelegate;
class Quaternion;

class IPhysConstraintHandle {
public:
    virtual void Pc0();
    virtual int32_t GetConstraintType(); // slot 1 (+0x08)
    virtual void Pc2(); virtual void Pc3();
    virtual void Pc4(); virtual void Pc5(); virtual void Pc6(); virtual void Pc7();
    virtual void Pc8(); virtual void Pc9(); virtual void Pc10(); virtual void Pc11();
    virtual void Pc12(); virtual void Pc13(); virtual void Pc14();
    virtual IPhysConstraintBody* GetReferenceObject(); // slot 15 (+0x78)
    virtual void Pc16();
    virtual IPhysConstraintBody* GetAttachedObject();  // slot 17 (+0x88)
    virtual Vector GetAnchorPositionA(); // slot 18 (+0x90) guess: name; server.dll:0x8a5207
    virtual void Pc19();
    virtual void SetLocalAnchorPositionA(const Vector& vecPos); // slot 20 (+0xa0) guess: name; server.dll:0x8a5256
    virtual Vector GetAnchorPositionB(); // slot 21 (+0xa8) guess: name; server.dll:0x8a5370
    virtual void Pc22();
    virtual void SetLocalAnchorPositionB(const Vector& vecPos); // slot 23 (+0xb8) guess: name; server.dll:0x8a53bf
    virtual Quaternion GetAnchorOrientationA(); // slot 24 (+0xc0) guess: name; server.dll:0x8a50fd
    virtual void Pc25();
    virtual void SetLocalAnchorOrientationA(const Quaternion& qRot); // slot 26 (+0xd0) guess: name; server.dll:0x8a51f3
    virtual Quaternion GetAnchorOrientationB(); // slot 27 (+0xd8) guess: name; server.dll:0x8a5261
    virtual void Pc28();
    virtual void SetLocalAnchorOrientationB(const Quaternion& qRot); // slot 29 (+0xe8) guess: name; server.dll:0x8a535c
    virtual void Pc30();
    virtual void Deactivate(); // slot 31 (+0xf8) guess: public SDK IPhysicsConstraint::Deactivate, called first by server.dll:0x8a2b90
    virtual void Pc32();
    virtual void Disable(); // slot 33 (+0x108)
    virtual void Enable();  // slot 34 (+0x110)
    virtual void Pc35(); virtual void Pc36();
    virtual void DisableLinearConstraint(); // slot 37 (+0x128), server.dll:0x8aaf80; guess: name
    virtual void Pc38();
    virtual void Pc39();
    virtual float GetAxisForce(int nAxis); // slot 40 (+0x140) guess: name; the force on one axis, compared with m_flNotifyForceX..Z (server.dll:0x8ae570)
    virtual void SetBreakForce(float flForce); // slot 41 (+0x148), server.dll:0x8ac603; guess: name
    virtual void Pc42();
    virtual void Pc43();
    virtual void DisableAngularConstraint(); // slot 44 (+0x160), server.dll:0x8aaf95; guess: name
    virtual void Pc45(); virtual void Pc46();
    virtual void SetBreakTorque(float flTorque); // slot 47 (+0x178), server.dll:0x8ac612; guess: name
    virtual void Pc48();
    virtual void Break(); // slot 49 (+0x188) guess: name; called when a break time has run out (server.dll:0x8ae470)
    virtual void SetNotifyDelegate(const CPhysConstraintNotifyDelegate& cb); // slot 50 (+0x190)
};

struct constraint_lengthparams_t;
struct constraint_pulleyparams_t;
struct constraint_ragdollparams_t;
struct constraint_slidingparams_t;
struct PhysBallSocketJointDesc_t;
struct PhysPrismaticJointDesc_t;
struct PhysWeldJointDesc_t;
class IPhysicsObjectBody;
class VectorAligned;

class IPhysConstraintWorld {
public:
    virtual void Pw0(); virtual void Pw1(); virtual void Pw2(); virtual void Pw3();
    virtual void Pw4(); virtual void Pw5(); virtual void Pw6(); virtual void Pw7();
    virtual void Pw8(); virtual void Pw9(); virtual void Pw10(); virtual void Pw11();
    virtual void Pw12(); virtual void Pw13(); virtual void Pw14(); virtual void Pw15();
    virtual void Pw16(); virtual void Pw17(); virtual void Pw18(); virtual void Pw19();
    virtual void Pw20(); virtual void Pw21(); virtual void Pw22(); virtual void Pw23();
    virtual void Pw24(); virtual const VectorAligned& GetGravity(); /* slot 25 (+0xc8), server.dll:0x8a88f7; guess: name */ virtual void Pw26(); virtual void Pw27();
    virtual void Pw28(); virtual void Pw29(); virtual void Pw30(); virtual void Pw31();
    virtual void Pw32(); virtual void Pw33(); virtual void Pw34(); virtual void Pw35();
    virtual void Pw36(); virtual void Pw37(); virtual void Pw38(); virtual void Pw39();
    virtual void Pw40();
    virtual IPhysConstraintHandle* CreateRagdollConstraint(IPhysicsObjectBody* pRef, IPhysicsObjectBody* pAttached, const matrix3x4_t& entityToWorld, const constraint_ragdollparams_t& params); // slot 41 (+0x148) src: server.dll:0x8ac5cd; public SDK IPhysicsEnvironment::CreateRagdollConstraint
    virtual IPhysConstraintHandle* CreatePulleyConstraint(IPhysicsObjectBody* pRef, IPhysicsObjectBody* pAttached, const constraint_pulleyparams_t& params); // slot 42 (+0x150) src: server.dll:0x8ab6f8; public SDK IPhysicsEnvironment::CreatePulleyConstraint
    virtual IPhysConstraintHandle* CreateLengthConstraint(IPhysicsObjectBody* pRef, IPhysicsObjectBody* pAttached, const constraint_lengthparams_t& params); // slot 43 (+0x158) src: server.dll:0x8abbcd; public SDK IPhysicsEnvironment::CreateLengthConstraint
    virtual IPhysConstraintHandle* CreateSlidingConstraint(IPhysicsObjectBody* pRef, IPhysicsObjectBody* pAttached, const constraint_slidingparams_t& params, bool bUseBlockSolver); // slot 44 (+0x160) src: server.dll:0x8a9e2e; public SDK IPhysicsEnvironment::CreateSlidingConstraint
    virtual void Pw45(); virtual void Pw46(); virtual void Pw47();
    virtual void Pw48(); virtual void Pw49(); virtual void Pw50(); virtual void Pw51();
    virtual void Pw52(); virtual void Pw53(); virtual void Pw54(); virtual void Pw55();
    virtual void Pw56(); virtual void Pw57(); virtual void Pw58(); virtual void Pw59();
    virtual void Pw60(); virtual void Pw61(); virtual void Pw62(); virtual void Pw63();
    virtual void Pw64(); virtual void Pw65(); virtual void Pw66(); virtual void Pw67();
    virtual void Pw68(); virtual void Pw69(); virtual void Pw70(); virtual void Pw71();
    virtual void Pw72(); virtual void Pw73(); virtual void Pw74(); virtual void Pw75();
    virtual void Pw76(); virtual void Pw77(); virtual void Pw78(); virtual void Pw79();
    virtual void Pw80(); virtual void Pw81(); virtual void Pw82(); virtual void Pw83();
    virtual void Pw84(); virtual void Pw85(); virtual void Pw86(); virtual void Pw87();
    virtual void Pw88(); virtual void Pw89(); virtual void Pw90(); virtual void Pw91();
    virtual void Pw92(); virtual void Pw93(); virtual void Pw94(); virtual void Pw95();
    virtual void Pw96(); virtual void Pw97(); virtual void Pw98(); virtual void Pw99();
    virtual void Pw100(); virtual void Pw101(); virtual void Pw102(); virtual void Pw103();
    virtual void Pw104(); virtual void Pw105(); virtual void Pw106(); virtual void Pw107();
    virtual IPhysConstraintHandle* AddBallSocketJoint(const PhysBallSocketJointDesc_t& desc); // slot 108 (+0x360), server.dll:0x8a87b3; guess: name
    virtual void Pw109();
    virtual IPhysConstraintHandle* AddPrismaticJoint(const PhysPrismaticJointDesc_t& desc); // slot 110 (+0x370), server.dll:0x8a9e01; guess: name
    virtual void Pw111();
    virtual IPhysConstraintHandle* AddWeldJoint(const PhysWeldJointDesc_t& desc); // slot 112 (+0x380), server.dll:0x8aaf57; guess: name
    virtual void Pw113(); virtual void Pw114(); virtual void Pw115();
    virtual void DestroyConstraint(IPhysConstraintHandle* pConstraint); // slot 116 (+0x3a0)
};

struct CPhysConstraintWorldEntry {
    uint64_t m_nEntry00;
    IPhysConstraintWorld* m_pWorld; // +0x08
};

struct CPhysConstraintWorldManager {
    CPhysConstraintWorldEntry* FindWorld(uint32_t nWorldIdx, uint32_t nFlags); // src: server.dll:0x3f7e90
};

struct CPhysConstraintDebugDrawer {
    explicit CPhysConstraintDebugDrawer(IPhysConstraintHandle* pConstraint); // src: server.dll:0xbcedf0

    virtual void Pd0(); virtual void Pd1(); virtual void Pd2();
    virtual void Draw(void* pOverlay); // slot 3 (+0x18)

    uint64_t m_nDrawerState; // +0x08
};
static_assert(sizeof(CPhysConstraintDebugDrawer) == 0x10, "CPhysConstraintDebugDrawer size");

extern void* g_pPhysConstraintDebugOverlay;               // src: server.dll:0x12b36a0
extern CPhysConstraintWorldManager* g_pPhysConstraintMgr; // src: server.dll:0x125e688

void Server_PhysConstraintBaseDrawDebug(CBaseEntity* pSelf, uint64_t nDebugBits); // src: server.dll:0x3a8aa0
void Server_PhysConstraintBaseUpdateOnRemove(CBaseEntity* pSelf);                 // src: server.dll:0x7d5ab0

struct datamap_t;
struct inputdata_t;
class IPhysicsObjectBody; // source2/server_physics_object.h
// src: public Source SDK physconstraint.cpp hl_constraint_info_t; the objects are read by server.dll:0x8a4760 and 0x8a61b0
struct hl_constraint_info_t {
    hl_constraint_info_t() {
        objectPosition[0].Init();
        objectPosition[1].Init();
        swapped = false;
        massScale[1] = 1.0f;
        massScale[0] = 1.0f;
    }

    Vector objectPosition[2];         // +0x00 (src: server.dll:0x8ab551, 0x8ab574; local attachment positions)
    IPhysicsObjectBody* pObjects[2];  // +0x18
    float massScale[2];               // +0x28 (public Source SDK physconstraint.cpp hl_constraint_info_t)
    bool swapped;                     // +0x30 (public Source SDK physconstraint.cpp hl_constraint_info_t)
};

static_assert(offsetof(hl_constraint_info_t, pObjects) == 0x18, "pObjects");
static_assert(offsetof(hl_constraint_info_t, massScale) == 0x28, "massScale");
static_assert(offsetof(hl_constraint_info_t, swapped) == 0x30, "swapped");

// ---- CPhysConstraint (schema server.dll.json: sizeof 0x498, 8 fields, base CBaseEntity 0x440) ----
class CPhysConstraint : public CBaseEntity {
public:
    static datamap_t m_DataMap; // src: server.dll:0x11bb478 (the map the recorded data description of CPhysConstraint fills; named by its entity class info)
    // own vtable slots 210..212 (RTTI vtable server.dll:0xf4bdd8, 213 slots; CBaseEntity has 210)
    virtual void Deactivate();        // slot 210 (+0x690): server.dll:0x8a2b90 releases m_pConstraint (+0x440); guess: Source SDK CPhysConstraint::Deactivate, called first by UpdateOnRemove
    virtual void OnConstraintSetup(hl_constraint_info_t& info); // slot 211 (+0x698): server.dll:0x8a4760; public Source SDK physconstraint.cpp
    virtual IPhysConstraintHandle* CreateConstraint(const hl_constraint_info_t& info); // slot 212 (+0x6a0): _purecall in CPhysConstraint; public Source SDK physconstraint.cpp

    void GetConstraintObjects(hl_constraint_info_t& info); // src: server.dll:0x8a4890
    bool ActivateConstraint(); // server.dll:0x8a4b20; public Source SDK physconstraint.cpp
    void OnRestore() override; // slot 17, server.dll:0x8a3750
    void NotifySystemEvent(CBaseEntity* pNotify, notify_system_event_t eventType, const notify_system_event_params_t& params) override; // slot 133, server.dll:0x8a4c40 (2033 B); public Source SDK physconstraint.cpp
    void OnNotifyForceReached(); // src: guess - server.dll:0x8a2c40, same callback as CGenericConstraint
    void DrawDebugGeometryOverlays(uint64_t nDebugBits); // server.dll:0x8a36c0 (138 B)
    void InputSetMotorTargetVelocity(inputdata_t& inputdata); // server.dll:0x8a35f0
    void UpdateOnRemove();                               // server.dll:0x8a4270 (105 B)

    IPhysConstraintHandle* m_pConstraint; // +0x440
    CUtlSymbolLarge m_nameAttach1;        // +0x448
    CUtlSymbolLarge m_nameAttach2;        // +0x450
    CUtlSymbolLarge m_breakSound;         // +0x458
    float m_forceLimit;                   // +0x460
    float m_torqueLimit;                  // +0x464
    uint32_t m_teleportTick;              // +0x468
    float m_minTeleportDistance;          // +0x46c
    CEntityOutput m_OnBreak;              // +0x470
};
static_assert(offsetof(CPhysConstraint, m_pConstraint) == 0x440, "m_pConstraint");
static_assert(offsetof(CPhysConstraint, m_forceLimit) == 0x460, "m_forceLimit");
static_assert(offsetof(CPhysConstraint, m_OnBreak) == 0x470, "m_OnBreak");
static_assert(sizeof(CPhysConstraint) == 0x498, "CPhysConstraint size");

struct CPhysConstraintNotifyDelegate {
    CPhysConstraint* m_pObject;
    void (CPhysConstraint::*m_pfnCallback)();
};
static_assert(sizeof(CPhysConstraintNotifyDelegate) == 0x10, "CPhysConstraintNotifyDelegate size");
