// src: RTTI (.?AVCTransformRotate3D@panorama@@, .?AVCTransform3D@panorama@@ in client.dll;
//      imp:tier0.dll!g_pMemAlloc)
// Reconstructed Source 2 panorama::CTransformRotate3D methods (4 RVAs in client.dll):
//   Equals (0x12e700, 65 B), Clone (0x12e620, 73 B),
//   ApplyToMatrix (0x12e5d0, 74 B), Is2DTransform (0x12e670, 76 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/tier0_memalloc.h"

namespace panorama {

struct TransformQuat_t {
    float x, y, z, w;
};
static_assert(sizeof(TransformQuat_t) == 0x10, "TransformQuat_t size");

struct TransformAngles_t {
    float x, y, z;
};
static_assert(sizeof(TransformAngles_t) == 0x0c, "TransformAngles_t size");

struct TransformRow4_t {
    float v[4];
};
static_assert(sizeof(TransformRow4_t) == 0x10, "TransformRow4_t size");

struct TransformMatrix3x4_t {
    TransformRow4_t r[3];
};
static_assert(sizeof(TransformMatrix3x4_t) == 0x30, "TransformMatrix3x4_t size");

struct TransformVMatrix_t {
    TransformRow4_t r[4];
};
static_assert(sizeof(TransformVMatrix_t) == 0x40, "TransformVMatrix_t size");

struct CTransformMathHelpers {
    static void QuaternionMatrix(const TransformQuat_t& q, TransformMatrix3x4_t& mat); // src: client.dll:0xadb7b0
    static void QuaternionAngles(const TransformQuat_t& q, TransformAngles_t& ang);    // src: client.dll:0xadafe0
    static bool QuatEquals(const TransformQuat_t& a, const TransformQuat_t& b);        // src: client.dll:0x12e6c0
};

class CTransform3D {
public:
    virtual ~CTransform3D() = default;
    virtual bool IsIdentity() const; // slot 1 (+0x08)
};

class CTransformRotate3D : public CTransform3D {
public:
    static void* operator new(size_t nSize) {
        return g_pMemAlloc->Alloc(nSize);
    }

    TransformQuat_t m_qRotation; // +0x08

    bool Equals(const CTransformRotate3D* pOther) const;
    CTransformRotate3D* Clone() const;
    TransformVMatrix_t ApplyToMatrix() const;
    bool Is2DTransform() const;
};
static_assert(sizeof(CTransformRotate3D) == 0x18, "CTransformRotate3D size");

// client.dll:0x12e700 (65 B)
bool CTransformRotate3D::Equals(const CTransformRotate3D* pOther) const {
    if (pOther->IsIdentity()) {
        return false;
    }
    return CTransformMathHelpers::QuatEquals(m_qRotation, pOther->m_qRotation);
}

// client.dll:0x12e620 (73 B)
CTransformRotate3D* CTransformRotate3D::Clone() const {
    CTransformRotate3D* pCopy = new CTransformRotate3D;
    pCopy->m_qRotation = m_qRotation;
    return pCopy;
}

// client.dll:0x12e5d0 (74 B)
TransformVMatrix_t CTransformRotate3D::ApplyToMatrix() const {
    TransformMatrix3x4_t mat;
    CTransformMathHelpers::QuaternionMatrix(m_qRotation, mat);
    TransformVMatrix_t out;
    out.r[0] = mat.r[0];
    out.r[1] = mat.r[1];
    out.r[2] = mat.r[2];
    out.r[3].v[0] = 0.0f;
    out.r[3].v[1] = 0.0f;
    out.r[3].v[2] = 0.0f;
    out.r[3].v[3] = 1.0f;
    return out;
}

// client.dll:0x12e670 (76 B)
bool CTransformRotate3D::Is2DTransform() const {
    TransformAngles_t ang;
    CTransformMathHelpers::QuaternionAngles(m_qRotation, ang);
    if (fabsf(ang.x) > 0.001f || fabsf(ang.z) > 0.001f) {
        return false;
    }
    return true;
}

} // namespace panorama
