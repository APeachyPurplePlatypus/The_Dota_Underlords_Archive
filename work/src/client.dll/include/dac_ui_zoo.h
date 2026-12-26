#pragma once
// src: RTTI .?AVCDAC_UI_Zoo@@ (0x30 bytes, factory client.dll:0x242b10; layout file://{resources}/layout/dac_ui_zoo.xml).
#include "source2/client_settings_enum_dropdown.h" // panorama::CDropDown

class CDAC_UI_Zoo : public panorama::CPanel2D {
public:
    CDAC_UI_Zoo(panorama::CPanel2D* pParent, const char* pchPanelID);
    virtual ~CDAC_UI_Zoo() override {}

    bool OnZooEvent0(); // client.dll:0x242da0
    bool OnDropDownSelectionChanged(const panorama::CPanelPtr<panorama::IUIPanel>& pPanel); // client.dll:0x243a60 guess: name (from the event)
    bool OnZooEvent2(); // client.dll:0x243a00
    bool OnZooEvent3(); // client.dll:0x243e90

    bool m_bInitialized;                  // +0x20
    panorama::CDropDown* m_pHeroDropdown; // +0x28
};
static_assert(sizeof(CDAC_UI_Zoo) == 0x30, "CDAC_UI_Zoo size");
