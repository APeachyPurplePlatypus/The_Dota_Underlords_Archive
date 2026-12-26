// src: RTTI (.?AVCBasePlayer@@ in server.dll:0x7c47d0, 296 B);
//      public Source SDK 2013 basecombatcharacter_shared.cpp CBaseCombatCharacter::FInViewCone.
#include <stddef.h>
#include <stdint.h>

#include "source2/entity_common.h"

struct Vector3D {
    float x, y, z;
};

class CServerPlayerViewCone : public CEntityInstance {
public:
    bool FInViewCone(const Vector3D& vecSpot) const; // server.dll:0x7c47d0 (296 B)

    Vector3D CallEyePosition() const {
        typedef Vector3D* (*Fn)(const CServerPlayerViewCone*, Vector3D*);
        Vector3D vecOut;
        (*reinterpret_cast<Fn* const*>(this))[0x560 / 8](this, &vecOut);
        return vecOut;
    }

    Vector3D* CallEyeDirection2D(Vector3D* pOut) const {
        typedef Vector3D* (*Fn)(const CServerPlayerViewCone*, Vector3D*);
        return (*reinterpret_cast<Fn* const*>(this))[0x918 / 8](this, pOut);
    }

    uint64_t m_aPlayerPrefix[(0x848 - sizeof(CEntityInstance)) / sizeof(uint64_t)];
    uint32_t m_nViewConeAlign;
    float m_flFieldOfView; // +0x84c
};
static_assert(offsetof(CServerPlayerViewCone, m_flFieldOfView) == 0x84c, "m_flFieldOfView");

bool CServerPlayerViewCone::FInViewCone(const Vector3D& vecSpot) const {
    Vector3D vecEye = CallEyePosition();
    vecEye.z = vecSpot.z;
    float flCos = m_flFieldOfView;
    Vector3D vecDirBuf;
    const Vector3D& vecForward = *CallEyeDirection2D(&vecDirBuf);

    float dx = vecSpot.x - vecEye.x;
    float dy = vecSpot.y - vecEye.y;
    float dz = vecSpot.z - vecEye.z;
    float flDot = dx * vecForward.x + dy * vecForward.y + dz * vecForward.z;

    if (flCos <= 0.0f) {
        if (flDot > 0.0f) {
            return true;
        }
        return (dx * dx + dy * dy + dz * dz) * flCos * flCos >= flDot * flDot;
    } else {
        if (flDot < 0.0f) {
            return false;
        }
        return flDot * flDot >= (dx * dx + dy * dy + dz * dz) * flCos * flCos;
    }
}
