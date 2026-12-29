#pragma once
// src: RTTI .?AVCBaseVRHandAttachment@@, .?AVCVRHandModelOverride@@; schema work/schemas/server.dll.json (both sizeof 0x7f8);
//      member names: data description server.dll:0x065a80
#include "network_entity_handle.h"
#include "networkvar.h"
#include "server_entities.h"

class CPropVRHand;

class CBaseVRHandAttachment : public CBaseAnimating {
public:
    typedef CBaseVRHandAttachment ThisClass;

    // Slots 260..278 follow the slots of CBaseAnimating; only 264, 266 to 268 and 278 are studied.
    virtual void AttachmentSlot260(); virtual void AttachmentSlot261(); virtual void AttachmentSlot262(); virtual void AttachmentSlot263();
    virtual void OnOtherAttachmentDetached(CBaseVRHandAttachment* pOther); // slot 264 (+0x840): empty here, called at server.dll:0x7b70e7; guess: name
    virtual void AttachmentSlot265();
    // Called by the hand in every update (server.dll:0x91d120). guess: names
    virtual void UpdateTransformFromHand(const Vector& vecOrigin, const QAngle& angles, float flScale); // slot 266 (+0x850): server.dll:0x7b73d0
    virtual void OnTransformUpdated(); // slot 267 (+0x858): empty here
    virtual bool IsFollowingHand();    // slot 268 (+0x860): server.dll:0x7b6880
    virtual void AttachmentSlot269();
    virtual bool CanBeActive();         // slot 270 (+0x870): server.dll:0x951f0 (returns true); checked in CPropVRHand::DrawDebugTextOverlays (0x91d442); guess: name
    virtual void AttachmentSlot271();
    virtual void AttachmentSlot272();
    virtual bool IsDefaultAttachment(); // slot 273 (+0x888): server.dll:0x95290 (returns false); checked for " [default]" in 0x91d4f6; guess: name
    virtual void AttachmentSlot274();
    virtual void AttachmentSlot275(); virtual void AttachmentSlot276();
    virtual void AttachmentSlot277();
    virtual void OnDetachedFromHand(CPropVRHand* pHand); // slot 278 (+0x8b0): server.dll:0x7b7a30 (515 B); guess: name

    void DetachFromHand(); // server.dll:0x7b6f30 (481 B); guess: name (clears m_bIsAttached, fires m_OnDetachedFromHand)

    CEntityIOOutput m_OnAttachedToHand;   // +0x7a0
    CEntityIOOutput m_OnDetachedFromHand; // +0x7c8

    class NetworkVar_m_hAttachedHand {
    public:
        static void NetworkStateChanged(void* pVar) {
            NetworkVarStateChanged<ThisClass>(pVar, offsetof(ThisClass, m_hAttachedHand), ChangeAccessorFieldPathIndex_t());
        }
    };
    CNetworkEntityHandle<CPropVRHand, NetworkVar_m_hAttachedHand> m_hAttachedHand; // +0x7f0
    CNetworkVar(bool, m_bIsAttached);                                              // +0x7f4
};
static_assert(offsetof(CBaseVRHandAttachment, m_hAttachedHand) == 0x7f0, "m_hAttachedHand");
static_assert(sizeof(CBaseVRHandAttachment) == 0x7f8, "CBaseVRHandAttachment size");

// src: guess - transform pair passed inside teleport entity event data (server.dll:0x7b6a10)
struct VRTeleportTransform_t {
    Vector m_vecOrigin; // +0x00
    QAngle m_angAngles; // +0x0c
};

struct VRTeleportEventData_t {
    const VRTeleportTransform_t* m_pOldTransform; // +0x00
};

class CVRHandModelOverride : public CBaseVRHandAttachment {
public:
    void UpdateTransformFromHand(const Vector& vecOrigin, const QAngle& angles, float flScale) override; // slot 266 (+0x850): server.dll:0x98d330
    // src: guess - teleports this override relative to a moved/teleported target entity (server.dll:0x7b6a10, 249 B)
    void OnTargetEntityEvent(CBaseEntity* pOther, int nEvent, const VRTeleportEventData_t* pEventData);
};
static_assert(sizeof(CVRHandModelOverride) == 0x7f8, "CVRHandModelOverride size");
