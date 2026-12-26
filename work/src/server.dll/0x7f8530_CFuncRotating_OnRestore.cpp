// src: RTTI CFuncRotating; server_func_rotating.h (SpinUpMove 0x7f8f90); server_entities.h (m_vecAngVelocity +0x418,
//      m_pfnMoveDone +0x1f8, m_flMoveDoneTime +0x220, m_flLocalTime +0x438, CheckHasGamePhysicsSimulation 0x3a6030,
//      CBaseModelEntity::m_Collision +0x4a8); public Source SDK 2013 game/server/bmodels.cpp CFuncRotating::OnRestore
//      (restart the spin-up move when the rotator was saved while turning)
#include "../../include/source2/server_func_rotating.h"

// src: Source SDK 2013 game/server/baseentity.h
#define SetMoveDone(a) m_pfnMoveDone = static_cast<void (CBaseEntity::*)()>(a)

bool operator!=(const QAngle& a, const QAngle& b);                 // src: server.dll:0x0b4970 (out of line in this build)
extern QAngle vec3_angle;                                          // src: server.dll:0x12557b0
void CollisionProp_RefreshPartition(CCollisionProperty* pProp);    // src: server.dll:0x806810; guess: name

// guess: owning class (the slot override is not declared in the shared CFuncRotating header)
class CFuncRotatingRestore : public CFuncRotating {
public:
    void OnRestore();
};

void CFuncRotatingRestore::OnRestore() {
    BaseSpawn();
    CollisionProp_RefreshPartition(&m_Collision);

    // If we were spinning when we saved, restart the move.
    if (GetLocalAngularVelocity() != vec3_angle) {
        SetMoveDone(&CFuncRotating::SpinUpMove);
        SetMoveDoneTime(1.5f);
    }
}
