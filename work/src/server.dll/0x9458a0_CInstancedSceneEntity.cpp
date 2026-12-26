// src: RTTI (.?AVCInstancedSceneEntity@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_instanced_scene.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CInstancedSceneEntity methods (2 RVAs / 362 B):
//   FindNamedEntitySimple (0x945b60, 216 B), OnRestore (0x945c40, 146 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/choreo_scene.h"
#include "../../include/source2/server_instanced_scene.h"

namespace {
inline CEntityIdentity* InstancedScene_GetIdentity(uint32_t nIdx) {
    uint32_t nChunk = nIdx >> 9;
    if (nChunk >= 64u) {
        return nullptr;
    }
    CEntityIdentity* pChunk = g_pEntityList->m_pChunks[nChunk];
    if (!pChunk) {
        return nullptr;
    }
    return &pChunk[nIdx & 0x1FFu];
}

inline CBaseEntity* InstancedScene_ResolveHandle(CBaseHandle h) {
    uint32_t nHandle = h.m_Index;
    if (nHandle > 0xFFFFFFFDu) {
        return nullptr;
    }
    uint32_t nEntry = nHandle & CBaseHandle::ENT_ENTRY_MASK;
    CEntityIdentity* pId = InstancedScene_GetIdentity(nEntry);
    if (pId && pId->m_EHandle == nHandle) {
        return pId->m_pInstance;
    }
    return nullptr;
}
} // namespace

// server.dll:0x945b60 (216 B)
CBaseEntity* CInstancedSceneEntity::FindNamedEntitySimple(const char* pszName) {
    CBaseEntity* pOwner = InstancedScene_ResolveHandle(m_hOwner);
    if (pOwner && pOwner->MyCombatCharacterPointer()) {
        CBaseEntity* pOwnerEnt = InstancedScene_ResolveHandle(m_hOwner);
        if (pOwnerEnt) {
            return pOwnerEnt;
        }
    }
    return Server_SceneEntityFindNamedEntity(this, pszName, nullptr, false, false);
}

// server.dll:0x945c40 (146 B)
void CInstancedSceneEntity::OnRestore() {
    if (m_bHadOwner && !InstancedScene_ResolveHandle(m_hOwner)) {
        Server_InstancedSceneRemoveEntity(g_pInstancedSceneEntitySystem, this);
        return;
    }
    if (m_pScene) {
        m_pScene->SetBackground(m_bIsBackground);
    }
    CSceneEntity::OnRestore();
}
