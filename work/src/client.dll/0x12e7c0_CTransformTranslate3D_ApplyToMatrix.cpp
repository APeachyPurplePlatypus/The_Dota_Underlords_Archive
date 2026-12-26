// src: RTTI (.?AVCTransformTranslate3D@panorama@@, .?AVCTransform3D@panorama@@ in client.dll)
// panorama::CTransformTranslate3D::GetTransformMatrix (client.dll:0x12e7c0, 301 B)
#include <stdint.h>
#include <stddef.h>

namespace panorama {

class CTransform3D {
public:
    virtual ~CTransform3D() = default;
    virtual uint8_t GetTransformType() const; // slot 1 (+0x08)
};

enum ETransformLengthUnit {
    k_eUnitPixels = 0,
    k_eUnitPercent = 2,
};

struct CTransformLength {
    float m_flValue;
    int32_t m_eUnit;
};

struct CTransformMatrix {
    float m[4][4];
    CTransformMatrix(float m00, float m01, float m02, float m03,
                     float m10, float m11, float m12, float m13,
                     float m20, float m21, float m22, float m23,
                     float m30, float m31, float m32, float m33) {
        m[0][0] = m00; m[0][1] = m01; m[0][2] = m02; m[0][3] = m03;
        m[1][0] = m10; m[1][1] = m11; m[1][2] = m12; m[1][3] = m13;
        m[2][0] = m20; m[2][1] = m21; m[2][2] = m22; m[2][3] = m23;
        m[3][0] = m30; m[3][1] = m31; m[3][2] = m32; m[3][3] = m33;
    }
};

class CTransformTranslate3D : public CTransform3D {
public:
    CTransformLength m_x; // +0x08
    CTransformLength m_y; // +0x10
    CTransformLength m_z; // +0x18

    // src: guess - builds 4x4 translation matrix from x/y/z lengths
    CTransformMatrix GetTransformMatrix(float flWidth, float flHeight) const;
};
static_assert(sizeof(CTransformTranslate3D) == 0x20, "size");

CTransformMatrix CTransformTranslate3D::GetTransformMatrix(float flWidth, float flHeight) const {
    static const CTransformMatrix s_matIdentity(
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f);

    CTransformMatrix matResult = s_matIdentity;
    float flZ = m_z.m_flValue;
    if (m_z.m_eUnit == k_eUnitPercent) {
        flZ = 0.0f;
    }
    float flY = m_y.m_flValue;
    if (m_y.m_eUnit == k_eUnitPercent) {
        flY = flY * flHeight * 0.01f;
    }
    float flX = m_x.m_flValue;
    if (m_x.m_eUnit == k_eUnitPercent) {
        flX = flX * flWidth * 0.01f;
    }
    matResult.m[0][3] = flX;
    matResult.m[1][3] = flY;
    matResult.m[2][3] = flZ;
    return matResult;
}

} // namespace panorama
