// src: public Source SDK game/server/props.cpp CPhysicsProp::EnableMotion, GetEnableMotionPosition, ClearEnableMotionPosition
#define GAME_DLL
#include "source2/server_disable_motion.h"
#include "source2/server_physics_object.h"
#include "source2/entity_io.h"

CBaseEntity* FindEnableMotionFixup(CBaseEntity* pEntity); // server.dll:0x7093e0 guess: name

inline bool GetEnableMotionPosition(CBaseEntity* pEntity, Vector* pPosition, QAngle* pAngles) {
    CBaseEntity* pFixup = FindEnableMotionFixup(pEntity);
    if (!pFixup)
        return false;
    *pPosition = pFixup->m_pGameSceneNode->GetAbsOrigin();
    *pAngles = pFixup->m_pGameSceneNode->GetAbsAngles();
    return true;
}

inline void ClearEnableMotionPosition(CBaseEntity* pEntity) {
    CBaseEntity* pFixup = FindEnableMotionFixup(pEntity);
    if (pFixup)
        FUN_00b2b7e0(g_pGameEntitySystem, pFixup); // UTIL_Remove
}

// server.dll:0x925d60 (499 B)
void CPhysicsProp::EnableMotion() {
    IPhysicsObjectBody* pPhysicsObject = VPhysicsGetObject(this);
    if (pPhysicsObject != nullptr) {
        Vector pos;
        QAngle angles;
        if (GetEnableMotionPosition(this, &pos, &angles)) {
            ClearEnableMotionPosition(this);
            Teleport(&pos, &angles, nullptr);
        }

        EntityEnableMotion(this);
        m_MotionEnabled.FireOutput(this, this);
    }
    CheckRemoveRagdolls();
}
