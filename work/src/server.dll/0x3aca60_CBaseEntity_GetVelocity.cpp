// src: RTTI .?AVCBeam@@ slot 181 (CBaseEntity body); Source SDK game/server/baseentity.cpp CBaseEntity::GetVelocity.
#include "source2/server_physics_object.h"

typedef Vector AngularImpulse;       // public Source SDK vphysics_interface.h
enum { MOVETYPE_VPHYSICS = 6 };      // public Source SDK const.h
enum { EFL_DIRTY_ABSVELOCITY = 1 << 12 }; // public Source SDK const.h

// src: public Source SDK mathlib.h
inline void QAngleToAngularImpulse(const QAngle& angles, AngularImpulse& impulse) {
    impulse.x = angles.z;
    impulse.y = angles.x;
    impulse.z = angles.y;
}

// src: public Source SDK CBaseEntity::GetAbsVelocity
inline const Vector& EntityAbsVelocity(CBaseEntity* pEntity) {
    bool bDirty = (pEntity->m_iEFlags & EFL_DIRTY_ABSVELOCITY) != 0;
    if (bDirty)
        pEntity->CalcAbsoluteVelocity();
    return pEntity->m_vecAbsVelocity;
}

// server.dll:0x3aca60 (322 B)
void CBaseEntity::GetVelocity(Vector* vVelocity, AngularImpulse* vAngVelocity) {
    if (m_MoveType == MOVETYPE_VPHYSICS) {
        if (IPhysicsObjectBody* pPhysics = VPhysicsGetObject(this)) {
            if (vVelocity)
                *vVelocity = pPhysics->GetLinearVelocity();
            if (vAngVelocity)
                *vAngVelocity = pPhysics->GetAngularVelocity();
            return;
        }
    }

    if (vVelocity)
        *vVelocity = EntityAbsVelocity(this);
    if (vAngVelocity) {
        QAngle tmp = GetLocalAngularVelocity();
        QAngleToAngularImpulse(tmp, *vAngVelocity);
    }
}
