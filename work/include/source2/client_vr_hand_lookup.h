#pragma once
// The hand entity of a VR avatar, by hand id and by literal hand.
// src: public Source 2 SDK CHandle::Get; expanded in client.dll:0x8794e0, 0x83897c, 0x83b01d, 0x83be80, 0x87a725, 0x8a0e42.
#include "source2/client_entity_handle_lookup.h"
#include "source2/client_prop_hmd_avatar.h"

// The body of the server's script function CPropHMDAvatar::ScriptGetVRHand (server.dll:0x9169f0). guess: name
inline C_PropVRHand* GetVRHand(const C_PropHMDAvatar* pAvatar, int nHandID) {
    if (nHandID >= 0 && nHandID < 4)
        return static_cast<C_PropVRHand*>(ClientEntityFromHandle(pAvatar->m_hVRControllers[nHandID]));
    return nullptr;
}

// guess: name
inline C_PropVRHand* GetLiteralHand(const C_PropHMDAvatar* pAvatar, int nLiteralHand) {
    return GetVRHand(pAvatar, pAvatar->GetLiteralControllerSlot(nLiteralHand));
}
