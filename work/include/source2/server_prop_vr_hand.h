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

struct CVRHandSceneNode {
    uint8_t m_Opaque00[0x10];   // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque CGameSceneNode prefix before world matrix (+0x10)
    matrix3x4_t m_matWorld; // +0x10..+0x40
};
static_assert(offsetof(CVRHandSceneNode, m_matWorld) == 0x10, "CVRHandSceneNode::m_matWorld");

class CPropVRHand;

void Server_VRHandEnsureAbsTransform(CVRHandSceneNode* pNode);                // src: server.dll:0x0b49a0
void Server_VRHandMatrixAngles(const matrix3x4_t& mat, QAngle& angOut);   // src: server.dll:0xb8c030

// ---- CPropVRHand (schema server.dll.json: sizeof 0xb38, 42 fields, base CPropVRTrackedObject 0x868) ----
// src: RTTI class hierarchy (work/cal/m1/rtti.py server.dll CPropVRHand): CPropVRTrackedObject (+0, 0x868) and
//      IVRHandSkeletonProxy (+0x868)
class CPropVRHand : public CPropVRTrackedObject, public IVRHandSkeletonProxy {
public:
    typedef CPropVRHand ThisClass;

    void Activate(int nActivateType) override; // slot 9, server.dll:0x91c100
    uint8_t GetRootAttachment() override; // slot 261, server.dll:0x91cde0
    void Unk_212() override; // server.dll:0x91c7f0, resets use and hold attachment indices
    void Unk_269(matrix3x4_t transform) override; // server.dll:0x919630
    // Read the transform of an attachment, looked up once; false without one. guess: names
    bool UpdateUseTransform();  // server.dll:0x91c200
    bool UpdateHoldTransform(); // server.dll:0x91c300
    void StorePhysicallyConstrainedTransform(); // slot 272, server.dll:0x91ceb0 (609 B); guess: name
    void UpdateHandAttachments(); // slot 274, server.dll:0x91d120 (415 B); guess: name
    void UpdateHandAttachments(const Vector& vecOrigin, const QAngle& angles, float flScale); // expanded in slot 274; guess: name
    matrix3x4_t GetOriginTransform(); // expanded in slot 274; guess: name
    // Slots 282..286 of the vtable; they can be virtual once slots 270..281 are declared.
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

    uint8_t m_OpaqueHandHead[0x90];        // +0x870..+0x900 // RULE-EXCEPTION: filler-member, opaque hand state before m_hAttachments
    CNetworkUtlVector(CHandle<CBaseVRHandAttachment>, m_hAttachments); // +0x900
    bool m_bInitialized;                   // +0x918
    uint8_t m_OpaqueHandInput[0x147];      // +0x919..+0xa60 // RULE-EXCEPTION: filler-member, hand input and pose state before m_matUseTransform
    matrix3x4_t m_matUseTransform;     // +0xa60..+0xa90
    // src: schema type 0xf000000000000076, byte stores in server.dll:0x91c7f0.
    uint8_t m_nAttachUseIndex;            // +0xa90
    matrix3x4_t m_matHoldTransform;   // +0xa94
    uint8_t m_nAttachHoldIndex;           // +0xac4
    matrix3x4_t m_matHoverTransform;  // +0xac8
    uint8_t m_nAttachHoverIndex;          // +0xaf8
    uint8_t m_nAttachOriginIndex;         // +0xaf9
    uint8_t m_OpaqueHandTail[0x3e];      // +0xafa..+0xb38 // RULE-EXCEPTION: filler-member, opaque CPropVRHand tail after attachment indices
};
static_assert(offsetof(CPropVRHand, m_hAttachments) == 0x900, "CPropVRHand::m_hAttachments");
static_assert(offsetof(CPropVRHand, m_bInitialized) == 0x918, "CPropVRHand::m_bInitialized");
static_assert(offsetof(CPropVRHand, m_nAttachUseIndex) == 0xa90, "CPropVRHand::m_nAttachUseIndex");
static_assert(offsetof(CPropVRHand, m_nAttachHoldIndex) == 0xac4, "CPropVRHand::m_nAttachHoldIndex");
static_assert(offsetof(CPropVRHand, m_matUseTransform) == 0xa60, "CPropVRHand::m_matUseTransform");
static_assert(sizeof(CPropVRHand) == 0xb38, "CPropVRHand size");
