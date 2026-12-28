// Reconstructed Source 2 Translation Unit: CIKTargetInterpData (CopyFrom, Lerp, operator==, variant vector growth).
// src: client.dll:0xc246b0 (CUtlVector<CIKBlendVariant>::InsertMultipleBefore, 346 B),
//      client.dll:0xc251b0 (CIKTargetInterpData::operator==, 582 B),
//      client.dll:0xc25400 (CIKTargetInterpData::CopyFrom, 437 B),
//      client.dll:0xc255c0 (CIKTargetInterpData::Lerp, 947 B).
// Canonical recipe: area=tier1 (14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS

#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/client_ik_interp_state.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/tier1/convar.h"

extern ConVar ik_locks_acquire_threshold; // src: client.dll:0x112e040, init at 0x739a0 ("ik_locks_acquire_threshold", "0.9")

// src: client.dll:0x249570 (recorded as AlmostEqualFloat)
bool AlmostEqualFloat(float a, float b, float flEpsilon);

// src: client.dll:0x259880 (out-of-line vector tolerance comparison)
bool VectorsAreEqual(const Vector& a, const Vector& b, float flTolerance);

// guess: name. src: client.dll:0xadfc30 (CTransform position/orientation tolerance comparison)
bool TransformsAreEqual(const CTransform& a, const CTransform& b, float flPosTol, float flRotTol);

// guess: name. src: client.dll:0xc2580e / 0xc25825 callee (CTransform linear/slerp interpolation)
void CTransform_Lerp(const CTransform* pA, const CTransform* pB, float flFrac, CTransform* pOut);

// src: public/mathlib/mathlib.h
template <class T>
inline T Lerp(float flPercent, const T& A, const T& B) {
    return A + (B - A) * flPercent;
}

void CIKTargetInterpData::CopyFrom(const CIKTargetInterpData& other) {
    m_flWeight0 = other.m_flWeight0;
    m_flWeight1 = other.m_flWeight1;
    m_flWeight2 = other.m_flWeight2;
    m_flBlendParam0 = other.m_flBlendParam0;
    m_flBlendParam1 = other.m_flBlendParam1;
    m_flLockFraction = other.m_flLockFraction;
    m_flEndParam0 = other.m_flEndParam0;
    m_flEndParam1 = other.m_flEndParam1;
    m_flActiveWeight = other.m_flActiveWeight;
    m_vOffset0 = other.m_vOffset0;
    m_vOffset1 = other.m_vOffset1;
    m_vOffset2 = other.m_vOffset2;
    m_RootTransform = other.m_RootTransform;
    m_LocalTargetTransform = other.m_LocalTargetTransform;
    m_bActive = other.m_bActive;
    m_Variants = other.m_Variants;
    m_WorldTargetTransform = other.m_WorldTargetTransform;
    m_nBoneIndex = other.m_nBoneIndex;
}

bool CIKTargetInterpData::operator==(const CIKTargetInterpData& other) const {
    const float flTol = 0.01f;
    if (!AlmostEqualFloat(m_flWeight0, other.m_flWeight0, flTol))
        return false;
    if (!AlmostEqualFloat(m_flWeight1, other.m_flWeight1, flTol))
        return false;
    if (!AlmostEqualFloat(m_flWeight2, other.m_flWeight2, flTol))
        return false;
    if (!AlmostEqualFloat(m_flBlendParam0, other.m_flBlendParam0, flTol))
        return false;
    if (!AlmostEqualFloat(m_flBlendParam1, other.m_flBlendParam1, flTol))
        return false;
    if (!AlmostEqualFloat(m_flLockFraction, other.m_flLockFraction, flTol))
        return false;
    if (!AlmostEqualFloat(m_flEndParam0, other.m_flEndParam0, flTol))
        return false;
    if (!AlmostEqualFloat(m_flEndParam1, other.m_flEndParam1, flTol))
        return false;
    if (!AlmostEqualFloat(m_flActiveWeight, other.m_flActiveWeight, flTol))
        return false;
    if (!VectorsAreEqual(m_vOffset0, other.m_vOffset0, flTol))
        return false;
    if (!VectorsAreEqual(m_vOffset1, other.m_vOffset1, flTol))
        return false;
    if (!VectorsAreEqual(m_vOffset2, other.m_vOffset2, flTol))
        return false;
    if (!TransformsAreEqual(m_RootTransform, other.m_RootTransform, flTol, 0.1f))
        return false;
    if (!TransformsAreEqual(m_LocalTargetTransform, other.m_LocalTargetTransform, flTol, 0.1f))
        return false;
    if (!TransformsAreEqual(m_WorldTargetTransform, other.m_WorldTargetTransform, flTol, 0.1f))
        return false;
    if (m_bActive != other.m_bActive)
        return false;
    if (m_nBoneIndex != other.m_nBoneIndex)
        return false;
    if (m_Variants.Count() != other.m_Variants.Count())
        return false;
    for (int i = 0; i < m_Variants.Count(); ++i) {
        if (!(m_Variants[i] == other.m_Variants[i]))
            return false;
    }
    return true;
}

void CIKTargetInterpData::Lerp(CIKTargetInterpData* pOut, const CIKTargetInterpData* pA, const CIKTargetInterpData* pB, float flFrac) {
    pOut->m_flWeight0 = ::Lerp(flFrac, pA->m_flWeight0, pB->m_flWeight0);
    pOut->m_flWeight1 = ::Lerp(flFrac, pA->m_flWeight1, pB->m_flWeight1);
    pOut->m_flWeight2 = ::Lerp(flFrac, pA->m_flWeight2, pB->m_flWeight2);
    pOut->m_flBlendParam0 = ::Lerp(flFrac, pA->m_flBlendParam0, pB->m_flBlendParam0);
    pOut->m_flBlendParam1 = ::Lerp(flFrac, pA->m_flBlendParam1, pB->m_flBlendParam1);
    pOut->m_flLockFraction = ::Lerp(flFrac, pA->m_flLockFraction, pB->m_flLockFraction);
    pOut->m_flEndParam0 = ::Lerp(flFrac, pA->m_flEndParam0, pB->m_flEndParam0);
    pOut->m_flEndParam1 = ::Lerp(flFrac, pA->m_flEndParam1, pB->m_flEndParam1);
    pOut->m_flActiveWeight = ::Lerp(flFrac, pA->m_flActiveWeight, pB->m_flActiveWeight);
    pOut->m_vOffset0 = ::Lerp(flFrac, pA->m_vOffset0, pB->m_vOffset0);
    pOut->m_vOffset1 = ::Lerp(flFrac, pA->m_vOffset1, pB->m_vOffset1);
    pOut->m_vOffset2 = ::Lerp(flFrac, pA->m_vOffset2, pB->m_vOffset2);
    CTransform_Lerp(&pA->m_RootTransform, &pB->m_RootTransform, flFrac, &pOut->m_RootTransform);
    CTransform_Lerp(&pA->m_LocalTargetTransform, &pB->m_LocalTargetTransform, flFrac, &pOut->m_LocalTargetTransform);
    float flTimeFrac = (ik_locks_acquire_threshold.GetFloat() - pA->m_flLockFraction) / (pB->m_flLockFraction - pA->m_flLockFraction);
    if (flTimeFrac < 0.0f) {
        flTimeFrac = 0.0f;
    } else if (flTimeFrac > 1.0f) {
        flTimeFrac = 1.0f;
    }
    pOut->m_nBoneIndex = (flTimeFrac > 0.5f) ? pB->m_nBoneIndex : pA->m_nBoneIndex;
    pOut->m_WorldTargetTransform = pB->m_WorldTargetTransform;
    pOut->m_bActive = (flFrac >= 0.5f) ? pB->m_bActive : pA->m_bActive;
    int nCount = (pA->m_Variants.Count() < pB->m_Variants.Count()) ? pA->m_Variants.Count() : pB->m_Variants.Count();
    pOut->m_Variants.SetCountNonDestructively(nCount);
    for (int i = 0; i < nCount; ++i) {
        CIKBlendVariant::Lerp(&pOut->m_Variants[i], &pA->m_Variants[i], &pB->m_Variants[i], flFrac);
    }
}
