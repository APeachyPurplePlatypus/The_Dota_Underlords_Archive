// src: RTTI .?AVCBaseCombatCharacter@@ slot 306; the same three-point shape as IsLookingTowards (slot 301, server.dll:0x7c3e00) in
//      the public Source SDK game/server/basecombatcharacter.cpp.
#include "source2/server_engine_entity_ops.h"

// src: public Source SDK baseentity_shared.h GetAbsOrigin; the scene node brings its transform up to date first
inline const Vector& GetAbsOrigin(CBaseEntity* pEntity) {
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pNode);
    return pNode->m_vecAbsOrigin;
}

// server.dll:0x7c41f0 (180 B)
bool CBaseCombatCharacter::FVisible(CBaseEntity* pEntity, int traceMask) {
    return FVisiblePoint(pEntity->WorldSpaceCenter(), traceMask, pEntity) || FVisiblePoint(pEntity->EyePosition(), traceMask, pEntity) ||
           FVisiblePoint(GetAbsOrigin(pEntity), traceMask, pEntity);
}
