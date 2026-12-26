// src: RTTI (`.?AVCLoopModeGame@@`, `.?AV?$CLoopModeFactory@VCLoopModeGame@@@@`,
//            `.?AVCLoopModeGameHostBase@@`, `.?AV?$CLoopModeFactory@VCLoopModeGameHostDAC@@@@`);
//      verified against server.dll, client.dll, and host.dll on canonical MSVC 14.29.30037 --profile valve (0 extra flags).
// Reconstructed Source 2 Translation Unit: engine/loopmodegame.cpp
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, zero `/d2`).

#include "source2/loopmodegame.h"

template <>
bool CLoopModeFactory<CLoopModeGame>::StaticInit(ILoopModeServiceFactory* pFactory) { // src: RTTI CLoopModeFactory<CLoopModeGame> (server.dll:0x768090, 123 B)
    (void)pFactory;
    COM_TimestampedLog("CLoopModeGame::StaticInit-start");
    COM_TimestampedLog("CLoopModeGame::InitAllSystems()");
    if (!InitAllGameSystems()) {
        return false;
    }
    COM_TimestampedLog("CBaseTempEntity::StaticInitTempEnts()");
    for (CBaseTempEntityListNode* p = g_pTempEntList; p != nullptr; p = p->m_pNext) {
        p->Init();
    }
    COM_TimestampedLog("CLoopModeGame::StaticInit-finish");
    return true;
}

template <>
void CLoopModeFactory<CLoopModeGame>::StaticShutdown() { // src: RTTI CLoopModeFactory<CLoopModeGame> (server.dll:0x768020, client.dll:0x7780a0, 107 B)
    for (CBaseTempEntityListNode* p = g_pTempEntList; p != nullptr; p = p->m_pNext) {
        p->Shutdown();
    }
    g_GameSystemShutdownList.ShutdownAllSystems();
    for (int i = g_nGameSystemShutdownCount - 1; i >= 0; --i) {
        uint16_t idx = g_pGameSystemShutdownOrder[i];
        g_pGameSystemArray[idx * 2]->Shutdown();
    }
}

SceneViewResult_t CLoopModeGame::AddViewsToSceneSystem(void* pWorld, void* pLayer, void* pCamera, void* pView, const SceneViewResult_t& inResult) { // src: RTTI CLoopModeGame (server.dll:0x761e80, 108 B, exact-refs)
    (void)pWorld;
    (void)pLayer;
    (void)pCamera;
    (void)pView;
    int nEnabled = g_VProfCurrentProfile.m_nEnabled;
    if (nEnabled) {
        g_VProfCurrentProfile.EnterScope("AddViewsToSceneSystem", 0, "Client Rendering", false, 4);
    }
    SceneViewResult_t result = inResult;
    if (nEnabled) {
        g_VProfCurrentProfile.ExitScope();
    }
    return result;
}

void CLoopModeGameHostBase::ShutdownHost() { // src: RTTI CLoopModeGameHostBase (host.dll:0x1e47b0, 38 B, exact-refs)
    if (m_pPrereq) {
        m_pPrereq->Release();
        m_pPrereq = nullptr;
    }
}

template <>
CLoopModeGameHostDAC* CLoopModeFactory<CLoopModeGameHostDAC>::CreateLoopMode() { // src: RTTI CLoopModeFactory<CLoopModeGameHostDAC> (host.dll:0x1e4820, 58 B, exact-refs)
    return new CLoopModeGameHostDAC();
}
