// src: RTTI (.?AVCSceneEntity@@ in server.dll, vtable slot 252; script binding at 0x939db0);
//      choreo_scene.h (CChoreoScene::FindStopTime, server.dll:0xb067d0);
//      server_engine_dac_concommands.h (ISceneFileCache::GetSceneSummary, slot 13).
// Reconstructed Source 2 server CSceneEntity::EstimateLength (server.dll:0x93de00, 131 B, chained).
// Compiled with canonical /GL LTCG (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include)
// so MSVC schedules the g_pSceneFileCache vtable load ahead of the SceneSummary_t zero stores (server.dll:0x93de42).

#include "source2/server_engine_dac_concommands.h"
#include "source2/choreo_scene.h"

static unsigned GetSceneDurationMS(const char* filename) {
    using namespace ServerEngineCmdDetail;
    SceneSummary_t summary;
    if (g_pSceneFileCache->GetSceneSummary(filename, summary)) {
        return summary.m_nDurationMS;
    }
    return 0;
}

// server.dll:0x93de00 (131 B, chained: 0x93de00 + 0x93de30 + 0x93de7a)
float CSceneEntity::EstimateLength() {
    if (!m_pScene) {
        return GetSceneDurationMS(m_iszSceneFile.String()) * 0.001f;
    }
    return m_pScene->FindStopTime();
}
