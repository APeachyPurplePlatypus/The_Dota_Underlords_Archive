// src: RTTI .?AVCTransformTranslate3D@panorama@@, .?AVCTransform3D@panorama@@ slot 3; same class as 0x12e7c0 and 0x12eb30.
#include <float.h>
#include "source2/panorama_style_p16.h"

namespace panorama {

struct CTransformLength {
    CTransformLength() : m_flValue(FLT_MIN), m_eUnit(0) {} // src: client.dll:0x12e946 stores 0x800000, the smallest float: not set
    float m_flValue;
    int32_t m_eUnit;
};

class CTransformTranslate3D : public CTransform3D {
public:
    CTransformTranslate3D(const CTransformTranslate3D& other) {
        m_x = other.m_x;
        m_y = other.m_y;
        m_z = other.m_z;
    }
    ~CTransformTranslate3D() override;
    void v01() override;
    VMatrix GetTransformMatrix(float flParentWidth, float flParentHeight) const override;
    CTransform3D* Clone() const override; // slot 3 (+0x18)
    void ApplyUIScale(const Vector& vecScale) override;

    CTransformLength m_x; // +0x08
    CTransformLength m_y; // +0x10
    CTransformLength m_z; // +0x18
};
static_assert(sizeof(CTransformTranslate3D) == 0x20, "size");

// client.dll:0x12e920 (111 B)
CTransform3D* CTransformTranslate3D::Clone() const {
    return new CTransformTranslate3D(*this);
}

} // namespace panorama
