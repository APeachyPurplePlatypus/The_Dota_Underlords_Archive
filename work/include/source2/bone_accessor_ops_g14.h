#pragma once
// src: RTTI (.?AVCSpaceAgnosticBoneAccessor@@ in server.dll & client.dll);
//      disasm server.dll:0xb01e60 / client.dll:0xa36e00 (116 B x2, GetBoneTransform);
//      reads frozen source2/space_agnostic_bone_accessor.h read-only.
// Canonical Source 2 CSpaceAgnosticBoneAccessor helper ops header (0 duplicated fields).

#include <stddef.h>
#include <stdint.h>

#include "source2/space_agnostic_bone_accessor.h"

struct BoneTransform32_t {
    float m_vPos[4];
    float m_qRot[4];
};
static_assert(sizeof(BoneTransform32_t) == 0x20, "BoneTransform32_t size");

extern void InvertBoneMatrix3x4(const BoneMatrix3x4* pIn, BoneMatrix3x4* pOut); // src: server.dll:0xb8c8c0
extern void Matrix3x4ToBoneTransform(const BoneMatrix3x4* pMat, BoneTransform32_t* pOut); // src: server.dll:0xb8f8a0

class ISpaceAgnosticBoneGetter {
public:
    virtual void b00() = 0; virtual void b01() = 0; virtual void b02() = 0; virtual void b03() = 0;
    virtual void b04() = 0; virtual void b05() = 0; virtual void b06() = 0; virtual void b07() = 0;
    virtual const BoneMatrix3x4* GetBoneMatrix(BoneMatrix3x4* pScratch, int32_t iBone) = 0; // slot 8 (+0x40)
};

class CSpaceAgnosticBoneAccessorOps : public CSpaceAgnosticBoneAccessor {
public:
    BoneTransform32_t* GetBoneTransform(BoneTransform32_t* pOut, int32_t iBone); // src: server.dll:0xb01e60, client.dll:0xa36e00 (116 B x2)
};
