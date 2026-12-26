// src: RTTI (.?AVCEnvCubemap@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_env_cubemap.h);
//      str ("env_cubemap_box", "env_combined_light_probe_volume");
//      imp (tier0.dll!V_stricmp_fast);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CEnvCubemap method (1 RVA / 473 B):
//   Activate (0x3b46d0, 473 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_env_cubemap.h"

// server.dll:0x3b46d0 (473 B)
void CEnvCubemap::Activate(int nActivateType) {
    CBaseEntity::Activate(nActivateType);

    CCubemapResourceBinding** ppHandle = &m_Runtime.m_pTexture;
    if (*ppHandle && g_pCubemapResourceSystem) {
        if (((*ppHandle)->m_nFlags & 0x20u) != 0) {
            g_pCubemapResourceSystem->RemoveHandleRef(*ppHandle, 2, ppHandle);
        }
        _InterlockedDecrement(&(*ppHandle)->m_nRefCount);
        if (g_pCubemapResourceSystem) {
            int32_t nRef = (*ppHandle)->m_nRefCount;
            if (nRef == 0) {
                g_pCubemapResourceSystem->ReleaseResource(*ppHandle);
            }
        }
    }

    ICubemapResourceSystem* pResSys = g_pCubemapResourceSystem;
    CCubemapResourceBinding* pNew = m_hCubemapTexture;
    *ppHandle = pNew;
    if (pNew) {
        if ((pNew->m_nFlags & 0x20u) != 0) {
            pResSys->AddHandleRef(pNew, 2, ppHandle);
        }
        _InterlockedIncrement(&(*ppHandle)->m_nRefCount);
    }

    m_Runtime.m_bCustomCubemapTexture = m_bCustomCubemapTexture;
    m_Runtime.m_flInfluenceRadius = m_flInfluenceRadius;
    m_Runtime.m_vBoxProjectMins.x = m_vBoxProjectMins.x;
    m_Runtime.m_vBoxProjectMins.y = m_vBoxProjectMins.y;
    m_Runtime.m_vBoxProjectMins.z = m_vBoxProjectMins.z;
    m_Runtime.m_vBoxProjectMaxs.x = m_vBoxProjectMaxs.x;
    m_Runtime.m_vBoxProjectMaxs.y = m_vBoxProjectMaxs.y;
    m_Runtime.m_vBoxProjectMaxs.z = m_vBoxProjectMaxs.z;
    m_Runtime.m_LightGroups = m_LightGroups;
    m_Runtime.m_bMoveable = m_bMoveable;
    m_Runtime.m_nHandshake = m_nHandshake;
    m_Runtime.m_nIndoorOutdoorLevel = m_nIndoorOutdoorLevel;
    m_Runtime.m_nEnvCubeMapArrayIndex = m_nEnvCubeMapArrayIndex;
    m_Runtime.m_nGgxCubemapBlurPassCount = m_nGgxCubemapBlurAccumulationPassCount;
    m_Runtime.m_flEdgeFadeDist = m_flEdgeFadeDist;
    m_Runtime.m_bStartDisabled = m_bStartDisabled;
    m_Runtime.m_bDefaultEnvMap = m_bDefaultEnvMap;

    const char* pszClassName = m_pEntity->m_designerName ? m_pEntity->m_designerName : "";
    if (Server_CubemapStrcmp(pszClassName, "env_cubemap_box") == 0) {
        m_Runtime.m_nCubemapShapeType = 1;
        return;
    }
    m_Runtime.m_nCubemapShapeType = (V_stricmp_fast(pszClassName, "env_combined_light_probe_volume") == 0) ? 1 : 0;
}
