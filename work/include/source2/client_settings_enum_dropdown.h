#pragma once

// src: RTTI CDAC_UI_SettingsEnumDropDown, client.dll 0x1fda10 and 0x1fdb60.
#include "source2/tier1_containers.h"
#include "source2/client_settings.h"
#include "source2/client_ui_settings_convar.h"
#include "source2/panorama/dropdown.h"
#include "source2/tier1/utlstring.h"

class CDAC_UI_SettingsEnumDropDown : public panorama::CDropDown, public CDAC_iConvarPanoramaSetter {
public:
    static panorama::CPanoramaSymbol GetStaticPanelType() { return s_symPanelType; } // guess: name

    CDAC_UI_SettingsEnumDropDown(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x1fd7e0

    // src: client.dll:0x1fdd80, handler of the event "DropDownSelectionChanged"; guess: name
    bool OnSelectionChanged(const panorama::CPanelPtr<panorama::IUIPanel>& pPanel);
    bool BSetProperty(panorama::CPanoramaSymbol symName, const char* value) override;
    void RefreshFromConVar() override;
    ConVarRef* GetConVarRef() override;
    uint64_t GetSettingHandle() const override;
    CSplitScreenSlot GetSettingSlot() const override;

    ConVarRef m_ConVar;      // +0x50
    uint64_t m_nSetting;     // +0x60
    CSplitScreenSlot m_Slot; // +0x68

    static panorama::CPanoramaSymbol s_symPanelType; // src: client.dll:0x10a943c; guess: name
};
static_assert(sizeof(CDAC_UI_SettingsEnumDropDown) == 0x70, "settings dropdown size");
