// src: RTTI .?AVCInstancedSceneEntity@@ slot 252; Source SDK game/server/sceneentity.cpp CSceneEntity::EstimateLength,
//      GetSceneDuration and CInstancedSceneEntity::EstimateLength (the delay before the scene is added).
// Link-time group of one member (work/briefs/COMMON.md "Link-time (LTCG) groups"), like the recorded base function
// server.dll:0x93de00. The object build differs by one instruction position: the load of the scene file cache's vtable
// pointer comes after the zero stores of the summary instead of before them.
#include "source2/server_instanced_scene.h"
#include "source2/choreo_scene.h"
#include "source2/server_engine_dac_concommands.h"

// The form of the recorded base function (work/src/tus/server_scene_entity_estimate_length.cpp).
inline unsigned GetSceneDurationMS(const char* pszFilename) {
    using namespace ServerEngineCmdDetail;
    SceneSummary_t summary;
    if (g_pSceneFileCache->GetSceneSummary(pszFilename, summary))
        return summary.m_nDurationMS;
    return 0;
}

// CSceneEntity::EstimateLength (server.dll:0x93de00), expanded in the derived override. guess: name
inline float SceneLength(CSceneEntity* pScene) {
    if (!pScene->m_pScene)
        return GetSceneDurationMS(pScene->m_iszSceneFile.String()) * 0.001f;
    return pScene->m_pScene->FindStopTime();
}

// server.dll:0x945ce0 (161 B)
float CInstancedSceneEntity::EstimateLength() {
    return SceneLength(this) + GetPreDelay();
}
