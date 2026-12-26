// src: RTTI CEnvProjectedTexture; schema m_flNearZ (+0x78c)
// Float setter bound through the entity datadesc table at 0x4397b2 (xref 0x439c31); the shared declaration has no such member,
// so it is a file-local function taking the entity (guess: function name).
#include "include/pose_controller_inputs.h"
#include "../../include/source2/server_env_projected_texture.h"

// server.dll:0x8258d0 (71 B)
void CEnvProjectedTexture_SetNearZ(CEnvProjectedTexture* pThis, float flNearZ) {
    if (flNearZ != pThis->m_flNearZ) {
        pThis->NetworkStateChanged(offsetof(CEnvProjectedTexture, m_flNearZ), -1, ChangeAccessorFieldPathIndex_t());
        pThis->m_flNearZ = flNearZ;
    }
}
