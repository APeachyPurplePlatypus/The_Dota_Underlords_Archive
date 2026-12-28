#pragma once
// The generic message popup and the question popup of the client.
#include "client_ui_active_popup_manager.h"

// guess: type and names. One-byte item style index, passed by value; every translation unit has its own 0xff constant in
// .rdata (client.dll:0xecfb91, 0xecfb92), which a plain integer constant would not leave behind.
struct EconStyleIndex_t {
    constexpr EconStyleIndex_t(uint8_t unValue) : m_unValue(unValue) {}
    uint8_t m_unValue;
};
const EconStyleIndex_t INVALID_ECON_STYLE_INDEX(0xff);

class CEconItemImageSource; // guess: name. 16-byte item description that EconItemImage (client.dll:0x93c490) copies

// Creates a CUI_Popup_Generic ("ConfirmUseTool") with one "#UI_OK" button and shows it.
void ShowMessagePopup(CUI_PopupManager* pManager, const char* pchTitle, const char* pchMessage,
                      const CEconItemImageSource* pItem = nullptr,
                      EconStyleIndex_t unStyle = INVALID_ECON_STYLE_INDEX); // src: client.dll:0x942360 guess: name

// Asks "#UI_Yes" or "#UI_No" and waits, in a job, for the answer.
bool BYldPromptYesNo(CUI_PopupManager* pManager, const char* pszTitle, const char* pszMessage); // src: client.dll:0x942210 guess: name, after the panel id
