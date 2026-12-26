// src: RTTI (.?AVCEnvVolumetricFogControllerSystem@@ in client.dll:0x286be0, 0x2880b0, 0x288150, 0x288180)
// Reconstructed Source 2 CEnvVolumetricFogControllerSystem methods:
//   ~CEnvVolumetricFogControllerSystem (0x286be0), v20/PreRender (0x2880b0),
//   GameShutdown (0x288150), FireGameEvent (0x288180).

#include "../../include/source2/client_volumetric_fog_system.h"

static inline int VolFog_Stricmp(const char* pA, const char* pB) {
    if (pA == pB) {
        return 0;
    }
    return V_stricmp_fast(pA, pB);
}

static inline void VolFog_ForceRefreshSceneFog() {
    IVolFogSceneWorld* pScene = g_pVolFogRenderSystem->GetActiveSceneWorld();
    if (pScene) {
        IVolFogResource* pFog = pScene->GetVolumetricFogResource(0);
        if (pFog) {
            pFog->ForceRefresh();
        }
    }
}

// client.dll:0x286be0 (132 B)
CEnvVolumetricFogControllerSystem::~CEnvVolumetricFogControllerSystem() {}

// client.dll:0x2880b0 (119 B)
void CEnvVolumetricFogControllerSystem::v20() {
    if (g_pVolFogEngineClient->GetEngineMode() == 2) {
        return;
    }
    if (!m_pActiveController) {
        return;
    }
    int32_t nRefreshCount = m_pActiveController->m_nForceRefreshCount;
    if (nRefreshCount > m_nLastForceRefreshCount) {
        m_nLastForceRefreshCount = nRefreshCount;
        IVolFogSceneWorld* pScene = g_pVolFogRenderSystem->GetActiveSceneWorld();
        if (pScene) {
            IVolFogResource* pFog = pScene->GetVolumetricFogResource(0);
            if (pFog) {
                pFog->ForceRefresh();
            }
        }
    }
    VolFog_UpdateActiveController(m_pActiveController);
}

// client.dll:0x288150 (47 B)
void CEnvVolumetricFogControllerSystem::GameShutdown(const EventGameShutdown_t& msg) {
    StopListeningForAllEvents();
}

// client.dll:0x288180 (131 B)
void CEnvVolumetricFogControllerSystem::FireGameEvent(IGameEvent* pEvent) {
    VolFog_Stricmp(pEvent->GetName(), "player_teleport_finish");
    if (VolFog_Stricmp(pEvent->GetName(), "game_newmap") == 0) {
        VolFog_ForceRefreshSceneFog();
    }
}

// src: str "EnvVolumetricFogControllerSystem" (CGameSystemStaticFactory record client.dll:0x10aa578, whose
// actual-global field 0x10aa590 points at the instance 0x10aa540); atexit destructor client.dll:0xc72c40 (106 B).
// guess: global name g_EnvVolumetricFogControllerSystem (from the factory string).
CEnvVolumetricFogControllerSystem g_EnvVolumetricFogControllerSystem;
