// server.dll:0xb13e20 (710 B), 0xb11b70 (790 B): the top level and the actors of the old text form of a choreo scene
// src: public Source SDK 2013 game/shared/choreoscene.cpp (CChoreoScene::ParseFromBuffer, ParseActor, ParseChannel);
//      strings "actor", "mapname", "fps", "snap", "ignorePhonemes", "scene_ramp", "scalesettings", "faceposermodel"
#include <stdlib.h>
#include <string.h>

#include "source2/choreo_scene_loaders.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // imp:tier0.dll

enum { MIN_SCENE_FPS = 10, MAX_SCENE_FPS = 240 }; // public SDK sceneentity / choreoscene.cpp: fps is clamped. guess: names

bool CChoreoSceneTextLoader::ParseFromBuffer(const char* pszFileName) {
    m_pScene->SetOptionalFlag179(false);
    m_Tokenizer.SetFilename(pszFileName);
    m_pScene->SetFileName(pszFileName);

    while (!m_Tokenizer.HasError()) {
        if (!m_Tokenizer.GetToken(true))
            break;
        if (static_cast<int>(strlen(m_Tokenizer.CurrentToken())) <= 0)
            break;

        if (!V_stricmp_fast(m_Tokenizer.CurrentToken(), "event")) {
            ParseEvent(nullptr, nullptr);
        } else if (!V_stricmp_fast(m_Tokenizer.CurrentToken(), "actor")) {
            ParseActor();
        } else if (!V_stricmp_fast(m_Tokenizer.CurrentToken(), "mapname")) {
            m_Tokenizer.GetToken(true);
            m_pScene->SetMapname(m_Tokenizer.CurrentToken());
        } else if (!V_stricmp_fast(m_Tokenizer.CurrentToken(), "fps")) {
            m_Tokenizer.GetToken(true);
            int nFPS = atoi(m_Tokenizer.CurrentToken());
            m_pScene->SetSceneFPS(nFPS > MAX_SCENE_FPS ? MAX_SCENE_FPS : nFPS < MIN_SCENE_FPS ? MIN_SCENE_FPS : nFPS);
        } else if (!V_stricmp_fast(m_Tokenizer.CurrentToken(), "snap")) {
            m_Tokenizer.GetToken(true);
            m_pScene->SetUsingFrameSnap(!V_stricmp_fast(m_Tokenizer.CurrentToken(), "on"));
        } else if (!V_stricmp_fast(m_Tokenizer.CurrentToken(), "ignorePhonemes")) {
            m_Tokenizer.GetToken(true);
            m_pScene->SetIgnorePhonemes(!V_stricmp_fast(m_Tokenizer.CurrentToken(), "on"));
        } else if (!V_stricmp_fast(m_Tokenizer.CurrentToken(), "scene_ramp")) {
            ParseRamp(&m_pScene->m_SceneRamp);
        } else if (!V_stricmp_fast(m_Tokenizer.CurrentToken(), "scalesettings")) {
            ParseScaleSettings();
        } else {
            m_Tokenizer.Error("%s: unexpected token %s\n", m_pScene->GetFilename(), m_Tokenizer.CurrentToken());
            break;
        }
    }

    m_pScene->ReconcileTags();
    return true;
}
