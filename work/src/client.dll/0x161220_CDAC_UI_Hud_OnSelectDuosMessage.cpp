// src: RTTI (.?AVCDAC_UI_Hud@@ in client.dll, ctor 0x14e700, handler registered at 0x1509f0)
//      str ("DuosMessageContainer" @ 0xd2e5f0, "DuosMessageOpen" @ 0xd2e5e0)
//      client.dll:0x161220 (170 B) - CDAC_UI_Hud::OnSelectDuosMessage

#include "dac_gamemessages.pb.h"
#include "source2/client_panorama_social_hud_handlers.h"

// src: guess - CDAC_UI_Hud::OnSelectDuosMessage (client.dll:0x161220)
bool CDAC_UI_Hud_OnSelectDuosMessage(CDAC_UI_Hud* pHud, EDuosMessageType eMessageType) {
    if (pHud->m_nUnk18c == eMessageType) {
        pHud->m_nUnk18c = k_eDuosMessageType_None;
        return true;
    }

    panorama::CPanel2D* pContainer = pHud->FindChildInLayoutFile("DuosMessageContainer");
    if (pContainer) {
        pContainer->m_pPanel->RemoveClass("DuosMessageOpen");
    }

    pHud->m_nUnk18c = eMessageType;
    switch (eMessageType) {
    case k_eDuosMessageType_IWant:
    case k_eDuosMessageType_DoYouWant:
    case k_eDuosMessageType_INoLongerWant:
        break;
    default:
        pHud->SendDuosMessage(eMessageType, k_eDuosMessageTargetType_None, 0);
        pHud->m_nUnk18c = k_eDuosMessageType_None;
        break;
    }
    return true;
}
