#pragma once
// src: RTTI (.?AVCSkeletonBoneSetupHelperSequenceSetup@@ in client.dll:0x764d70);
//      disasm client.dll:0x764dd0 (1221 B, 3 chunks), 0x7652a0, 0x765760, 0x60bf60, 0x7184d0.
// Canonical Source 2 CSkeletonBoneSetupOwner / CSkeletonBoneSetupHelperSequenceSetup header.

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "client_wrapped_interpolated_var.h"
#include "entity_handle_parts.h"
#include "game_vector_element_types.h"
#include "mathlib/transform_simd.h"
#include "resource_strong_handle.h"
#include "tier0_memalloc.h"

struct InterpolatedNodeTransform_t {
    CTransform m_LocalTransform;  // +0x00..+0x20
    CTransform m_AbsTransform;    // +0x20..+0x40
    float m_flLocalScale;         // +0x40
    float m_flAbsScale;           // +0x44
    uint64_t m_nReserved48;       // +0x48
    int32_t m_nFlags;             // +0x50
    bool m_bHasAbsTransform;      // +0x54

    InterpolatedNodeTransform_t() : m_nFlags(0) {}
};
static_assert(offsetof(InterpolatedNodeTransform_t, m_AbsTransform) == 0x20, "m_AbsTransform");
static_assert(offsetof(InterpolatedNodeTransform_t, m_nFlags) == 0x50, "m_nFlags");
static_assert(offsetof(InterpolatedNodeTransform_t, m_bHasAbsTransform) == 0x54, "m_bHasAbsTransform");

// src: disasm client.dll:0x60bf60 (Init), 0x76510d..0x76525b (inline ctor/dtor), 0x5f0f20 (3 x 0x1350 stack frame)
struct alignas(16) CBoneToWorldCache {
    matrix3x4a_t* m_pMatrices;             // +0x00
    uint32_t* m_pComputedBits;             // +0x08
    uint16_t m_nNumBones;                  // +0x10
    bool m_bHeapAllocated;                 // +0x12
    matrix3x4a_t m_InlineMatrices[100];    // +0x20..+0x12e0 (16-byte aligned)
    uint8_t m_InlineComputedBits[100];     // +0x12e0..+0x1344 (aligned to 0x1350)

    CBoneToWorldCache() : m_pMatrices(nullptr), m_pComputedBits(nullptr), m_nNumBones(0), m_bHeapAllocated(false) {}
    ~CBoneToWorldCache() {
        if (m_bHeapAllocated) {
            g_pMemAlloc->Free(m_pMatrices);
            g_pMemAlloc->Free(m_pComputedBits);
        }
        m_pMatrices = nullptr;
        m_pComputedBits = nullptr;
        m_nNumBones = 0;
        m_bHeapAllocated = false;
    }

    void Init(int nNumBones); // src: client.dll:0x60bf60
};
static_assert(offsetof(CBoneToWorldCache, m_InlineMatrices) == 0x20, "m_InlineMatrices");
static_assert(offsetof(CBoneToWorldCache, m_InlineComputedBits) == 0x12e0, "m_InlineComputedBits");
static_assert(sizeof(CBoneToWorldCache) == 0x1350, "CBoneToWorldCache size");

struct CSkeletonSeqLayerListA {
    int32_t m_nCount;           // +0x00
    void* m_pMemory;            // +0x08
    int32_t m_nAllocationCount; // +0x10
    int32_t m_nGrowSize;        // +0x14

    CSkeletonSeqLayerListA() : m_nCount(0), m_pMemory(nullptr), m_nAllocationCount(0), m_nGrowSize(0) {}
    void InsertAt(int32_t nIndex, int32_t nSeq, const void* pParams); // src: client.dll:0x780520
};
static_assert(sizeof(CSkeletonSeqLayerListA) == 0x18, "CSkeletonSeqLayerListA size");

struct CSkeletonSeqLayerListB {
    int32_t m_nCount;           // +0x00
    void* m_pMemory;            // +0x08
    int32_t m_nAllocationCount; // +0x10
    int32_t m_nGrowSize;        // +0x14

    CSkeletonSeqLayerListB() : m_nCount(0), m_pMemory(nullptr), m_nAllocationCount(0), m_nGrowSize(0) {}
    void InsertAt(int32_t nIndex, int32_t nMask, const void* pExtra); // src: client.dll:0x780330
};
static_assert(sizeof(CSkeletonSeqLayerListB) == 0x18, "CSkeletonSeqLayerListB size");

extern int GetModelNumBones(void* pModel); // src: client.dll:0xaee520
extern void EvalInterpolatedNodeTransform(void* pInterpState, int32_t nInterpMode, InterpolatedNodeTransform_t* pOut, float flTime, int32_t nArg4, int32_t nArg5); // src: client.dll:0x720430
extern void ComputeChildWorldTransform(CGameSceneNode* pNode, const matrix3x4_t& parentRoot, const CBoneToWorldCache& parentBones, const matrix3x4_t& localMat, matrix3x4_t* pOutRoot); // src: client.dll:0x7187f0

struct CSkeletonBoneSetupOwner {
    ResourceHandle_t m_hModel;             // +0x00
    uint64_t m_nReserved08;                // +0x08
    matrix3x4_t m_matRoot;                 // +0x10..+0x40
    CSkeletonSeqLayerListA m_ListA;        // +0x40..+0x58
    CSkeletonSeqLayerListB m_ListB;        // +0x58..+0x70
    CUtlVector<CTransform> m_vecBonePoses; // +0x70..+0x88
    CUtlVector<uint32_t> m_vecBoneFlags;   // +0x88..+0xa0
    CEntityHandle m_hOwner;                // +0xa0
    int32_t m_nInterpMode;                 // +0xa4
    void* m_pUnkA8;                        // +0xa8
    float m_flUnkB0;                       // +0xb0

    explicit CSkeletonBoneSetupOwner(int32_t nInterpMode)
        : m_ListA(),
          m_ListB(),
          m_vecBonePoses(),
          m_vecBoneFlags(),
          m_hOwner(),
          m_pUnkA8(nullptr),
          m_flUnkB0(0.0f) {
        if (nInterpMode == -1) {
            nInterpMode = (g_InterpContextStack.Count() == 0) ? 0 : g_InterpContextStack.Tail().m_nMode;
        }
        m_nInterpMode = nInterpMode;
        m_hModel = nullptr;
    }
    ~CSkeletonBoneSetupOwner(); // src: client.dll:0x7184d0

    bool HasValidModel() const { return m_hModel && m_hModel->m_nRefCount > 0; }
    void* GetModel() const { return m_hModel ? m_hModel->m_pData : nullptr; }

    void SetupNodeTransform(CGameSceneNode* pNode, float flTime, const InterpolatedNodeTransform_t* pTransform); // src: client.dll:0x764dd0
    void SetupSkeleton(CSkeletonInstance* pSkeleton, float flTime, const InterpolatedNodeTransform_t* pTransform); // src: client.dll:0x7652a0
    void SetupBones(float flTime, uint32_t nBoneMask, CBoneToWorldCache* pOutBones); // src: client.dll:0x765760
};
static_assert(offsetof(CSkeletonBoneSetupOwner, m_matRoot) == 0x10, "m_matRoot");
static_assert(offsetof(CSkeletonBoneSetupOwner, m_ListA) == 0x40, "m_ListA");
static_assert(offsetof(CSkeletonBoneSetupOwner, m_ListB) == 0x58, "m_ListB");
static_assert(offsetof(CSkeletonBoneSetupOwner, m_hOwner) == 0xa0, "m_hOwner");
static_assert(offsetof(CSkeletonBoneSetupOwner, m_flUnkB0) == 0xb0, "m_flUnkB0");

class CSkeletonBoneSetupHelperSequenceSetup {
public:
    virtual ~CSkeletonBoneSetupHelperSequenceSetup() {}
    CSkeletonBoneSetupOwner* m_pOwner; // +0x08

    void AddSequence(int32_t nUnused, int32_t nSeq, const void* pParams, int32_t nMask, const void* pExtra); // src: client.dll:0x764d70
};
static_assert(offsetof(CSkeletonBoneSetupHelperSequenceSetup, m_pOwner) == 0x08, "m_pOwner");
