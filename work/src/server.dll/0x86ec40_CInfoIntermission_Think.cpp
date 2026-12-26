// src: RTTI .?AVCInfoIntermission@@ slot 123; Source SDK game/server/player.cpp CInfoIntermission::Think (turns to face the target).
#include "source2/server_info_intermission.h"
#include "source2/mathlib_vecmat.h"
#include "source2/server_entity_name_search.h"

// src: public Source SDK mathlib/vector.h
inline void VectorSubtract(const Vector& a, const Vector& b, Vector& c) {
    c.x = a.x - b.x;
    c.y = a.y - b.y;
    c.z = a.z - b.z;
}
// src: public Source SDK CBaseEntity::GetLocalOrigin; the local origin lives in the scene node
inline const Vector& LocalOrigin(const CBaseEntity* pEntity) { return pEntity->m_pGameSceneNode->m_vecOrigin.m_vecValue; }

// server.dll:0x86ec40 (208 B)
void CInfoIntermission::Think() {
    CBaseEntity* pTarget = FindEntityByName(nullptr, m_target, this);
    if (pTarget) {
        Vector vecDirection;
        VectorSubtract(LocalOrigin(pTarget), LocalOrigin(this), vecDirection);
        VectorNormalize(vecDirection);
        QAngle angles;
        VectorAngles(vecDirection, angles);
        SetLocalAngles(angles);
    }
}
