// src: RTTI (.?AVCDAC_UI_AvatarImage@@, .?AVCDAC_UI_UserControl@@,
//            .?AV?$CCallback@VCDAC_UI_AvatarImage@@UPersonaStateChange_t@@$0A@@@ in client.dll)
//      CDAC_UI_AvatarImage callbacks registered by constructor client.dll:0x113490:
//        client.dll:0x113b40 (58 B) - OnTimerB (retry timer callback)
//        client.dll:0x114010 (71 B) - OnPersonaStateChanged (Steam persona callback)
//        client.dll:0x114140 (28 B) - OnAvatarImageShow (requests avatar if unloaded and not retrying)
//        client.dll:0x114160 (49 B) - OnAvatarImageHide (clears loaded image and resets handle)

#include <stdint.h>
#include "source2/client_dac_avatarimage.h"

enum EPersonaChange {
    k_EPersonaChangeAvatar = 0x40,
};

struct PersonaStateChange_t {
    uint64_t m_ulSteamID;
    int32_t m_nChangeFlags;
};

// src: guess - CDAC_UI_AvatarImage::OnTimerB (client.dll:0x113b40)
void CDAC_UI_AvatarImage_OnTimerB(CDAC_UI_AvatarImage* pSelf) {
    if (pSelf->m_bRetryEnabled && pSelf->m_pImage) {
        pSelf->m_pImage->SetImage(nullptr);
        pSelf->m_nAvatarHandle = -1;
        pSelf->m_TimerA.Cancel();
    }
}

// src: RTTI PersonaStateChange_t callback registered in client.dll:0x113490 (client.dll:0x114010)
void CDAC_UI_AvatarImage_OnPersonaStateChanged(CDAC_UI_AvatarImage* pSelf, const PersonaStateChange_t* pParam) {
    if (pParam->m_ulSteamID == pSelf->m_steamID.ConvertToUint64() &&
        (pParam->m_nChangeFlags & k_EPersonaChangeAvatar) != 0 &&
        pSelf->m_pImage) {
        pSelf->m_pImage->SetImage(nullptr);
        pSelf->m_nAvatarHandle = -1;
        pSelf->m_bRequested = false;
        pSelf->m_TimerA.Cancel();
    }
}

// src: guess - CDAC_UI_AvatarImage panel event handler registered at client.dll:0x113674 (client.dll:0x114140)
bool CDAC_UI_AvatarImage_OnRequestAvatarIfUnloaded(CDAC_UI_AvatarImage* pSelf) {
    if (pSelf->m_nAvatarHandle == -1 && !pSelf->m_bRetryEnabled) {
        pSelf->RequestAvatarImage();
    }
    return true;
}

// src: guess - CDAC_UI_AvatarImage panel event handler registered at client.dll:0x1136ad (client.dll:0x114160)
bool CDAC_UI_AvatarImage_OnClearAvatarImage(CDAC_UI_AvatarImage* pSelf) {
    if (pSelf->m_pImage) {
        pSelf->m_pImage->SetImage(nullptr);
        pSelf->m_nAvatarHandle = -1;
        pSelf->m_TimerA.Cancel();
    }
    return true;
}
