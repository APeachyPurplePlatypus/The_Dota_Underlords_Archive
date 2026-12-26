// src: RTTI (.?AVCPropHMDAvatar@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_prop_hmd_avatar.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CPropHMDAvatar methods (3 RVAs / 430 B):
//   GetHierarchyTransmitFlagsImpl (0x90abf0, 114 B), UpdateOnRemove (0x916930, 166 B),
//   ActivatePhysicsCallbacks (0x920d00, 150 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_prop_hmd_avatar.h"

namespace {
inline CEntityIdentity* Hmd_GetIdentity(uint32_t nIdx) {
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

inline CBaseEntity* Hmd_ResolveHandle(CBaseHandle h) {
    uint32_t nHandle = h.m_Index;
    if (nHandle > 0xFFFFFFFDu) {
        return nullptr;
    }
    uint32_t nEntry = nHandle & CBaseHandle::ENT_ENTRY_MASK;
    CEntityIdentity* pId = Hmd_GetIdentity(nEntry);
    if (pId && pId->m_EHandle == nHandle) {
        return pId->m_pInstance;
    }
    return nullptr;
}

inline uint32_t Hmd_GetBaseHierarchyTransmitFlags(CBaseEntity* pSelf) {
    CGameSceneNode* pParent = pSelf->m_pGameSceneNode->m_pParent;
    if (pParent && pParent->m_pOwner) {
        CBaseEntity* pOwner = static_cast<CBaseEntity*>(pParent->m_pOwner);
        uint32_t nFlags = pOwner->GetHierarchyTransmitFlags() & 0x8Fu;
        if (pOwner->IsPlayer()) {
            return nFlags | 0x80u;
        }
        return nFlags;
    }
    return 0x80u;
}
} // namespace

// server.dll:0x90abf0 (114 B)
uint32_t CPropHMDAvatar::GetHierarchyTransmitFlagsImpl() {
    return Hmd_GetBaseHierarchyTransmitFlags(this) | 0x200u;
}

// server.dll:0x916930 (166 B)
void CPropHMDAvatar::UpdateOnRemove() {
    if (m_bHasAnimGraphCache) {
        m_bHasAnimGraphCache = false;
    }
    Server_HmdGlowDestroy(m_Glow, false);
    Server_HmdBaseUpdateOnRemove(this);
    for (int i = 0; i < 4; ++i) {
        CBaseEntity* pCtrl = Hmd_ResolveHandle(m_hVRControllers[i]);
        if (pCtrl) {
            Server_HmdRemoveEntity(g_pHmdEntitySystem, pCtrl);
        }
    }
}

// server.dll:0x920d00 (150 B)
void CPropHMDAvatar::ActivatePhysicsCallbacks() {
    Server_HmdBaseActivate(this);
    uint32_t nFlagsHigh = m_pEntity ? m_pEntity->m_nFlagsHigh : 0u;
    IHmdPhysicsWorld* pWorld = g_pHmdPhysicsSystem->GetWorld(m_worldGroupId, nFlagsHigh)->m_pWorld;
    {
        CHmdPhysicsCallback cb;
        cb.m_pfnCallback = &Server_HmdPreSimCallback;
        cb.m_pTargetHandle = Server_HmdGetCallbackHandle(this);
        pWorld->AddPreSimCallback(cb);
    }
    {
        CHmdPhysicsCallback cb;
        cb.m_pfnCallback = &Server_HmdPostSimCallback;
        cb.m_pTargetHandle = Server_HmdGetCallbackHandle(this);
        pWorld->AddPostSimCallback(cb);
    }
}
