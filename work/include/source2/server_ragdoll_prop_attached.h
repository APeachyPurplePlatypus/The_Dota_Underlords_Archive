#pragma once
// src: RTTI (.?AVCRagdollPropAttached@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CRagdollPropAttached 0x9a0 [6 fields], base CRagdollProp 0x960);
//      reads server_entities.h read-only.
// Standalone Source 2 server CRagdollPropAttached header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

struct CRagdollActivationRecord {
    uint8_t m_Opaque00[0x18030]; // +0x00..+0x18030 // RULE-EXCEPTION: filler-member, opaque ragdoll activation record (0x18030 B)
};
static_assert(sizeof(CRagdollActivationRecord) == 0x18030, "CRagdollActivationRecord size");

struct CRagdollAttachedActivationRecord {
    uint8_t m_Opaque00[0x18060]; // +0x00..+0x18060 // RULE-EXCEPTION: filler-member, opaque attached ragdoll activation record (0x18060 B)
};
static_assert(sizeof(CRagdollAttachedActivationRecord) == 0x18060, "CRagdollAttachedActivationRecord size");

class CRagdollPropAttached;

void Server_RagdollAttachedBaseActivate(CBaseEntity* pSelf, int nActivateType);                                                      // src: server.dll:0x6f2ea0
void Server_RagdollAttachedRestoreAttached(CRagdollPropAttached* pSelf, CRagdollAttachedActivationRecord* pRec);  // src: server.dll:0x8c6e70
void Server_RagdollAttachedDetach(CRagdollPropAttached* pSelf);                                                   // src: server.dll:0x8c6bb0
void Server_RagdollAttachedBaseVPhysicsUpdate(CBaseEntity* pSelf, void* pPhysics);                                // src: server.dll:0x8c25c0

// ---- CRagdollPropAttached (schema server.dll.json: sizeof 0x9a0, 6 fields, base CRagdollProp) ----
class CRagdollPropAttached : public CRagdollProp {
public:
    CRagdollPropAttached(); // server.dll:0x8c4380
    void Activate(int nActivateType) override; // slot 9; server.dll:0x8c4920 (166 B)
    void VPhysicsUpdate(void* pPhysics);  // server.dll:0x8c6b70 (58 B)

    int32_t m_boneIndexAttached;                                    // +0x960
    int32_t m_ragdollAttachedObjectIndex;                           // +0x964
    Vector m_attachmentPointBoneSpace;                              // +0x968..+0x974
    Vector m_attachmentPointRagdollSpace;                           // +0x974..+0x980
    bool m_bShouldDetach;                                           // +0x980
    uint8_t m_nAlign981[7];                                         // +0x981..+0x988
    void* m_pAttachConstraint;                                      // +0x988
    bool m_bShouldDeleteAttachedActivationRecord;                   // +0x990
    uint8_t m_nAlign991[7];                                         // +0x991..+0x998
    CRagdollAttachedActivationRecord* m_pAttachedActivationRecord;  // +0x998
};
static_assert(offsetof(CRagdollPropAttached, m_bShouldDeleteActivationRecord) == 0x8a0, "CRagdollPropAttached::m_bShouldDeleteActivationRecord");
static_assert(offsetof(CRagdollPropAttached, m_pActivationRecord) == 0x8a8, "CRagdollPropAttached::m_pActivationRecord");
static_assert(offsetof(CRagdollPropAttached, m_boneIndexAttached) == 0x960, "CRagdollPropAttached::m_boneIndexAttached");
static_assert(offsetof(CRagdollPropAttached, m_bShouldDetach) == 0x980, "CRagdollPropAttached::m_bShouldDetach");
static_assert(offsetof(CRagdollPropAttached, m_bShouldDeleteAttachedActivationRecord) == 0x990, "CRagdollPropAttached::m_bShouldDeleteAttachedActivationRecord");
static_assert(offsetof(CRagdollPropAttached, m_pAttachedActivationRecord) == 0x998, "CRagdollPropAttached::m_pAttachedActivationRecord");
static_assert(sizeof(CRagdollPropAttached) == 0x9a0, "CRagdollPropAttached size");
