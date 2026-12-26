// src: RTTI (.?AVC_EnvProjectedTexture@@ in client.dll:0x304550, 0x7f59e0, 0x7f5a40)
// Reconstructed C_EnvProjectedTexture methods: ~C_EnvProjectedTexture, GetLightOrigin, GetLightAngles.
// CProjectedTextureBase (vtable client.dll:0xe6ff18): scalar deleting destructor (0x7f4ab0, 212 B, slot 1).

#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/client_env_projected_texture.h"

#include <intrin.h>

inline CProjectedTexStrongHandle::~CProjectedTexStrongHandle() {
    CProjectedTexResourceBinding* pBinding = m_pBinding;
    if (!pBinding) {
        return;
    }
    IProjectedTexResourceSystem* pSys = g_pProjectedTexResourceSystem;
    if (!pSys) {
        return;
    }
    if ((pBinding->m_nFlags & 0x20) != 0) {
        pSys->NotifyResourceUnbind(pBinding, 2, &m_pBinding);
        pBinding = m_pBinding;
    }
    _InterlockedDecrement(&pBinding->m_nRefCount);
    if (g_pProjectedTexResourceSystem) {
        if (m_pBinding->m_nRefCount == 0) {
            g_pProjectedTexResourceSystem->OnResourceZeroRef(m_pBinding);
        }
    }
    m_pBinding = nullptr;
}

inline CProjectedTextureBase::~CProjectedTextureBase() {
    if (m_pSceneLight) {
        g_pProjectedTexSceneWorld->DestroySceneLight(m_pSceneLight);
        m_pSceneLight = nullptr;
        _InterlockedDecrement(&g_nActiveProjectedTextureCount);
    }
}

C_EnvProjectedTexture::~C_EnvProjectedTexture() {
}

const Vector& C_EnvProjectedTexture::GetLightOrigin() {
    CGameSceneNode* pNode = m_pGameSceneNode;
    pNode->UpdateWorldSpace();
    return pNode->m_vecAbsOrigin;
}

const QAngle& C_EnvProjectedTexture::GetLightAngles() {
    CGameSceneNode* pNode = m_pGameSceneNode;
    pNode->UpdateWorldSpace();
    return pNode->m_angAbsRotation;
}
