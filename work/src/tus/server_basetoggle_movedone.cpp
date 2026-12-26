// src: RTTI (.?AVCBaseToggle@@ in server.dll);
//      public Source SDK 2013 game/server/bmodels.cpp CBaseToggle::MoveDone;
//      callees: 0x759770 CGameSceneNode::SetLocalOrigin, 0x7598b0 CGameSceneNode::SetLocalAngles,
//      0x3aceb0 CBaseEntity::SetLocalVelocity, 0x0b4970 operator!=(QAngle, QAngle).
// Uses cross-FP LTCG with mathlib_vec_compare_precise.cpp (0x0b4970) and real matched caller
// server_player_viewpunch.cpp so LTCG preserves rcx across 0x0b4970 without specializing rdx to &vec3_angle.
#include "source2/server_trigger.h"

bool operator!=(const QAngle& a, const QAngle& b); // src: server.dll:0x0b4970
extern Vector vec3_origin;                         // src: server.dll:0x12557a0
extern QAngle vec3_angle;                          // src: server.dll:0x12557b0

enum ToggleMovementType_t {
    MOVE_TOGGLE_NONE = 0,
    MOVE_TOGGLE_LINEAR = 1,
    MOVE_TOGGLE_ANGULAR = 2,
};

static inline void SetLocalAngularVelocity(CBaseEntity* pEnt, const QAngle& vecAngVelocity) {
    if (pEnt->m_vecAngVelocity != vecAngVelocity) {
        pEnt->m_vecAngVelocity = vecAngVelocity;
    }
}

// server.dll:0x969ed0 (202 B)
void CBaseToggle::MoveDone() {
    switch (m_movementType) {
    case MOVE_TOGGLE_LINEAR:
        m_pGameSceneNode->SetLocalOrigin(m_vecFinalDest);
        SetLocalVelocity(vec3_origin);
        SetMoveDoneTime(-1);
        break;
    case MOVE_TOGGLE_ANGULAR:
        SetLocalAngles(m_vecFinalAngle);
        SetLocalAngularVelocity(this, vec3_angle);
        SetMoveDoneTime(-1);
        break;
    default:
        break;
    }

    m_movementType = MOVE_TOGGLE_NONE;

    if (m_pfnMoveDone) {
        (this->*m_pfnMoveDone)();
    }
}
