#pragma once
// src: RTTI (.?AVC_BaseVRHandAttachment@@, .?AVC_VRHandModelOverride@@, .?AVC_BaseAnimating@@ in client.dll)
//      schema (work/schemas/client.dll.json C_BaseVRHandAttachment sizeof 2304, 6 fields;
//              C_VRHandModelOverride sizeof 2304, 0 fields)
// Canonical Source 2 C_BaseVRHandAttachment & C_VRHandModelOverride header
// (reads client_entities.h, client_prop_vr_hand.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "client_prop_vr_hand.h"
#include "entity_io.h"

struct CVrMaterialBinding {
    uint8_t m_Opaque00[0x10]; // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque ResourceBinding_t prefix
    uint8_t m_bFlag0 : 1;     // +0x10 bit 0
    uint8_t m_bIsError : 1;   // +0x10 bit 1
};
static_assert(offsetof(CVrMaterialBinding, m_Opaque00) == 0, "CVrMaterialBinding layout");

struct CVrMaterialOverrideArg {
    CVrMaterialBinding* m_pBinding;
    explicit CVrMaterialOverrideArg(CVrMaterialBinding* p) : m_pBinding(p) {}
    CVrMaterialOverrideArg(const CVrMaterialOverrideArg& other) : m_pBinding(other.m_pBinding) {}
};
static_assert(sizeof(CVrMaterialOverrideArg) == 8, "CVrMaterialOverrideArg size");

class IVrMaterialSink {
public:
    virtual void v00(); virtual void v01();
    virtual void SetMaterialOverride(CVrMaterialOverrideArg hMat, bool bOverride); // slot 2 (+0x10)
};

struct CVrAttachSceneObject {
    void* m_pReserved00;               // +0x00
    IVrMaterialSink* m_pMaterialSink;  // +0x08
    uint8_t m_Opaque10[0x18];          // +0x10..+0x28 // RULE-EXCEPTION: filler-member, opaque scene object fields before flags (+0x28)
    uint32_t m_nFlags;                 // +0x28
};
static_assert(offsetof(CVrAttachSceneObject, m_pMaterialSink) == 0x08, "CVrAttachSceneObject::m_pMaterialSink");
static_assert(offsetof(CVrAttachSceneObject, m_nFlags) == 0x28, "CVrAttachSceneObject::m_nFlags");

class IVrAttachHandEntity : public C_BaseAnimating {
public:
    virtual void v260(); virtual void v261(); virtual void v262(); virtual void v263();
    virtual void v264(); virtual void v265(); virtual void v266(); virtual void v267();
    virtual void v268(); virtual void v269(); virtual void v270(); virtual void v271();
    virtual void UpdateHandAttachment();         // slot 272 (+0x880)
    virtual void v273(); virtual void v274();
    virtual C_BaseEntity* GetActiveAttachment(); // slot 275 (+0x898)
};

struct CVrAttachEntityList {
    uint8_t m_Opaque00[0x18];       // +0x00..+0x18 // RULE-EXCEPTION: filler-member, opaque CGameEntitySystem header before entity list chunks (+0x18)
    CEntityIdentity* m_pChunks[64]; // +0x18
};

struct CVrSkeletonModelState {
    uint8_t m_Opaque00[0x210]; // +0x000..+0x210 // RULE-EXCEPTION: filler-member, opaque CSkeletonInstance prefix before m_hModel (+0x210)
    void* m_pModelRef;         // +0x210
};
static_assert(offsetof(CVrSkeletonModelState, m_pModelRef) == 0x210, "CVrSkeletonModelState::m_pModelRef");

class IVrAttachSceneNode {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08();
    virtual CVrSkeletonModelState* GetSkeletonForAnim(); // slot 9 (+0x48)
};

struct CVrAttachBodyComponent {
    void* m_pReserved00;         // +0x00
    IVrAttachSceneNode* m_pNode; // +0x08
};

extern int32_t g_nVrAttachBodyComponentIdx; // src: client.dll:0x10a9940

class C_BaseVRHandAttachment : public C_BaseAnimating {
public:
    // inline constructor: schema class ops client.dll:0x7a5070 / 0x8ae4d0 (the old-hand handle is reset last)
    C_BaseVRHandAttachment() {
        m_bIsAttached = false;
        m_hOldAttachedHand = CBaseHandle();
    }
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    int OnSceneObjectCreated(class CSceneObject* pSceneObj) override; // slot 133: client.dll:0x7a41d0
    // Slots 260..265 follow C_BaseAnimating (ends at slot 259).
    virtual bool ShouldRenderHand(); // slot 260 (+0x820): client.dll:0x074430 (true); C_VRHandModelOverride overrides slot 260
    virtual void OnPostAvatarUpdate(); // slot 261 (+0x828): client.dll:0x074100; called 0-arg by C_PropHMDAvatar::Simulate (client.dll:0x886d60); guess: name
    virtual bool ShouldPreventHandHide(); // slot 262 (+0x830): client.dll:0x074440 (false); guess: name
    virtual void UpdateTransformFromHand(const Vector& vecOrigin, const QAngle& angles, float flScale); // slot 263 (+0x838): client.dll:0x7a42c0; guess: name
    virtual void OnTransformUpdated(); // slot 264 (+0x840): client.dll:0x074100; guess: name
    virtual bool IsFollowingHand(); // slot 265 (+0x848): client.dll:0x7a39c0; guess: name
    void AttachToHand(C_PropVRHand* pOldHand, C_PropVRHand* pHand, bool bSetParent); // slot 274: client.dll:0x7a4920 guess: names
    void DetachFromHand(C_PropVRHand* pHand);                                        // slot 275: client.dll:0x7a4af0 guess: names
    bool IsActiveHandOverride() const;                                               // slot 265 (+0x848): client.dll:0x7a39c0 (144 B)

    CBaseHandle m_hOldAttachedHand;            // +0x0898 (2200)
    uint32_t m_nAlign89C;                      // +0x089c
    CVrMaterialBinding* m_hMaterialOverride = nullptr; // +0x08a0 (2208)
    CEntityIOOutput m_OnAttachedToHand;        // +0x08a8 (2216)
    CEntityIOOutput m_OnDetachedFromHand;      // +0x08d0 (2256)
    CBaseHandle m_hAttachedHand;               // +0x08f8 (2296)
    bool m_bIsAttached;                        // +0x08fc (2300)
    uint8_t m_nAlign8FD[3];                    // +0x08fd..+0x0900
};
static_assert(offsetof(C_BaseVRHandAttachment, m_hOldAttachedHand) == 0x898, "C_BaseVRHandAttachment::m_hOldAttachedHand");
static_assert(offsetof(C_BaseVRHandAttachment, m_hMaterialOverride) == 0x8a0, "C_BaseVRHandAttachment::m_hMaterialOverride");
static_assert(offsetof(C_BaseVRHandAttachment, m_hAttachedHand) == 0x8f8, "C_BaseVRHandAttachment::m_hAttachedHand");
static_assert(sizeof(C_BaseVRHandAttachment) == 2304, "C_BaseVRHandAttachment size");

class C_VRHandModelOverride : public C_BaseVRHandAttachment {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    bool ShouldShowHand(); // src: client.dll:0x8ae210
};
static_assert(sizeof(C_VRHandModelOverride) == 2304, "C_VRHandModelOverride size");
