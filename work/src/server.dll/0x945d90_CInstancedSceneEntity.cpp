// src: public Source SDK game/server/sceneentity.cpp CSceneEntity::OnLoaded, CInstancedSceneEntity::OnLoaded; RTTI slot 210 of both.
#include "source2/choreo_scene.h"
#include "source2/server_instanced_scene.h"

extern int32_t g_nSceneFlushCounter; // src: server.dll:0x11e1230; guess: name

// server.dll:0x93eb90 (116 B)
void CSceneEntity::OnLoaded() {
    m_bMultiplayer = gpGlobals->m_nMaxClients > 1;
    m_nSceneFlushCounter = g_nSceneFlushCounter;
}

// server.dll:0x945d90 (117 B)
void CInstancedSceneEntity::OnLoaded() {
    CSceneEntity::OnLoaded();

    if (m_pScene)
        m_pScene->SetBackground(m_bIsBackground);
}
