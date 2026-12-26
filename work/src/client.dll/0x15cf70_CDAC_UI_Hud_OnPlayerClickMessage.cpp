// src: RTTI (.?AVCDAC_UI_Hud@@ in client.dll, ctor 0x14e700, handler registered at 0x1500ac)
//      event "DACPlayerClickMessage" (0x10a8ca0), client.dll:0x15cf70 (69 B)

#include "dac_gamemessages.pb.h"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/mathlib_types.h"

extern void HandlePlayerClickEffect(
    CDAC_UI_Hud* pHud,
    bool bLocal,
    uint32_t unSourcePlayerSlot,
    uint32_t unTargetPlayerSlot,
    const Vector& vecPos); // src: client.dll:0x64f600; guess: name

// src: str - event "DACPlayerClickMessage" handler on CDAC_UI_Hud (client.dll:0x15cf70)
bool CDAC_UI_Hud_OnPlayerClickMessage(CDAC_UI_Hud* pHud, const CMsgServerToClientClickMsg& msg) {
    Vector vecPos = { msg.click_x(), msg.click_y(), msg.click_z() };
    HandlePlayerClickEffect(pHud, false, msg.source_player_slot(), msg.target_player_slot(), vecPos);
    return true;
}
