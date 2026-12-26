#pragma once
// src: RTTI .?AVCDAC_UI_Popup_RankUp@@ (vtable client.dll:0xd41458), constructed at client.dll:0x1cdc90 (layout popup_rankup.xml)
#include "client_ui_popup.h"

class CDAC_UI_Popup_RankUp : public CUI_Popup {
public:
    bool OnChangeRank();                            // src: client.dll:0x1cda30 event "DACRankPopupChangeRank"
    bool OnTriggerParticle(const char* pszPanelID); // src: client.dll:0x1cdb10 event "DACRankPopupTriggerParticle"
};
