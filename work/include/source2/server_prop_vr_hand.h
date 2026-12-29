#pragma once
// src: RTTI (.?AVCPropVRHand@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CPropVRHand 0xb38 [42 fields], base CBaseModelEntity 0x638);
//      reads server_entities.h read-only.
// Standalone Source 2 server CPropVRHand header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "server_networkutlvector.h"
#include "server_prop_vr_tracked_object.h"
#include "server_vr_hand_attachment.h"
#include "vscript/hscript.h"

class CPropHMDAvatar;

struct CVRHandSceneNode {
    uint8_t m_Opaque00[0x10];   // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque CGameSceneNode prefix before world matrix (+0x10)
    matrix3x4_t m_matWorld; // +0x10..+0x40
};
static_assert(offsetof(CVRHandSceneNode, m_matWorld) == 0x10, "CVRHandSceneNode::m_matWorld");

// ---- CInteractionManager (schema server.dll.json: sizeof 0xe0, 11 fields) ----
struct CInteractionManager {
    virtual ~CInteractionManager(); // +0x00

    int32_t m_nActiveInteraction;                             // +0x08
    matrix3x4_t m_matHoldTransform;                           // +0x0c
    CHandle<CBaseEntity> m_hSelf;                             // +0x3c
    CHandle<CBaseEntity> m_hPlayer;                           // +0x40
    CHandle<CBaseEntity> m_hInteractionTarget;                // +0x44
    matrix3x4_t m_mInteractionTransformInit;                  // +0x48
    matrix3x4_t m_mInteractionTransformTarget;                // +0x78
    float m_flInteractionLerp;                                // +0xa8
    bool m_bAllInteractionsDisabled;                          // +0xac
    CUtlVector<CHandle<CBaseEntity>> m_vecPreventionEntities; // +0xb0
    CUtlVector<void*> m_vecHandInteractions;                  // +0xc8
};
static_assert(offsetof(CInteractionManager, m_hPlayer) == 0x40, "CInteractionManager::m_hPlayer");
static_assert(sizeof(CInteractionManager) == 0xe0, "CInteractionManager size");

class CPropVRHand;

void Server_VRHandEnsureAbsTransform(CVRHandSceneNode* pNode);                                     // src: server.dll:0x0b49a0
void Server_VRHandMatrixAngles(const matrix3x4_t& mat, QAngle& angOut);                            // src: server.dll:0xb8c030
int32_t Server_VRHandBaseDrawDebugTextOverlays(CBaseAnimating* pSelf, uint64_t nBits, int32_t nFlags); // src: server.dll:0x6f76d0

// ---- CPropVRHand (schema server.dll.json: sizeof 0xb38, 42 fields, base CPropVRTrackedObject 0x868) ----
// src: RTTI class hierarchy (work/cal/m1/rtti.py server.dll CPropVRHand): CPropVRTrackedObject (+0, 0x868) and
//      IVRHandSkeletonProxy (+0x868)
class CPropVRHand : public CPropVRTrackedObject, public IVRHandSkeletonProxy {
public:
    typedef CPropVRHand ThisClass;

    void Activate(int nActivateType) override; // slot 9, server.dll:0x91c100
    int32_t DrawDebugTextOverlays(uint64_t nOverlayBits, int32_t nFlags); // slot 84, server.dll:0x91d2c0 (841 B)
    uint8_t GetRootAttachment() override; // slot 261, server.dll:0x91cde0
    void Unk_212() override; // server.dll:0x91c7f0, resets use and hold attachment indices // RULE-EXCEPTION: advisory-placeholder, inherited from CPropVRTrackedObject
    void Unk_269(matrix3x4_t transform) override; // server.dll:0x919630 // RULE-EXCEPTION: advisory-placeholder, inherited from CPropVRTrackedObject
    // Own and inherited virtual slots 270..276 (vtable server.dll:0xf6e3c8).
    virtual CBaseEntity* GetPlayerOwner();                  // slot 270 (+0x870), server.dll:0x91c890; guess: name
    virtual bool IsClientAuthoritativeForTransform();       // slot 271 (+0x878), server.dll:0x9218c0; guess: name
    virtual void StorePhysicallyConstrainedTransform();     // slot 272 (+0x880), server.dll:0x91ceb0 (609 B); guess: name
    virtual void UpdateWeldSoftness();                      // slot 273 (+0x888), server.dll:0x9218d0; guess: name
    virtual void UpdateHandAttachments();                   // slot 274 (+0x890), server.dll:0x91d120 (415 B); guess: name
    virtual CBaseVRHandAttachment* GetActiveHandAttachment(); // slot 275 (+0x898), server.dll:0x90af80; guess: name
    virtual void InitializeHand(int32_t nHandID, CPropHMDAvatar* pAvatar); // slot 276 (+0x8a0), server.dll:0x918f80 (921 B); guess: name
    // Read the transform of an attachment, looked up once; false without one. guess: names
    bool UpdateUseTransform();  // server.dll:0x91c200
    bool UpdateHoldTransform(); // server.dll:0x91c300
    void UpdateHandAttachments(const Vector& vecOrigin, const QAngle& angles, float flScale); // expanded in slot 274; guess: name
    matrix3x4_t GetOriginTransform(); // expanded in slot 274; guess: name
    // Slots 282..286 of the vtable; they can be virtual once slots 277..281 are declared.
    matrix3x4_t GetHoverTransform(); // server.dll:0x91c6b0 (309 B), slot 286; guess: name
    Vector GetUseForwardVector(); // server.dll:0x91c420 (111 B)
    Vector GetUseOrigin();        // server.dll:0x91c490 (111 B)
    QAngle GetUseAngles();        // server.dll:0x91c500 (75 B)

    // src: script binding names in the class description builder server.dll:0x91da10 (#func strings; parameter
    //      names from the bound name lists)
    void ScriptFireHapticPulse(int nStrength); // server.dll:0x91aac0
    void ScriptFireHapticPulsePrecise(int nPulseDuration); // server.dll:0x91ab20
    void ScriptSetHandAttachment(HSCRIPT hAttachment); // server.dll:0x91ab80
    HSCRIPT ScriptGetHandAttachment(); // server.dll:0x91b410
    void ScriptAddHandAttachment(HSCRIPT hAttachment); // server.dll:0x91ad30
    void ScriptRemoveHandAttachmentByHandle(HSCRIPT hAttachment); // server.dll:0x91ad90
    CBaseVRHandAttachment* GetHandAttachment(int i) const; // expanded with its range check in server.dll:0x7b6f30, 0x91ae80, 0x91b0f0; guess: name
    int FindHandModelOverride(const char* pModelName); // server.dll:0x91a970 (325 B); guess: name
    HSCRIPT ScriptFindHandModelOverride(const char* pModelName); // server.dll:0x91ae80
    HSCRIPT ScriptAddHandModelOverride(const char* pModelName); // server.dll:0x91af20
    void ScriptRemoveHandModelOverride(const char* pModelName); // server.dll:0x91b0f0
    void ScriptRemoveAllHandModelOverrides(); // server.dll:0x91b250
    HSCRIPT ScriptGetPlayerOwner(); // server.dll:0x91b4b0
    int ScriptGetHandID(); // server.dll:0x91b4f0
    int ScriptGetLiteralHandType(); // server.dll:0x91b500
    Vector ScriptGetVelocity(); // server.dll:0x89e1e0

    class NetworkVar_m_hHMDAvatar {
    public:
        static void NetworkStateChanged(void* pVar) {
            NetworkVarStateChanged<ThisClass>(pVar, offsetof(ThisClass, m_hHMDAvatar), ChangeAccessorFieldPathIndex_t());
        }
    };

    uint8_t m_OpaqueHandHead[0x38];        // +0x870..+0x8a8 // RULE-EXCEPTION: filler-member, opaque hand state before m_hActiveHandAttachment
    CHandle<CBaseVRHandAttachment> m_hActiveHandAttachment; // +0x8a8
    CNetworkEntityHandle<CPropHMDAvatar, NetworkVar_m_hHMDAvatar> m_hHMDAvatar; // +0x8ac
    bool m_bVrSkeletonActive;              // +0x8b0
    int32_t m_nVrBoneCount;                // +0x8b4
    uint32_t m_unVrCompressedBoneTransformsSize; // +0x8b8
    uint8_t m_vrCompressedBoneTransforms[0x44]; // +0x8bc..+0x900
    CNetworkUtlVector(CHandle<CBaseVRHandAttachment>, m_hAttachments); // +0x900
    CNetworkVar(bool, m_bInitialized);     // +0x918
    CNetworkVar(bool, m_bIsInView);        // +0x919
    CNetworkVar(int32_t, m_nHandID);       // +0x91c
    float m_flTriggerAnalogValue;          // +0x920
    float m_flGripAnalogValue;             // +0x924
    float m_flFinger0;                     // +0x928
    float m_flFinger1;                     // +0x92c
    float m_flFinger2;                     // +0x930
    float m_flFinger3;                     // +0x934
    float m_flFinger4;                     // +0x938
    float m_flFingerSplay0;                // +0x93c
    float m_flFingerSplay1;                // +0x940
    float m_flFingerSplay2;                // +0x944
    float m_flFingerSplay3;                // +0x948
    float m_flTrackpadAnalogValueX;        // +0x94c
    float m_flTrackpadAnalogValueY;        // +0x950
    float m_flJoystickAnalogValueX;        // +0x954
    float m_flJoystickAnalogValueY;        // +0x958
    CNetworkVar(bool, m_bCanPerformUse);   // +0x95c
    bool m_bTipTransformInitialized;       // +0x95d
    Vector m_localTipOrigin;               // +0x960
    QAngle m_localTipAngles;               // +0x96c
    float m_flHapticPulseTime;             // +0x978
    uint16_t m_nHapticPulseInterval;       // +0x97c
    CInteractionManager m_InteractionMgr;  // +0x980..+0xa60
    matrix3x4_t m_matUseTransform;         // +0xa60..+0xa90
    // src: schema type 0xf000000000000076, byte stores in server.dll:0x91c7f0.
    uint8_t m_nAttachUseIndex;             // +0xa90
    matrix3x4_t m_matHoldTransform;        // +0xa94
    uint8_t m_nAttachHoldIndex;            // +0xac4
    matrix3x4_t m_matHoverTransform;       // +0xac8
    uint8_t m_nAttachHoverIndex;           // +0xaf8
    uint8_t m_nAttachOriginIndex;          // +0xaf9
    CNetworkVar(int32_t, m_LiteralHandType); // +0xafc
    uint8_t m_OpaqueHandTail[0x30];        // +0xb00..+0xb30 // RULE-EXCEPTION: filler-member, opaque hand state between m_LiteralHandType and m_bAttachedToTrackedBody
    CNetworkVar(bool, m_bAttachedToTrackedBody); // +0xb30
    bool m_bWaitingToAttach;               // +0xb31
};
static_assert(offsetof(CPropVRHand, m_hHMDAvatar) == 0x8ac, "CPropVRHand::m_hHMDAvatar");
static_assert(offsetof(CPropVRHand, m_hAttachments) == 0x900, "CPropVRHand::m_hAttachments");
static_assert(offsetof(CPropVRHand, m_bInitialized) == 0x918, "CPropVRHand::m_bInitialized");
static_assert(offsetof(CPropVRHand, m_nHandID) == 0x91c, "CPropVRHand::m_nHandID");
static_assert(offsetof(CPropVRHand, m_bCanPerformUse) == 0x95c, "CPropVRHand::m_bCanPerformUse");
static_assert(offsetof(CPropVRHand, m_InteractionMgr) == 0x980, "CPropVRHand::m_InteractionMgr");
static_assert(offsetof(CPropVRHand, m_nAttachUseIndex) == 0xa90, "CPropVRHand::m_nAttachUseIndex");
static_assert(offsetof(CPropVRHand, m_nAttachHoldIndex) == 0xac4, "CPropVRHand::m_nAttachHoldIndex");
static_assert(offsetof(CPropVRHand, m_matUseTransform) == 0xa60, "CPropVRHand::m_matUseTransform");
static_assert(offsetof(CPropVRHand, m_LiteralHandType) == 0xafc, "CPropVRHand::m_LiteralHandType");
static_assert(offsetof(CPropVRHand, m_bAttachedToTrackedBody) == 0xb30, "CPropVRHand::m_bAttachedToTrackedBody");
static_assert(sizeof(CPropVRHand) == 0xb38, "CPropVRHand size");
