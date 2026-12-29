// src: RTTI (.?AVCEnvCubemapFogSystem@@ in client.dll, slot 20: client.dll:0x272470 [476 B, 5 chunks]);
//      g_pApplication (0x111bb40, slot 33 GetRunMode), g_pLoopModeGameSharedState (0x118dae0, slot 0 GetWorldSession),
//      g_pSceneSystem (0x111bd68, slot 139 IsCubemapFogEnabled), g_pCubemapFogResourceSystem (0x111bc68),
//      CGameSceneNode::UpdateWorldSpace (0x259a60), VMatrix::SetupMatrixOrgAngles (0xadf130).
#define SOURCE2_NO_GLOBAL_NEW

#include "source2/client_env_cubemap_fog.h"
#include "source2/client_env_cubemap_fog_system.h"
#include "source2/interfaces/iapplication.h"
#include "source2/interfaces/iscenesystem.h"
#include "source2/loop_mode_game_class.h"

// client.dll:0x272470 (476 B, 5 chunks: 0x272470, 0x2724a7, 0x2724c5, 0x27263c, 0x272646)
void CEnvCubemapFogSystem::v20() {
    if (g_pApplication->GetRunMode() == 2) {
        return;
    }
    if (!g_pLoopModeGameSharedState->GetWorldSession()) {
        return;
    }

    m_bActive = false;
    for (int i = 0; i < m_Fogs.Count(); ++i) {
        C_EnvCubemapFog* pFog = m_Fogs[i];
        if (!g_pSceneSystem->IsCubemapFogEnabled()) {
            m_bActive = false;
            continue;
        }

        m_flStartDistance = pFog->m_flStartDistance;
        m_flEndDistance = pFog->m_flEndDistance;
        m_flLODBias = pFog->m_flLODBias;
        m_hCubemap = reinterpret_cast<const CCubemapFogStrongHandle&>(pFog->m_hFogCubemapTexture);
        m_flFogFalloffExponent = pFog->m_flFogFalloffExponent;
        m_flFogHeightWidth = pFog->m_flFogHeightWidth;
        m_flFogHeightStart = pFog->m_flFogHeightStart;
        m_flFogHeightExponent = pFog->m_flFogHeightExponent;
        m_bActive = pFog->m_bActive;

        SetupMatrixOrgAngles(
            m_matFogTransform,
            pFog->m_pGameSceneNode->GetAbsOrigin(),
            pFog->m_pGameSceneNode->GetAbsAngles());
    }
}
