// server.dll:0xb11b70 (790 B): an actor and its channels in the old text form of a choreo scene
// src: public Source SDK 2013 game/shared/choreoscene.cpp (CChoreoScene::ParseActor, ParseChannel); str "faceposermodel",
//      "expecting channel got %s\n", "expecting event got %s\n"
#include <stdlib.h>

#include "source2/choreo_scene_loaders.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // imp:tier0.dll

CChoreoActor* CChoreoSceneTextLoader::ParseActor() {
    CChoreoActor* pActor = m_pScene->AllocActor();
    m_Tokenizer.GetToken(false);
    pActor->SetName(m_Tokenizer.CurrentToken());

    m_Tokenizer.GetToken(true);
    if (V_stricmp_fast(m_Tokenizer.CurrentToken(), "{"))
        m_Tokenizer.Error("expecting {");

    while (!m_Tokenizer.HasError()) {
        m_Tokenizer.GetToken(true);
        if (!V_stricmp_fast(m_Tokenizer.CurrentToken(), "}"))
            break;

        if (!V_stricmp_fast(m_Tokenizer.CurrentToken(), "channel")) {
            CChoreoChannel* pChannel = m_pScene->AllocChannel();
            m_Tokenizer.GetToken(false);
            pChannel->SetName(m_Tokenizer.CurrentToken());

            m_Tokenizer.GetToken(true);
            if (V_stricmp_fast(m_Tokenizer.CurrentToken(), "{"))
                m_Tokenizer.Error("expecting {");

            while (!m_Tokenizer.HasError()) {
                m_Tokenizer.GetToken(true);
                if (!V_stricmp_fast(m_Tokenizer.CurrentToken(), "}"))
                    break;

                if (!V_stricmp_fast(m_Tokenizer.CurrentToken(), "event")) {
                    ParseEvent(pActor, pChannel);
                } else if (!V_stricmp_fast(m_Tokenizer.CurrentToken(), "active")) {
                    m_Tokenizer.GetToken(true);
                    pChannel->SetActive(atoi(m_Tokenizer.CurrentToken()) != 0);
                } else {
                    m_Tokenizer.Error("expecting event got %s\n", m_Tokenizer.CurrentToken());
                }
            }

            if (pActor) {
                pActor->AddChannel(pChannel);
                pChannel->SetActor(pActor);
            }
        } else if (!V_stricmp_fast(m_Tokenizer.CurrentToken(), "faceposermodel")) {
            m_Tokenizer.GetToken(true);
            pActor->SetFacePoserModelName(m_Tokenizer.CurrentToken());
        } else if (!V_stricmp_fast(m_Tokenizer.CurrentToken(), "active")) {
            m_Tokenizer.GetToken(true);
            pActor->SetActive(atoi(m_Tokenizer.CurrentToken()) != 0);
        } else {
            m_Tokenizer.Error("expecting channel got %s\n", m_Tokenizer.CurrentToken());
        }
    }
    return pActor;
}
