// src: RTTI .?AVCDAC_UI_Party@@ (handler registered for "DACCopyPartyCode"); the party object client.dll:0x11574b8
#include "dac_gcmessages_common.pb.h"
#include "source2/client_dac_party.h"
#include "source2/client_dac_short_code.h"
#include "include/p8_dac_ui_party.h"

extern "C" __declspec(dllimport) void Plat_SetClipboardText(const char* pszText); // src: imp:tier0.dll!Plat_SetClipboardText

// client.dll:0x1a7bd0
bool CDAC_UI_Party::OnCopyPartyCode() {
    if (const CDACParty* pParty = g_pDACParty)
        Plat_SetClipboardText(ShortCodeToString(pParty->Obj().join_code(), k_nPartyCodeLength).Get());
    return true;
}
