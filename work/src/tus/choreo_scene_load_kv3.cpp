// src: disasm server.dll:0xb0edc0 / client.dll:0xa41b10 (629 B x2): fills a CChoreoScene from its KeyValues3 form; the key
//      names are strings of the module. guess: class and method names, except where the public SDK has them

#include "source2/choreo_scene_loaders.h"

bool CChoreoSceneKV3Loader::LoadScene(KeyValues3* pRoot) {
    if (KeyValues3* pEvents = pRoot->FindMemberStatic(0xbeac1ecc, "events")) {
        int nEvents = pEvents->GetArrayElementCount();
        for (int i = 0; i < nEvents; i++) {
            LoadEvent(pEvents->GetArrayElementChecked(i), nullptr, nullptr);
        }
    }

    LoadActors(pRoot);

    m_pScene->SetMapname(pRoot->GetMemberStringRaw(CKV3MemberName(0x111833ab, "mapname"), ""));
    m_pScene->SetSceneFPS(pRoot->GetMemberInt(CKV3MemberName(0x91a5b6c1, "fps"), 60));
    m_pScene->SetUsingFrameSnap(pRoot->GetMemberBool(CKV3MemberName(0xfac77e59, "snap"), false));
    m_pScene->SetIgnorePhonemes(pRoot->GetMemberBool(CKV3MemberName(0x45f63b0e, "ignorePhonemes"), false));

    LoadCurve(pRoot, &m_pScene->m_SceneRamp, "scene_ramp");

    if (KeyValues3* pScaleSettings = pRoot->FindMemberStatic(0x5d46441f, "scalesettings")) {
        int nSettings = pScaleSettings->GetArrayElementCount();
        for (int i = 0; i < nSettings; i++) {
            KeyValues3* pSetting = pScaleSettings->GetArrayElementChecked(i);
            const char* pszTool = pSetting->GetMemberStringRaw(CKV3MemberName(0xc68313c3, "tool"), "");
            int nTimeZoom = pSetting->GetMemberInt(CKV3MemberName(0x89af0fd4, "scale"), 0) < 0
                                ? 0
                                : pSetting->GetMemberInt(CKV3MemberName(0x89af0fd4, "scale"), 0);
            m_pScene->SetTimeZoom(pszTool, nTimeZoom);
        }
    }

    m_pScene->ReconcileTags();
    return true;
}
