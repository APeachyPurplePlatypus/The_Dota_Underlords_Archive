// src: RTTI .?AVCDAC_UI_Party@@ (client.dll): event handlers registered by the constructor client.dll:0x1a5f40.
// Area game: --toolset 14.29.30148 --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_dac_ui_party.h"
#include "include/p10_dac_party_manager.h"

// client.dll:0x1a7530; events "DACPartyJoined", "DACPartyUpdated", "DACPartyLeft", "DACPartyInviteUpdated" and
// "DACPartyRefresh" (five handlers, one folded body)
bool CDAC_UI_Party::OnPartyJoined() {
    Refresh();
    return true;
}

bool CDAC_UI_Party::OnPartyUpdated() {
    Refresh();
    return true;
}

bool CDAC_UI_Party::OnPartyLeft() {
    Refresh();
    return true;
}

bool CDAC_UI_Party::OnPartyInviteUpdated() {
    Refresh();
    return true;
}

bool CDAC_UI_Party::OnPartyRefresh() {
    Refresh();
    return true;
}

// client.dll:0x1a7890; event "DACPartyAcceptInvite"
bool CDAC_UI_Party::OnPartyAcceptInvite(uint64_t ulPartyID) {
    GetDACPartyManager()->AcceptPartyInvite(ulPartyID);
    Refresh();
    return true;
}

// client.dll:0x1a7ce0; event "DACShowPartyCode"
bool CDAC_UI_Party::OnShowPartyCode(bool bShow) {
    hide_party_code.SetValue(!bShow);
    Refresh();
    return true;
}
