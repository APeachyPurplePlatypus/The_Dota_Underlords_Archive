// src: disasm server.dll:0xb0cd60 / client.dll:0xa3fab0 (784 B x2); str "actors", "name", "faceposermodel", "active",
//      "channels", "events". guess: class and method names, except where the public SDK has them.

#include "source2/choreo_scene_loaders.h"

void CChoreoSceneKV3Loader::LoadActors(KeyValues3* pRoot) {
    KeyValues3* pActors = pRoot->FindMemberStatic(0x6aa6db43, "actors");
    if (!pActors) {
        return;
    }

    int nActors = pActors->GetArrayElementCount();
    if (nActors == 0) {
        return;
    }

    for (int i = 0; i < nActors; i++) {
        KeyValues3* pActorKV = pActors->GetArrayElementChecked(i);
        CChoreoActor* pActor = m_pScene->AllocActor();
        pActor->SetName(pActorKV->GetMemberStringRaw(CKV3MemberName(0x70e8f456, "name"), ""));
        pActor->SetFacePoserModelName(pActorKV->GetMemberStringRaw(CKV3MemberName(0x326bdb7d, "faceposermodel"), ""));
        pActor->SetActive(pActorKV->GetMemberBool(CKV3MemberName(0x2b13ac47, "active"), true));

        KeyValues3* pChannels = pActorKV->FindMemberStatic(0x8c2e0db0, "channels");
        if (!pChannels) {
            continue;
        }

        int nChannels = pChannels->GetArrayElementCount();
        if (nChannels == 0) {
            continue;
        }

        for (int j = 0; j < nChannels; j++) {
            KeyValues3* pChannelKV = pChannels->GetArrayElementChecked(j);
            CChoreoChannel* pChannel = m_pScene->AllocChannel();
            pChannel->SetName(pChannelKV->GetMemberStringRaw(CKV3MemberName(0x70e8f456, "name"), ""));
            pChannel->SetActive(pChannelKV->GetMemberBool(CKV3MemberName(0x2b13ac47, "active"), true));

            KeyValues3* pEvents = pChannelKV->FindMemberStatic(0xbeac1ecc, "events");
            if (pEvents) {
                for (int k = 0; k < pEvents->GetArrayElementCount(); k++) {
                    KeyValues3* pEventKV = pEvents->GetArrayElementChecked(k);
                    LoadEvent(pEventKV, pActor, pChannel);
                }
            }

            if (pActor) {
                pActor->AddChannel(pChannel);
                pChannel->SetActor(pActor);
            }
        }
    }
}
