#pragma once
// src: RTTI class hierarchy descriptors in server.dll (work/cal/m1/rtti.py server.dll CPropVRTrackedObject):
//      CPropVRTrackedObject = CBaseAnimating (+0) + IVRFlyListener (+0x7a0) + IFakeVRMoveListener (+0x7a8);
//      CPropVRHand and CPropHMDAvatar derive from it (CPropVRHand adds IVRHandSkeletonProxy at +0x868).
//      schema (work/schemas/server.dll.json: CPropVRTrackedObject 0x868 [17 fields], base CBaseAnimating 0x7a0).
// The second and third base matter to code generation: pointers to members of these classes use the 16-byte
// multiple-inheritance representation (class description builders server.dll:0x91da10 / 0x916fb0).

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "mathlib_types.h"
#include "server_networkvector.h"

// src: RTTI .?AVIVRFlyListener@@; vtable inside CPropVRTrackedObject server.dll:0xf6d450 (2 slots:
//      server.dll:0x91fb20, 0x91fbf0)
class IVRFlyListener {
public:
    virtual void OnVRFlyStarted(); // guess: name; ignores bit 30 of the collision layers when the flight does noclip
    virtual void OnVRFlyStopped(); // guess: name; restores it
};

// src: RTTI .?AVIFakeVRMoveListener@@; vtable inside CPropVRTrackedObject server.dll:0xf6d438 (2 slots:
//      server.dll:0x91fcb0, 0x91fd70)
class IFakeVRMoveListener {
public:
    virtual void OnFakeVRMoveStarted(); // guess: name; ignores bit 30 of the collision layers
    virtual void OnFakeVRMoveStopped(); // guess: name; restores it
};

// src: RTTI .?AVIVRHandSkeletonProxy@@; vtable inside CPropVRHand server.dll:0xf6ecc8 (8 slots)
class IVRHandSkeletonProxy {
public:
    virtual void SkeletonProxySlot0(); // guess: numbered, no caller studied
    virtual void SkeletonProxySlot1();
    virtual void SkeletonProxySlot2();
    virtual void SkeletonProxySlot3();
    virtual void SkeletonProxySlot4();
    virtual void SkeletonProxySlot5();
    virtual void SkeletonProxySlot6();
    virtual void SkeletonProxySlot7();
};

struct datamap_t;
// ---- CPropVRTrackedObject (schema server.dll.json: sizeof 0x868, 17 fields, base CBaseAnimating 0x7a0) ----
class CPropVRTrackedObject : public CBaseAnimating, public IVRFlyListener, public IFakeVRMoveListener {
public:
    typedef CPropVRTrackedObject ThisClass;

    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7 (+0x38), server.dll:0x9200f0 (678 B)
    void OnVRFlyStarted() override; // server.dll:0x91fb20 (196 B)
    void OnVRFlyStopped() override; // server.dll:0x91fbf0 (179 B)
    void OnFakeVRMoveStarted() override; // server.dll:0x91fcb0 (179 B)
    void OnFakeVRMoveStopped() override; // server.dll:0x91fd70 (179 B)
    void UpdatePhysicalConstraint(); // server.dll:0x91ffc0 (299 B); guess: name
    void UpdateWeldSoftness(); // slot 273 (+0x888), server.dll:0x9218d0 (442 B); guess: name
    void StorePhysicallyConstrainedTransform(); // vtable slot 272 (+0x880): server.dll:0x91fe80 (307 B); guess: name
    void OnModelChanged(); // slot 212 (+0x6a0), server.dll:0x920940 (601 B); guess: name
    void Unk_212() override; // RULE-EXCEPTION: advisory-placeholder, overrides CBaseModelEntity::Unk_212 in server_entities.h (primary vtable 0xf6d468 slot 212 -> 0x920940)
    // src: primary vtable following CBaseAnimating slots 0..259.
    virtual void TrackedObjSlot260();
    virtual uint8_t GetRootAttachment(); // slot 261 (+0x828): 0x95290 returns 0, CPropVRHand looks up "vr_controller_root"; guess: name
    virtual void TrackedObjSlot262();
    virtual void TrackedObjSlot263();
    virtual void TrackedObjSlot264();
    virtual const char* GetDefaultModelName(); // slot 265 (+0x848): 0x2099e0 returns ""; guess: name
    virtual Vector GetDefaultBoundsMins(); // slot 266 (+0x850): 0x936460 returns (-4, -4, -4); guess: name
    virtual Vector GetDefaultBoundsMaxs(); // slot 267 (+0x858): 0x936440 returns (4, 4, 4); guess: name
    virtual void OnFoundInitialSafeLocation(); // slot 268 (+0x860): 0x920da0; guess: name
    virtual void CreateWeldJoint(matrix3x4_t transform); // slot 269 (+0x868): server.dll:0x9203a0 ("Weld Joint: %s -> %s"); guess: name

    static datamap_t m_DataMap; // src: server.dll:0x11d6050 (the map the recorded data description of CPropVRTrackedObject fills; named by its entity class info)
    CPropVRTrackedObject(); // server.dll:0x91f730 (called by the inline CPropHMDAvatar constructor, schema class ops 0x916d10)
    class IPhysicsBody* m_pWeldBody;           // +0x7b0 guess: name; created by Spawn (0x9200f0) and destroyed with the joint by the destructor 0x91f980
    class IPhysicsHierarchyJoint* m_pWeldJoint; // +0x7b8 guess: name; server.dll:0x9218d0
    bool m_bShouldBePhysicallyConstrained;     // +0x7c0
    bool m_bFoundInitialSafeLocation;          // +0x7c1
    // src: constructor server.dll:0x91f730 (count, memory, grow size zeroed) and destructor 0x91fa92 (Purge, elements without
    //      destructor); 0x91ffe4 and 0x920efb only test for an empty vector. guess: name and element type
    CUtlVector<CBaseHandle> m_hNoCollisionReasons; // +0x7c8
    bool m_bIsTracking;                        // +0x7e0
    Vector m_vTrackedPosition;                 // +0x7e4
    QAngle m_qTrackedAngles;                   // +0x7f0
    CNetworkVector(m_vPhysicallyConstrainedPosition); // +0x7fc
    CNetworkQAngle(m_qPhysicallyConstrainedAngles);   // +0x808
    CNetworkVector(m_vWeldTransformPosition);         // +0x814
    CNetworkQAngle(m_qWeldTransformAngles);           // +0x820
    bool m_bClientIsAuthoritativeForTransform; // +0x82c
    bool m_bIsInContact;                       // +0x82d
    bool m_bIsInContactTeleportClip;           // +0x82e
    Vector m_vTeleportClipPos;                 // +0x830
    bool m_bIsInContactSolidPostTeleportClip;  // +0x83c
    Vector m_vSolidPostTeleportClipPos;        // +0x840
    Vector m_vLocalPosition;                   // +0x84c
    QAngle m_qLocalAngles;                     // +0x858
};
static_assert(offsetof(CPropVRTrackedObject, m_bShouldBePhysicallyConstrained) == 0x7c0, "m_bShouldBePhysicallyConstrained");
static_assert(offsetof(CPropVRTrackedObject, m_hNoCollisionReasons) == 0x7c8, "m_hNoCollisionReasons");
static_assert(offsetof(CPropVRTrackedObject, m_bIsTracking) == 0x7e0, "m_bIsTracking");
static_assert(offsetof(CPropVRTrackedObject, m_vTrackedPosition) == 0x7e4, "m_vTrackedPosition");
static_assert(offsetof(CPropVRTrackedObject, m_vPhysicallyConstrainedPosition) == 0x7fc, "m_vPhysicallyConstrainedPosition");
static_assert(offsetof(CPropVRTrackedObject, m_vTeleportClipPos) == 0x830, "m_vTeleportClipPos");
static_assert(offsetof(CPropVRTrackedObject, m_qLocalAngles) == 0x858, "m_qLocalAngles");
static_assert(sizeof(CPropVRTrackedObject) == 0x868, "CPropVRTrackedObject size");
