#pragma once
// Canonical Source 2 header: client IK interpolation state and target data.
// src: client.dll:0xc23fa0 (CIKInterpolationState ctor), 0xc241c0 (dtor), 0xc24030..0xc25960
//      (CIKInterpolationState, CIKTargetInterpData, CIKBlendVariant);
//      RTTI .?AV?$CInterpolatedVarProceduralUsingOwnerLerp@VCIKInterpolationState@@VCSkeletonInstance@@@@.

#include <stddef.h>
#include <stdint.h>

#include "source2/mathlib_types.h"
#include "source2/mathlib/transform_simd.h"
#include "source2/tier1/utlvector.h"

// guess: name. 1D/3D spring state template embedded in CIKBlendVariant.
// src: ctors client.dll:0xae41b0 (float, 0x18 B: zeroes +0x00..+0x0b, sets bool +0x10=1, float +0x14=rate)
//      and client.dll:0xc651f0 (Vector, 0x38 B: inits 3 Vectors +0x00..+0x23, sets bool +0x30=1, float +0x34=rate);
//      operator= client.dll:0xc24fd0 (copies +0x18..+0x47 dwords and byte +0x48);
//      comparisons client.dll:0xae41d0 and 0xc65240.
template <typename T>
struct CIKSpringData {
    T m_Start;       // +0x00
    T m_Target;      // +0x04 / +0x0c
    T m_Velocity;    // +0x08 / +0x18
    T m_MaxSpeed;    // +0x0c / +0x24
    bool m_bActive;  // +0x10 / +0x30 (set to true in ctors 0xae41c0 / 0xc65239)
    float m_flRate;  // +0x14 / +0x34 (set from rate param in ctors, overwritten from ConVars in 0xc259b8 / 0xc259c8)
};
static_assert(sizeof(CIKSpringData<float>) == 0x18, "CIKSpringData<float> size");
static_assert(sizeof(CIKSpringData<Vector>) == 0x38, "CIKSpringData<Vector> size");

// guess: name. Tagged 0x58-byte IK target blend entry stored in CIKTargetInterpData::m_Variants.
// src: client.dll:0xc25980 (payload ctor), 0xc24fd0 (operator=), 0xc25080 (operator==), 0xc250b0 (Lerp), 0xc259e0 (payload compare).
struct CIKBlendVariant {
    CIKSpringData<float> m_ScalarSpring;  // +0x00 (0x18 B; src: 0xae41b0, 0xae41d0)
    CIKSpringData<Vector> m_VectorSpring; // +0x18 (0x38 B; src: 0xc651f0, 0xc65240)
    float m_flWeight;                     // +0x50 (init -1.0f at 0xc259a7; AlmostEqualFloat at 0xc25a17; guess: name)
    int32_t m_nType;                      // +0x54 (variant tag tested against 1 at 0xc25096; guess: name)

    CIKBlendVariant();
    ~CIKBlendVariant();
    CIKBlendVariant& operator=(const CIKBlendVariant& other);
    bool operator==(const CIKBlendVariant& other) const;
    static void Lerp(CIKBlendVariant* pOut, const CIKBlendVariant* pA, const CIKBlendVariant* pB, float flFrac);
};
static_assert(sizeof(CIKBlendVariant) == 0x58, "CIKBlendVariant size");
static_assert(offsetof(CIKBlendVariant, m_flWeight) == 0x50, "CIKBlendVariant::m_flWeight");
static_assert(offsetof(CIKBlendVariant, m_nType) == 0x54, "CIKBlendVariant::m_nType");

// guess: name. Per-target IK interpolation state entry (0xe0 bytes, 16-byte aligned for CTransform members).
// src: client.dll:0xc251b0 (operator==), 0xc25400 (CopyFrom), 0xc255c0 (Lerp).
struct alignas(16) CIKTargetInterpData {
    int32_t m_nBoneIndex;                    // +0x00 (guess: name)
    CTransform m_LocalTargetTransform;       // +0x10 (guess: name)
    CTransform m_WorldTargetTransform;       // +0x30 (guess: name)
    float m_flLockFraction;                  // +0x50 (compared vs ik_locks_acquire_threshold; guess: name)
    float m_flWeight0;                       // +0x54 (guess: name)
    float m_flWeight1;                       // +0x58 (guess: name)
    float m_flWeight2;                       // +0x5c (guess: name)
    Vector m_vOffset0;                       // +0x60 (guess: name)
    Vector m_vOffset1;                       // +0x6c (guess: name)
    Vector m_vOffset2;                       // +0x78 (guess: name)
    float m_flBlendParam0;                   // +0x84 (guess: name)
    float m_flBlendParam1;                   // +0x88 (guess: name)
    CTransform m_RootTransform;              // +0x90 (guess: name)
    bool m_bActive;                          // +0xb0 (guess: name)
    float m_flActiveWeight;                  // +0xb4 (guess: name)
    CUtlVector<CIKBlendVariant> m_Variants;  // +0xb8 (guess: name)
    float m_flEndParam0;                     // +0xd0 (guess: name)
    float m_flEndParam1;                     // +0xd4 (guess: name)

    CIKTargetInterpData();
    void CopyFrom(const CIKTargetInterpData& other);
    bool operator==(const CIKTargetInterpData& other) const;
    static void Lerp(CIKTargetInterpData* pOut, const CIKTargetInterpData* pA, const CIKTargetInterpData* pB, float flFrac);
};
static_assert(sizeof(CIKTargetInterpData) == 0xe0, "CIKTargetInterpData size");
static_assert(offsetof(CIKTargetInterpData, m_LocalTargetTransform) == 0x10, "CIKTargetInterpData::m_LocalTargetTransform");
static_assert(offsetof(CIKTargetInterpData, m_RootTransform) == 0x90, "CIKTargetInterpData::m_RootTransform");
static_assert(offsetof(CIKTargetInterpData, m_Variants) == 0xb8, "CIKTargetInterpData::m_Variants");

// Root IK interpolation state snapshot holding motion vectors and optional target list (0x58 B).
// src: client.dll:0xc23fa0 (ctor), 0xc241c0 (dtor), 0xc24250 (CopyFrom), 0xc24810 (operator==), 0x77a550.
struct CIKInterpolationState {
    CIKInterpolationState();   // src: client.dll:0xc23fa0
    ~CIKInterpolationState();  // src: client.dll:0xc241c0

    Vector m_vPosition;                               // +0x00 (guess: name)
    Vector m_vVelocity;                               // +0x0c (guess: name)
    Vector m_vFacing;                                 // +0x18 (guess: name)
    Vector m_vUp;                                     // +0x24 (guess: name)
    Vector m_vAngularVelocity;                        // +0x30 (guess: name)
    bool m_bValid;                                    // +0x3c (guess: name)
    float m_flTimestamp;                              // +0x40 (guess: name)
    int32_t m_nSequence;                              // +0x44 (guess: name)
    float m_flCycle;                                  // +0x48 (guess: name)
    CUtlVector<CIKTargetInterpData>* m_pTargets;      // +0x50 (guess: name)

    CIKInterpolationState& operator=(const CIKInterpolationState& src); // src: client.dll:0xc24220
    void CopyFrom(const CIKInterpolationState& other);
    bool operator==(const CIKInterpolationState& other) const;
};
static_assert(sizeof(CIKInterpolationState) == 0x58, "CIKInterpolationState size");
static_assert(offsetof(CIKInterpolationState, m_pTargets) == 0x50, "CIKInterpolationState::m_pTargets");
