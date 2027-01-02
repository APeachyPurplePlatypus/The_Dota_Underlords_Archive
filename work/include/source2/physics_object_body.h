#pragma once
// One body of a physics aggregate, the interface of the public name IPhysicsObject; shared by server.dll and client.dll.
// guess: interface and method names; slots by their use (server.dll unless another module is named).
#include <stdint.h>

#include "mathlib_types.h"

// src: server.dll:0x8a885f (slot 29, 0x40 B return value: inertia diagonal +0x00/+0x14/+0x28, COM +0x30, mass +0x3c)
struct PhysBodyMassData_t {
    matrix3x4_t m_mInertia; // +0x00
    Vector m_vCenterOfMass; // +0x30
    float m_flMass;         // +0x3c
};
static_assert(sizeof(PhysBodyMassData_t) == 0x40, "PhysBodyMassData_t size");

class IPhysicsObjectBody {
public:
    virtual void BodySlot0(); virtual void BodySlot1(); virtual void BodySlot2(); virtual void BodySlot3(); virtual int GetMotionType(); /* slot 4 (+0x20), 0x8a61b0: 0 for an object that never moves; guess: name */ virtual void BodySlot5(); virtual void BodySlot6(); virtual void BodySlot7();
    virtual void BodySlot8(); virtual void BodySlot9(); virtual void BodySlot10(); virtual void BodySlot11(); virtual void BodySlot12(); virtual void BodySlot13(); virtual void BodySlot14(); virtual void BodySlot15();
    virtual void BodySlot16(); virtual void BodySlot17(); virtual void BodySlot18(); virtual void BodySlot19(); virtual void BodySlot20(); virtual void BodySlot21(); virtual void BodySlot22(); virtual void BodySlot23();
    virtual void BodySlot24(); virtual void BodySlot25(); virtual void SetMass(float mass); /* slot 26 (+0xd0), 0x842d90; public Source SDK vphysics_interface.h */ virtual float GetMass(); /* slot 27 (+0xd8), 0x8d1330; public Source SDK vphysics_interface.h */ virtual void BodySlot28(); virtual PhysBodyMassData_t GetMassData(); /* slot 29 (+0xe8), server.dll:0x8a885f; guess: name */ virtual void BodySlot30(); virtual void BodySlot31();
    virtual void BodySlot32(); virtual void BodySlot33(); virtual void BodySlot34(); virtual void BodySlot35(); virtual void BodySlot36(); virtual void BodySlot37(); virtual Vector GetMassCenterWorldPosition(); /* slot 38 (+0x130), server.dll:0x984766; guess: name */ virtual void BodySlot39();
    virtual void BodySlot40(); virtual void BodySlot41(); virtual void BodySlot42(); virtual void BodySlot43(); virtual void BodySlot44(); virtual void BodySlot45(); virtual void BodySlot46(); virtual void BodySlot47();
    virtual void SetPosition(const Vector& worldPosition); /* slot 48 (+0x180), server.dll:0x8aa3fb; public Source SDK vphysics_interface.h */ virtual Vector GetPosition(); /* slot 49 (+0x188), 0x92d700; public Source SDK vphysics_interface.h, here by value */ virtual void BodySlot50(); virtual void BodySlot51(); virtual void BodySlot52(); virtual void BodySlot53(); virtual matrix3x4_t GetPositionMatrix(); /* slot 54 (+0x1b0), server.dll:0x8ab547, 0x8ac471; public Source SDK vphysics_interface.h, here by value */ virtual void BodySlot55();
    virtual void BodySlot56(); virtual void BodySlot57(); virtual void BodySlot58(); virtual void BodySlot59(); virtual void BodySlot60(); virtual void BodySlot61();
    virtual Vector GetLinearVelocity();  // slot 62 (+0x1f0)
    virtual void BodySlot63(); virtual void BodySlot64(); virtual void BodySlot65(); virtual void BodySlot66();
    virtual Vector GetAngularVelocity(); // slot 67 (+0x218)
    virtual void BodySlot68(); virtual void BodySlot69(); virtual void BodySlot70(); virtual void BodySlot71(); virtual void BodySlot72(); virtual void BodySlot73(); virtual void BodySlot74(); virtual void BodySlot75();
    virtual void BodySlot76(); virtual void BodySlot77(); virtual void BodySlot78(); virtual void BodySlot79(); virtual void BodySlot80(); virtual void BodySlot81(); virtual void BodySlot82(); virtual void BodySlot83();
    virtual void BodySlot84(); virtual void BodySlot85(); virtual void BodySlot86(); virtual void BodySlot87(); virtual void BodySlot88(); virtual void BodySlot89(); virtual void BodySlot90(); virtual void BodySlot91();
    virtual void BodySlot92(); virtual void BodySlot93(); virtual void BodySlot94(); virtual void BodySlot95(); virtual void BodySlot96(); virtual void BodySlot97(); virtual void BodySlot98(); virtual void BodySlot99();
    virtual void BodySlot100(); virtual void SetAwake(bool bAwake); /* slot 101 (+0x328), 0x88db75 of client.dll; guess: name */ virtual void BodySlot102(); virtual void BodySlot103(); virtual void BodySlot104(); virtual void BodySlot105(); virtual void BodySlot106(); virtual void BodySlot107();
    virtual void BodySlot108(); virtual void BodySlot109(); virtual void BodySlot110(); virtual Vector WorldToLocalPoint(const Vector& vecWorld) const; /* slot 111 (+0x378), server.dll:0x8a873b */ virtual void BodySlot112(); virtual Quaternion WorldToLocalRotation(const Quaternion& qWorld) const; /* slot 113 (+0x388), server.dll:0x8a51e3; guess: name */ virtual void BodySlot114(); virtual void BodySlot115();
    virtual void BodySlot116(); virtual void BodySlot117(); virtual void BodySlot118(); virtual void BodySlot119(); virtual void BodySlot120(); virtual void BodySlot121(); virtual void BodySlot122(); virtual void* GetFrictionSnapshot(int nUnk1, int nUnk2); /* slot 123 (+0x3d8), 0x921974 passes 0 and 0 and only tests for null; guess: name, parameters */
    virtual void BodySlot124(); virtual void BodySlot125(); virtual void BodySlot126(); virtual void BodySlot127(); virtual void BodySlot128(); virtual void BodySlot129(); virtual void BodySlot130(); virtual void BodySlot131();
    virtual void BodySlot132(); virtual void BodySlot133(); virtual void BodySlot134(); virtual void BodySlot135();
    virtual uint32_t GetGameFlags();     // slot 136 (+0x440), 0x927fd0 tests the held and thrown bits; public Source SDK vphysics_interface.h
    virtual void SetGameFlags(uint32_t userFlags); /* slot 137 (+0x448), 32-bit argument: 0x8d0821 */ virtual void BodySlot138(); virtual void BodySlot139(); virtual uint32_t GetEntityHandle(); /* slot 140 (+0x460): same name as in game_physics_query.h */ virtual void BodySlot141(); virtual void BodySlot142(); virtual void BodySlot143(); virtual void BodySlot144();
    virtual void BodySlot145(); virtual void BodySlot146(); virtual void BodySlot147(); virtual void BodySlot148(); virtual void BodySlot149(); virtual void BodySlot150(); virtual void BodySlot151(); virtual void BodySlot152();
    virtual void BodySlot153(); virtual void BodySlot154(); virtual void BodySlot155(); virtual void BodySlot156(); virtual void BodySlot157(); virtual bool IsStatic(); /* slot 158 (+0x4f0), 0x7d740e; public Source SDK vphysics_interface.h */ virtual bool IsAsleep(); /* slot 159 (+0x4f8), 0x8d0f50; public Source SDK vphysics_interface.h */ virtual void BodySlot160();
    virtual void BodySlot161(); virtual void BodySlot162(); virtual bool IsMotionEnabled() const; /* slot 163 (+0x518), client.dll:0x7eeaf0; public Source SDK vphysics_interface.h */ virtual void BodySlot164();
    virtual bool IsMoveable();           // slot 165 (+0x528), 0x8d1030 enables the motion of a physics box when it is false
    virtual void BodySlot166(); virtual void BodySlot167(); virtual void BodySlot168(); virtual void BodySlot169(); virtual void BodySlot170(); virtual void BodySlot171(); virtual void BodySlot172(); virtual void BodySlot173(); virtual void BodySlot174();
    virtual void Wake();                 // slot 175 (+0x578), 0x8d083d
    virtual void BodySlot176(); virtual void BodySlot177(); virtual void BodySlot178();
    // src: public Source SDK vphysics_interface.h, server.dll:0x8c6bb0 reads and rescales the two damping values.
    virtual void SetDamping(const float* linear, const float* angular); // slot 179 (+0x598)
    virtual void GetDamping(float* linear, float* angular) const;       // slot 180 (+0x5a0)
    virtual void BodySlot181(); virtual void BodySlot182(); virtual void BodySlot183(); virtual void SetTransform(const matrix3x4_t& matrix); /* slot 184 (+0x5c0), server.dll:0x8c22fd; guess: name */ virtual matrix3x4_t GetTransform(); /* slot 185 (+0x5c8), 0x9130ed; guess: name */ virtual void BodySlot186(); virtual void BodySlot187(); virtual void BodySlot188(); virtual void GetPositionAndAngles(Vector* worldPosition, QAngle* angles); /* slot 189 (+0x5e8), server.dll:0x8aa1db; guess: name (Source SDK GetPosition) */
    // slots 190 to 198 by their use in CPhysThruster::SetupForces (server.dll:0x89f8b0); names and order of the public Source SDK vphysics_interface.h
    virtual void LocalToWorld(Vector* worldPosition, const Vector& localPosition);     // slot 190 (+0x5f0)
    virtual void BodySlot191();
    virtual void LocalToWorldVector(Vector* worldVector, const Vector& localVector);   // slot 192 (+0x600)
    virtual void WorldToLocalVector(Vector* localVector, const Vector& worldVector);   // slot 193 (+0x608)
    virtual void ApplyForceCenter(const Vector& vecForce);                                // slot 194 (+0x610), client.dll:0x7eeaf0
    virtual void ApplyForceOffset(const Vector& vecForce, const Vector& vecPosition);     // slot 195 (+0x618), client.dll:0x7eeaf0, server.dll:0x8d3ad0 (CPhysImpact)
    virtual void BodySlot196(); virtual void BodySlot197();
    virtual void CalculateVelocityOffset(const Vector& forceVector, const Vector& worldPosition, Vector* centerVelocity, Vector* centerAngularVelocity); // slot 198 (+0x630); guess: name (CalculateForceOffset has the same parameters)
};
