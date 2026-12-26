// src: RTTI (.?AVCTransformTranslate3D@panorama@@, .?AVCTransform3D@panorama@@ in client.dll)
// panorama::CTransformTranslate3D::Equals (client.dll:0x12eb30, 112 B)
#include <stdint.h>
#include <stddef.h>

namespace panorama {

class CTransform3D {
public:
    virtual ~CTransform3D() = default;
    virtual uint8_t GetTransformType() const; // slot 1 (+0x08)
};

struct CTransformLength {
    float m_flValue;
    int32_t m_eUnit;
    bool operator==(const CTransformLength& o) const { return m_flValue == o.m_flValue && m_eUnit == o.m_eUnit; }
};

class CTransformTranslate3D : public CTransform3D {
public:
    CTransformLength m_x; // +0x08
    CTransformLength m_y; // +0x10
    CTransformLength m_z; // +0x18
    bool Equals(const CTransform3D* pOther) const;
};
static_assert(sizeof(CTransformTranslate3D) == 0x20, "size");

bool CTransformTranslate3D::Equals(const CTransform3D* pOther) const {
    if (pOther->GetTransformType() != 1)
        return false;
    const CTransformTranslate3D* p = static_cast<const CTransformTranslate3D*>(pOther);
    return m_x == p->m_x && m_y == p->m_y && m_z == p->m_z;
}
}
