// src: RTTI .?AVCDAC_UI_Friend@@ (client.dll): event handlers registered by the constructor client.dll:0x141dd0
//      (events "DACFriendStatusChanged"; "DACPartyUpdated", "DACPartyLeft", "DACPartyJoined").
// Area game: --toolset 14.29.30148 --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_dac_ui_friend.h"

// client.dll:0x142050; event "DACFriendStatusChanged"
bool CDAC_UI_Friend::OnFriendStatusChanged(CSteamID steamID) {
    if (steamID == m_steamID)
        UpdatePartyStatus();
    return false;
}

// client.dll:0x142070; events "DACPartyUpdated", "DACPartyLeft", "DACPartyJoined"
bool CDAC_UI_Friend::OnPartyChanged() {
    UpdatePartyStatus();
    return false;
}
