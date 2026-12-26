// src: FUN_7dd700, FUN_7dd750, FUN_7dd7c0, FUN_7dd810 (VScript scene-hierarchy accessors);
//      schema (work/schemas/server.dll.json CBaseEntity m_pGameSceneNode +0x1a0; CGameSceneNode m_pOwner/m_pParent/m_pChild/m_pNextSibling
//      +0x40/+0x48/+0x50/+0x58 via source2/client_entities.h); FUN_b18510 = CEntityScriptIO::AttachScriptInstance.
// Recipe: game area, 14.29.30037 valve, /d2OptimizeMagicStatics-.
// Method names: public SDK CBaseEntity Script* accessors (the shipped functions return the script instance of the linked entity).
// note: CGameSceneNode::m_pChild is typed void* in the shared header; cast to read it.
#include "include/entity_script_instance.h"

static inline CBaseEntity* MoveParentOf(CBaseEntity* pEnt) {
    CGameSceneNode* pParent = pEnt->m_pGameSceneNode->m_pParent;
    if (pParent) {
        return static_cast<CBaseEntity*>(pParent->m_pOwner);
    }
    return nullptr;
}

// server.dll:0x7dd700 (74 B)
uint64_t CBaseEntity::ScriptGetMoveParent() {
    return ScriptInstanceOfNodeOwner(m_pGameSceneNode->m_pParent);
}

// server.dll:0x7dd750 (110 B)
uint64_t CBaseEntity::ScriptGetRootMoveParent() {
    CBaseEntity* pRoot = this;
    for (CBaseEntity* pParent = MoveParentOf(this); pParent; pParent = MoveParentOf(pParent)) {
        pRoot = pParent;
    }
    return CEntityInstance_GetScriptInstanceOrNull(pRoot);
}

// server.dll:0x7dd7c0 (74 B)
uint64_t CBaseEntity::ScriptFirstMoveChild() {
    return ScriptInstanceOfNodeOwner(static_cast<CGameSceneNode*>(m_pGameSceneNode->m_pChild));
}

// server.dll:0x7dd810 (74 B)
uint64_t CBaseEntity::ScriptNextMovePeer() {
    return ScriptInstanceOfNodeOwner(m_pGameSceneNode->m_pNextSibling);
}
