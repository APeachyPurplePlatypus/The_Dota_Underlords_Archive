#pragma once
// src: server.dll VScript instance accessors; FUN_b18510 is CEntityScriptIO::AttachScriptInstance
//      (RTTI-less mangled symbol recovered by the engine entity-IO pair, see work/src/tus/engine_entityio_p23.cpp).
#define SOURCE2_NO_GLOBAL_NEW
#include "../../../include/source2/server_entities.h"

// src: server.dll:0xb18510 (CEntityScriptIO::AttachScriptInstance: creates the identity's script instance)
void CEntityInstance_AttachScriptInstance(CEntityInstance* pEnt, void* pArg);

// Returns the entity's script instance, creating it on first use.
inline uint64_t CEntityInstance_GetScriptInstance(CEntityInstance* pEnt) {
    if (!pEnt->m_pEntity->m_nReserved28) {
        CEntityInstance_AttachScriptInstance(pEnt, nullptr);
    }
    return pEnt->m_pEntity->m_nReserved28;
}

inline uint64_t CEntityInstance_GetScriptInstanceOrNull(CEntityInstance* pEnt) {
    if (pEnt) {
        return CEntityInstance_GetScriptInstance(pEnt);
    }
    return 0;
}

// The script scene-node link accessors read the entity behind a CGameSceneNode::m_pOwner.
inline uint64_t ScriptInstanceOfNodeOwner(CGameSceneNode* pNode) {
    if (pNode) {
        CEntityInstance* pOwner = static_cast<CEntityInstance*>(pNode->m_pOwner);
        if (pOwner) {
            return CEntityInstance_GetScriptInstance(pOwner);
        }
    }
    return 0;
}
