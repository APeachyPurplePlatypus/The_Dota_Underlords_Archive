#pragma once
// The bone data of a model resource. src: server.dll:0xb9d990, 0xb9db10 (readers), 0xb9f580 (model + 0x128).
#include <stddef.h>

#include "mathlib/transform_simd.h"
#include "mathlib_types.h"
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

// src: public Source 2 model schema, ModelSkeletonData_t (names and order of the six vectors from +0x30 on);
//      server.dll:0xb9ded0 (16-bit parent indices at +0x48)
struct ModelSkeletonData_t {
    uint64_t m_Unreferenced00[6];                  // +0x00 not reached by the code here
    CUtlVector<CUtlString> m_boneName;             // +0x30
    CUtlVector<int16_t> m_nParent;                 // +0x48 one per bone: its count is the number of bones
    CUtlVector<float> m_boneSphere;                // +0x60
    CUtlVector<uint32_t> m_nFlag;                  // +0x78
    CUtlVector<Vector> m_bonePosParent;            // +0x90
    CUtlVector<Quaternion> m_boneRotParent;        // +0xa8

    int GetNumBones() const { return m_nParent.Count(); }
    int GetParent(int nBone) const { return nBone >= 0 && nBone < m_nParent.Count() ? m_nParent[nBone] : -1; } // guess: name
    int NumBones() const; // server.dll:0xb9f600, the same number out of line. guess: name

    // guess: names. The parent-relative pose of the first bones, as stored and with scaled positions.
    void GetBindPose(int nBones, CTransform* pTransforms) const;                      // server.dll:0xb9d990
    void GetScaledBindPose(float flScale, int nBones, CTransform* pTransforms) const; // server.dll:0xb9db10
    // guess: name. The same pose as matrices in the space of a base transform
    void GetBindPoseMatrices(const matrix3x4_t& matBase, int nBones, matrix3x4_t* pBoneToWorld) const; // server.dll:0xb9ded0
};
static_assert(offsetof(ModelSkeletonData_t, m_nParent) == 0x48, "ModelSkeletonData_t::m_nParent");
static_assert(offsetof(ModelSkeletonData_t, m_bonePosParent) == 0x90, "ModelSkeletonData_t::m_bonePosParent");
static_assert(offsetof(ModelSkeletonData_t, m_boneRotParent) == 0xa8, "ModelSkeletonData_t::m_boneRotParent");
