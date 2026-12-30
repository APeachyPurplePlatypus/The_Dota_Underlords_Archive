#pragma once
// src: RTTI (.?AVC_ServerRagdoll@@, .?AVC_ServerRagdollAttached@@, .?AVC_BaseAnimating@@ in client.dll)
//      schema (work/schemas/client.dll.json C_ServerRagdoll sizeof 2320, 8 fields)
//      str "eyes" @ 0xe6a760
// Canonical Source 2 C_ServerRagdoll header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

class ISchemaSystemTypeScope;
struct KeyValues3;

extern void ServerRagdoll_BaseAnimatingSetModel(C_BaseAnimating* pEnt, WearableModelArg_t a, WearableModelArg_t b); // src: client.dll:0x5e6cf0
extern int32_t ServerRagdoll_GetModelFlexCount(void* pModel);                                                       // src: client.dll:0xaee530
extern void ServerRagdoll_BaseOnPostDataChanged(C_BaseModelEntity* pEnt, uint32_t nUpdateType);                     // src: client.dll:0x5ff350
extern uint32_t ServerRagdoll_GetModelFlags(void* pModel);                                                          // src: client.dll:0xaef220
extern const KeyValues3* ServerRagdoll_GetModelKeyValues(void* pModel);                                             // src: client.dll:0x8db6c0

class C_ServerRagdoll : public C_BaseAnimating, public IBoneTransformOverride {
public:
    C_ServerRagdoll(); // src: client.dll:0x892230 (out of line; called by ops 2 and 4 of the schema class ops)
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    int OnBoneTransformOverride(CSkeletonInstance* pSkeleton, int nBoneIndex, const matrix3x4_t& matBoneToWorld,
                                void* pTransform, bool* pbFlag, const matrix3x4_t* pParentToWorld, matrix3x4_t& matOut) override; // src: client.dll:0x892d90

    CUtlVectorRaw m_ragPos;                          // +0x08a0 (2208)
    CUtlVectorRaw m_ragAngles;                       // +0x08b8 (2232)
    float m_flBlendWeight;                           // +0x08d0 (2256)
    CBaseHandle m_hRagdollSource;                    // +0x08d4 (2260)
    int32_t m_iEyeAttachment;                        // +0x08d8 (2264)
    float m_flBlendWeightCurrent;                    // +0x08dc (2268)
    CUtlVectorRaw m_parentPhysicsBoneIndices;        // +0x08e0 (2272)
    CUtlVectorRaw m_worldSpaceBoneComputationOrder;  // +0x08f8 (2296)

    void BuildRagdollBoneOrder(); // src: client.dll:0x892780

    void GetRenderBounds(Vector& mins, Vector& maxs) override; // slot 195, client.dll:0x892c20 (public SDK name)
    void OnPostDataChanged(uint32_t nUpdateType);              // slot 9 (+0x48), client.dll:0x8929c0
    void OnNewModel(WearableModelArg_t a, WearableModelArg_t b); // src: client.dll:0x892960
    void SetupWeights(const void* pBoneToWorld, int32_t nFlexWeightCount, float* pFlexWeights, float* pFlexDelayedWeights); // src: client.dll:0x892bc0
};
static_assert(offsetof(C_ServerRagdoll, m_ragPos) == 0x8a0, "C_ServerRagdoll::m_ragPos");
static_assert(offsetof(C_ServerRagdoll, m_iEyeAttachment) == 0x8d8, "C_ServerRagdoll::m_iEyeAttachment");
static_assert(offsetof(C_ServerRagdoll, m_parentPhysicsBoneIndices) == 0x8e0, "C_ServerRagdoll::m_parentPhysicsBoneIndices");
static_assert(offsetof(C_ServerRagdoll, m_worldSpaceBoneComputationOrder) == 0x8f8, "C_ServerRagdoll::m_worldSpaceBoneComputationOrder");
static_assert(sizeof(C_ServerRagdoll) == 2320, "C_ServerRagdoll size");

class C_ServerRagdollAttached : public C_ServerRagdoll {
public:
    int OnBoneTransformOverride(CSkeletonInstance* pSkeleton, int nBoneIndex, const matrix3x4_t& matBoneToWorld,
                                void* pTransform, bool* pbFlag, const matrix3x4_t* pParentToWorld, matrix3x4_t& matOut) override; // src: client.dll:0x893750

    uint32_t m_boneIndexAttached;          // +0x0910
    uint32_t m_ragdollAttachedObjectIndex; // +0x0914
    Vector m_attachmentPointBoneSpace;     // +0x0918
    Vector m_attachmentPointRagdollSpace;  // +0x0924
    Vector m_vecOffset;                    // +0x0930
    float m_parentTime;                    // +0x093c
    bool m_bHasParent;                     // +0x0940
};
static_assert(offsetof(C_ServerRagdollAttached, m_vecOffset) == 0x930, "C_ServerRagdollAttached::m_vecOffset");
static_assert(offsetof(C_ServerRagdollAttached, m_parentTime) == 0x93c, "C_ServerRagdollAttached::m_parentTime");
static_assert(offsetof(C_ServerRagdollAttached, m_bHasParent) == 0x940, "C_ServerRagdollAttached::m_bHasParent");
static_assert(sizeof(C_ServerRagdollAttached) == 0x948, "C_ServerRagdollAttached size");
