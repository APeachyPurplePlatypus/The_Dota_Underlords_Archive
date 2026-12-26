// src: disasm server.dll:0xb0a6e0 / client.dll:0xa3d430 (647 B x2); public Source SDK choreoactor.cpp
//      (CChoreoActor::RestoreFromBuffer). guess: CChoreoSceneBinaryLoader class and method names.

#include "source2/choreo_binary_loader.h"

bool CChoreoSceneBinaryLoader::RestoreActor(int version, CUtlBuffer& buf, CChoreoActor* pActor) {
    pActor->SetName(m_pStrings->GetString(buf.GetInt()).Get());

    int nChannels = buf.GetUnsignedChar();
    for (int i = 0; i < nChannels; i++) {
        CChoreoChannel* c = m_pScene->AllocChannel();
        c->SetName(m_pStrings->GetString(buf.GetInt()).Get());

        int nEvents = buf.GetUnsignedChar();
        for (int j = 0; j < nEvents; j++) {
            CChoreoEvent* e = m_pScene->AllocEvent();
            if (!RestoreEvent(version, buf, e)) {
                return false;
            }
            c->AddEvent(e);
            e->SetChannel(c);
            e->SetActor(pActor);
        }

        c->SetActive(buf.GetChar() == 1);
        pActor->AddChannel(c);
        c->SetActor(pActor);
    }

    pActor->SetActive(buf.GetChar() == 1);
    return true;
}
