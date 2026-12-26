#pragma once
// CDAC_UI_Underlord_Picker (client.dll game UI panel), laid out by worker p8 for its single-source link-time constructor and
// factory rows.  Conventions as in p5_dac_ui_panels.h (registration helpers: p8_event_registration.h): size from the factory
// allocation, event names from the registrar stubs of the event-type globals, child-pointer names from the ids the
// constructor looks up.  A source that includes this header defines PANORAMA_GAME_INLINE_NEW first.
#include "p8_event_registration.h"
#include "p8_panel_child_lookup.h"
#include "../../../include/source2/tier1/fmtstr.h"

extern panorama::CPanoramaSymbol g_Event_DACSelectUnderlord; // src: client.dll:0x10a9620
extern panorama::CPanoramaSymbol g_Event_DACOpenUnderlordPicker; // src: client.dll:0x10a9618
extern panorama::CPanoramaSymbol g_Event_DACCloseUnderlordPicker; // src: client.dll:0x10a961c
extern panorama::CPanoramaSymbol g_Event_DACPrivatePlayerStateUpdated; // src: client.dll:0x10a8f24
extern panorama::CPanoramaSymbol g_Event_DACSelectedPlayerChanged; // src: client.dll:0x10a8f20
extern panorama::CPanoramaSymbol g_Event_DACUpdateSelectedPlayerData; // src: client.dll:0x10a8ca8
extern panorama::CPanoramaSymbol g_Event_DACDevShowUnderlordPicker; // src: client.dll:0x10a9624
extern panorama::CPanoramaSymbol g_Event_DACUnderlordPickerAllowInput; // src: client.dll:0x10a9628
extern panorama::CPanoramaSymbol g_Event_DACForceUnderlordUpdate; // src: client.dll:0x10a962c

class CDAC_UI_Underlord_Picker;
extern CDAC_UI_Underlord_Picker* g_pUnderlordPicker; // src: client.dll:0x1181850 guess: name (set by the constructor)

// src: RTTI .?AVCDAC_UI_Underlord_Picker@@ (vtable client.dll:0xd53e20), constructor 0x22b4a0, factory 0x22abd0 (0x70 bytes)
class CDAC_UI_Underlord_Picker : public panorama::CPanel2D {
public:
    CDAC_UI_Underlord_Picker(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x22b4a0
    virtual ~CDAC_UI_Underlord_Picker();

    bool OnSelectUnderlord(); // src: client.dll:0x22b830
    bool OnOpenUnderlordPicker(); // src: client.dll:0x22c7d0
    bool OnCloseUnderlordPicker(); // src: client.dll:0x22c8e0
    bool OnPrivatePlayerStateUpdated(); // src: client.dll:0x22ca60
    bool OnSelectedPlayerChanged(); // src: client.dll:0x74430 (shared "return true" body)
    bool OnUpdateSelectedPlayerData(); // src: client.dll:0x74430 (shared "return true" body)
    bool OnDevShowUnderlordPicker(bool bOpen); // src: client.dll:0x22ca70 (one event argument, stored in m_bOpen)
    bool OnUnderlordPickerAllowInput(); // src: client.dll:0x22ca50
    bool OnForceUnderlordUpdate(); // src: client.dll:0x22ca60

    void UpdateUnderlordChoices(); // src: client.dll:0x22bc30 guess: name (rebuilds the four choices; leaves at once when m_bSelectionMade)

    PlayerSlot_t m_nPlayerSlot;                // +0x20 guess: name (one-byte id written by the player-state handlers)
    panorama::CPanel2D* m_pScenePanels[4];     // +0x28 children "UnderlordScenePanel%d"
    panorama::CPanel2D* m_pSelectButtons[4];   // +0x48 children "UnderlordSelectButton%d"
    bool m_bOpen;                              // +0x68 guess: name
    bool m_bSelectionMade;                     // +0x69 guess: name
    bool m_bAllowInput;                        // +0x6a guess: name (tested by 0x22ca50, the DACUnderlordPickerAllowInput handler)
};
static_assert(offsetof(CDAC_UI_Underlord_Picker, m_bAllowInput) == 0x6a, "CDAC_UI_Underlord_Picker layout");
static_assert(sizeof(CDAC_UI_Underlord_Picker) == 0x70, "CDAC_UI_Underlord_Picker size");
