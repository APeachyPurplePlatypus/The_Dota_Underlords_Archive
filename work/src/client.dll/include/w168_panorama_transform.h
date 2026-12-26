#pragma once
// src: RTTI (.?AVCTransform3D@panorama@@ vtable client.dll:0xcc3170, .?AVCTransformTranslate3D@panorama@@ 0xcc31f0,
//      .?AVCTransformRotate3D@panorama@@ 0xcc31b0, .?AVCTransformScale3D@panorama@@ 0xcc3230).
// Slot 1 of each vtable returns the transform kind in al (client.dll:0x74440 -> 0 rotate, 0x74430 -> 1 translate,
// 0xb3d260 -> 2 scale). Layouts from the transform -> text helper (client.dll:0xb33490): translate holds three
// lengths at +0x08/+0x10/+0x18, rotate a quaternion at +0x08, scale three floats at +0x08/+0x0c/+0x10.
// Own declarations: the frozen panorama_style_p16.h / panorama_style_helpers_p20.h carry placeholder virtuals and
// must not be included together with this header.

#include "w162_panorama_border.h"
#include "w168_style_format.h"

// src: public/mathlib (struct spelling as in the matched QuaternionAngles, client.dll:0xadafe0)
struct Quaternion {
    float x, y, z, w;
};
class QAngle {
public:
    float x, y, z;
};
void AngleQuaternion(const QAngle& angles, Quaternion& outQuat); // src: client.dll:0xad58f0
void QuaternionAngles(const Quaternion& q, QAngle& angles); // src: client.dll:0xadafe0

namespace panorama {

enum ETransform3DType : uint8_t { // guess: names; values from the slot 1 bodies
    k_ETransform3DRotate = 0,
    k_ETransform3DTranslate = 1,
    k_ETransform3DScale = 2,
};

class CTransform3D {
public:
    virtual ~CTransform3D() {}
    virtual ETransform3DType GetType() const = 0; // slot 1
};

class CTransformTranslate3D : public CTransform3D {
public:
    CStyleLength GetX() const { return m_x; } // guess: by-value getters (the text helper copies each length first)
    CStyleLength GetY() const { return m_y; }
    CStyleLength GetZ() const { return m_z; }

    CStyleLength m_x; // +0x08
    CStyleLength m_y; // +0x10
    CStyleLength m_z; // +0x18
};
static_assert(offsetof(CTransformTranslate3D, m_x) == 0x08, "CTransformTranslate3D::m_x");
static_assert(offsetof(CTransformTranslate3D, m_z) == 0x18, "CTransformTranslate3D::m_z");

class CTransformRotate3D : public CTransform3D {
public:
    CTransformRotate3D() {}
    CTransformRotate3D(float flPitch, float flYaw, float flRoll); // src: client.dll:0x12e750

    const Quaternion& GetRotation() const { return m_quat; }

    Quaternion m_quat; // +0x08
};
static_assert(offsetof(CTransformRotate3D, m_quat) == 0x08, "CTransformRotate3D::m_quat");

class CTransformScale3D : public CTransform3D {
public:
    float GetX() const { return m_flX; }
    float GetY() const { return m_flY; }
    float GetZ() const { return m_flZ; }

    float m_flX; // +0x08
    float m_flY; // +0x0c
    float m_flZ; // +0x10
};
static_assert(offsetof(CTransformScale3D, m_flZ) == 0x10, "CTransformScale3D::m_flZ");

} // namespace panorama
