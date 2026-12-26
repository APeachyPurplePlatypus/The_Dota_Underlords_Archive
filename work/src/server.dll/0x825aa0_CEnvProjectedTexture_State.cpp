// src: RTTI CEnvProjectedTexture; schema CEnvProjectedTexture::m_bState (+0x63c), m_bAlwaysUpdate (+0x63d)
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics-
// Real CEnvProjectedTexture from work/include/source2 (server_env_projected_texture.h). The accessors
// are free functions only because the shared header is frozen.
// guess: names; the shipped code flips the networked bool and notifies when it changes.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_env_projected_texture.h"

// server.dll:0x825aa0 (41 B)
void CEnvProjectedTexture_SetState(CEnvProjectedTexture* pProj) {
    if (pProj->m_bState != true) {
        pProj->NetworkStateChanged(offsetof(CEnvProjectedTexture, m_bState), -1, ChangeAccessorFieldPathIndex_t());
        pProj->m_bState = true;
    }
}

// server.dll:0x825ae0 (41 B)
void CEnvProjectedTexture_ClearState(CEnvProjectedTexture* pProj) {
    if (pProj->m_bState != false) {
        pProj->NetworkStateChanged(offsetof(CEnvProjectedTexture, m_bState), -1, ChangeAccessorFieldPathIndex_t());
        pProj->m_bState = false;
    }
}

// server.dll:0x825b20 (41 B)
void CEnvProjectedTexture_SetAlwaysUpdate(CEnvProjectedTexture* pProj) {
    if (pProj->m_bAlwaysUpdate != true) {
        pProj->NetworkStateChanged(offsetof(CEnvProjectedTexture, m_bAlwaysUpdate), -1, ChangeAccessorFieldPathIndex_t());
        pProj->m_bAlwaysUpdate = true;
    }
}

// server.dll:0x825b60 (41 B)
void CEnvProjectedTexture_ClearAlwaysUpdate(CEnvProjectedTexture* pProj) {
    if (pProj->m_bAlwaysUpdate != false) {
        pProj->NetworkStateChanged(offsetof(CEnvProjectedTexture, m_bAlwaysUpdate), -1, ChangeAccessorFieldPathIndex_t());
        pProj->m_bAlwaysUpdate = false;
    }
}
