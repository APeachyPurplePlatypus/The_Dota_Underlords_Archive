#pragma once
// src: RTTI (.?AVCSpaceAgnosticBoneAccessor@@ in server.dll & client.dll);
//      disasm server.dll:0xb022d0 & client.dll:0xa37190 (155 B, 33 insns, 2-DLL twin).
// Canonical Source 2 CSpaceAgnosticBoneAccessor header.

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "tier1/utlvector.h"

struct BoneMatrix3x4 {
    float m[3][4];
};
static_assert(sizeof(BoneMatrix3x4) == 0x30, "BoneMatrix3x4 size");

struct alignas(16) BoneMatrix3x4a : public BoneMatrix3x4 {
    BoneMatrix3x4a& operator=(const BoneMatrix3x4& src) {
        memcpy(m, src.m, sizeof(m));
        return *this;
    }
};
static_assert(sizeof(BoneMatrix3x4a) == 0x30, "BoneMatrix3x4a size");

struct CBoneTransformInput {
    uint8_t m_OpaqueHead[0x10]; // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque input prefix before transform (+0x10)
    uint8_t m_Xform[0x20];      // +0x10..+0x30 // RULE-EXCEPTION: filler-member, opaque CTransform storage passed to TransformToMatrix3x4 (+0x10)
};
static_assert(offsetof(CBoneTransformInput, m_Xform) == 0x10, "CBoneTransformInput::m_Xform offset");

extern const BoneMatrix3x4* TransformToMatrix3x4(const void* pXform, BoneMatrix3x4* pOut); // src: server.dll:0xb8fe30
extern void ConcatBoneTransforms(const BoneMatrix3x4* pIn1, const BoneMatrix3x4* pIn2, BoneMatrix3x4* pOut); // src: server.dll:0xb8ad30

struct BoneTransform32_t;
class CStudioModelData;

extern int StudioModelGetBoneParent(const CStudioModelData* pModel, int iBone); // src: guess - server.dll:0xba02a0
extern void BoneTransformToMatrix3x4(const BoneTransform32_t& transform, BoneMatrix3x4& out); // src: guess - server.dll:0xb8fac0

// One bit per bone in 32-bit words. src: public SDK bitvec.h (GetBitForBitnum); guess: the names of the other two
inline int GetBitForBitnum(int bitNum) { return 1 << (bitNum & 31); }
inline bool IsBoneBitSet(const uint32_t* pBits, int32_t iBone) {
    return (pBits[static_cast<size_t>(iBone) >> 5] & GetBitForBitnum(iBone)) != 0;
}
inline void SetBoneBit(uint32_t* pBits, int32_t iBone) {
    pBits[static_cast<size_t>(iBone) >> 5] |= GetBitForBitnum(iBone);
}

// src: guess - paired caches initialized by server.dll:0xb01ab0.
template<typename T>
struct BonePoseCache {
    T* m_pBones;
    uint32_t* m_pValid;
    uint16_t m_nBones;
    bool m_bOwnsStorage;

    BonePoseCache() : m_pBones(nullptr), m_pValid(nullptr), m_nBones(0), m_bOwnsStorage(false) {}
    BonePoseCache(const BonePoseCache& other)
        : m_pBones(other.m_pBones), m_pValid(other.m_pValid), m_nBones(other.m_nBones), m_bOwnsStorage(false) {}

    // guess: name
    bool IsValid(int32_t iBone) const {
        if (static_cast<uint32_t>(iBone) < m_nBones && m_pValid && IsBoneBitSet(m_pValid, iBone))
            return true;
        return false;
    }
    // src: server.dll:0x78fb30, client.dll:0x776c80 (signed bounds check + bit test); guess: name
    int HasBone(int32_t iBone) const {
        if (iBone >= 0 && iBone < m_nBones && m_pValid && (m_pValid[iBone >> 5] & (1 << (iBone & 31))))
            return 1;
        return 0;
    }
    void Set(int32_t iBone, const T& val) {
        m_pBones[iBone] = val;
        m_pValid[iBone >> 5] |= (1 << (iBone & 31));
    }
    // src: server.dll:0xb01ab0, client.dll:0xa36a50; guess: name
    void SetExternalStorage(uint16_t nBones, T* pBones, uint32_t* pValid) {
        if (m_bOwnsStorage) {
            free(m_pBones);
            free(m_pValid);
        }
        m_pBones = pBones;
        m_pValid = pValid;
        m_nBones = nBones;
        m_bOwnsStorage = false;
    }
};
static_assert(sizeof(BonePoseCache<BoneTransform32_t>) == 0x18, "bone cache size");

// src: guess - separate base interface keeps the first cache at +8 under MSVC.
class IBonePoseAccessor {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0;
    virtual void SetLocalBoneTransform(int32_t iBone, const BoneTransform32_t& transform) = 0; // slot 3 (+0x18)
    virtual BoneTransform32_t GetLocalBoneTransform(int32_t iBone) = 0;                        // slot 4 (+0x20)
    virtual void v05() = 0; virtual void v06() = 0;
    virtual void SetBoneMatrixA(int32_t iBone, const BoneMatrix3x4a& mat) = 0; // slot 7 (+0x38)
    virtual BoneMatrix3x4a GetBoneMatrix(int32_t iBone) = 0;                   // slot 8 (+0x40): server.dll:0xb01f20 guess: name
};

class CStudioModelData;

class CSpaceAgnosticBoneAccessor : public IBonePoseAccessor {
public:
    CSpaceAgnosticBoneAccessor(
        const BoneMatrix3x4a& rootToWorld,
        const CStudioModelData* pModel,
        const uint32_t* pWantedBones,
        const BonePoseCache<BoneTransform32_t>& outputTransforms,
        const BonePoseCache<BoneMatrix3x4a>& outputMatrices,
        float flScale);
    void SetLocalBoneTransform(int32_t iBone, const BoneTransform32_t& transform) override; // slot 3 (+0x18): server.dll:0xb02370, client.dll:0xa37230
    BoneMatrix3x4a GetBoneMatrix(int32_t iBone) override; // slot 8 (+0x40): server.dll:0xb01f20, client.dll:0xa36ec0
    void InvalidateBoneMatrices(int32_t iBone); // src: guess - server.dll:0xb020c0 clears bone and descendant bits

    BonePoseCache<BoneMatrix3x4a> m_Matrices;
    BonePoseCache<BoneTransform32_t> m_LocalTransforms;
    BoneMatrix3x4a m_RootToWorld; // +0x40..+0x70
    // The rest: constructor server.dll:0xb01ab0. guess: names
    const CStudioModelData* m_pModel;                // +0x70
    const uint32_t* m_pWantedBones;                  // +0x78 one bit per bone
    CUtlVectorFixedGrowable<uint32_t, 32> m_BoneBitsA; // +0x80 one word per 32 bones; use not known
    CUtlVectorFixedGrowable<uint32_t, 32> m_BoneBitsB; // +0x118
    BonePoseCache<BoneMatrix3x4a> m_OutputMatrices;     // +0x1b0
    BonePoseCache<BoneTransform32_t> m_OutputTransforms; // +0x1c8
    float m_flScale;                                 // +0x1e0

    void ComputeWantedBoneMatrices(); // src: server.dll:0xb01d90 guess: name

    void SetBoneTransform(int32_t iBone, const CBoneTransformInput* pArg); // src: server.dll:0xb022d0, client.dll:0xa37190
};
static_assert(offsetof(CSpaceAgnosticBoneAccessor, m_RootToWorld) == 0x40, "CSpaceAgnosticBoneAccessor::m_RootToWorld offset");
static_assert(offsetof(CSpaceAgnosticBoneAccessor, m_LocalTransforms) == 0x20, "local transform cache offset");
static_assert(offsetof(CSpaceAgnosticBoneAccessor, m_OutputMatrices) == 0x1b0, "output matrices offset");
static_assert(offsetof(CSpaceAgnosticBoneAccessor, m_OutputTransforms) == 0x1c8, "output transforms offset");
static_assert(sizeof(CSpaceAgnosticBoneAccessor) == 0x1f0, "CSpaceAgnosticBoneAccessor size"); // server.dll:0xb01ce9
