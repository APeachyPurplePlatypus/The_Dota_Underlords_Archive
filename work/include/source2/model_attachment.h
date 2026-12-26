#pragma once
// The attachments of a model. src: public Source 2 model schema CAttachment (member names and types; the offsets come before the
//      rotations here); server.dll:0xba0060, 0xba0170 (table at +0x2b0 of the model), 0xb9f7e0 (weights and indices of a slot)
#include <stddef.h>
#include <stdint.h>

#include "mathlib_types.h"
#include "tier1/utlvector.h"

class CAttachment { // schema name
public:
    enum { MAX_INFLUENCES = 3 }; // schema

    const char* m_name;                              // +0x00
    const char* m_influenceNames[MAX_INFLUENCES];    // +0x08
    Vector m_vInfluenceOffsets[MAX_INFLUENCES];      // +0x20 (transformed as points, server.dll:0xb9f914)
    Quaternion m_vInfluenceRotations[MAX_INFLUENCES]; // +0x44
    float m_influenceWeights[MAX_INFLUENCES];        // +0x74
    bool m_bInfluenceRootTransform[MAX_INFLUENCES];  // +0x80
    uint8_t m_nInfluences;                           // +0x83
    bool m_bIgnoreRotation;                          // +0x84
};
static_assert(offsetof(CAttachment, m_vInfluenceRotations) == 0x44, "CAttachment::m_vInfluenceRotations");
static_assert(offsetof(CAttachment, m_nInfluences) == 0x83, "CAttachment::m_nInfluences");
static_assert(offsetof(CAttachment, m_bIgnoreRotation) == 0x84, "CAttachment::m_bIgnoreRotation");

// guess: struct and member names. An attachment with its bones found.
struct CAttachmentSlot {
    void* m_pOwner;                                         // +0x00 use not known
    const CAttachment* m_pAttachment;                       // +0x08
    int32_t m_nInfluenceBones[CAttachment::MAX_INFLUENCES]; // +0x10 -2 is the root (server.dll:0xb9f8ef)
    float m_flInfluenceWeights[CAttachment::MAX_INFLUENCES]; // +0x1c
    uint8_t m_nIndex;                                       // +0x28 the place of its transform (server.dll:0xba01c2)
};
static_assert(sizeof(CAttachmentSlot) == 0x30, "CAttachmentSlot size");

// guess: name. The attachments that act on a model; the members before them belong to CStudioHdr (studio_hdr.h).
class CModelAttachmentTable {
public:
    uint64_t m_aModelHeaderWords[0x2b0 / 8];   // +0x000 not reached by the code here
    CUtlVector<CAttachmentSlot> m_Attachments; // +0x2b0

    bool GetAttachmentTransformWithOffset(uint8_t nAttachmentIndex, const Vector* pLocalOffset, const void* pBoneTransforms,
                                          void* pOutTransform) const; // src: server.dll:0xba0060
    bool GetAttachmentTransform(uint8_t nAttachmentIndex, const void* pBoneTransforms, void* pOutTransform) const; // src: server.dll:0xba00f0
    // guess: names. All transforms at once, each at the index of its slot
    void GetAttachmentTransforms(const matrix3x4_t* pBoneToWorld, const matrix3x4_t* pRootToWorld, matrix3x4_t* pAttachmentToWorld) const; // src: server.dll:0xba0170
};
static_assert(offsetof(CModelAttachmentTable, m_Attachments) == 0x2b0, "m_Attachments");
