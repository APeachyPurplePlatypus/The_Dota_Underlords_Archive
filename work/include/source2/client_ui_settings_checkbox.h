#pragma once
#include "client_settings.h"
#include "client_ui_settings_convar.h"
#include "panorama/button.h"
#include <math.h>

// src: RTTI CDAC_UI_SettingsCheckbox, secondary vtable client.dll:0xd49c88
class CDAC_UI_SettingsCheckbox : public panorama::CToggleButton, public CDAC_iConvarPanoramaSetter {
public:
    static panorama::CPanoramaSymbol GetStaticPanelType() { return s_symPanelType; } // guess: name

    bool BSetProperties(const CUtlVector<panorama::ParsedPanelProperty_t>& properties) override;
    bool OnToggleActivated() override;
    void RefreshFromConVar() override;
    ConVarRef* GetConVarRef() override;
    uint64_t GetSettingHandle() const override;
    CSplitScreenSlot GetSettingSlot() const override;

    // src: guess - factory 0x1fc850 initializes the handle and slot to -1,
    // the checked and unchecked values to 1 and 0, and both flags to false.
    ConVarRef m_ConVar;       // +0x40
    uint64_t m_nSetting;      // +0x50
    CSplitScreenSlot m_Slot;  // +0x58
    float m_flChecked;        // +0x5c
    float m_flUnchecked;      // +0x60
    bool m_bInvert;           // +0x64
    bool m_bUseFloat;         // +0x65

    static panorama::CPanoramaSymbol s_symPanelType; // src: client.dll:0x10a9434; guess: name

    bool IsCheckedValue(float value) const {
        return fabsf(value - m_flChecked) < fabsf(value - m_flUnchecked);
    }
};
static_assert(sizeof(CDAC_UI_SettingsCheckbox) == 0x68, "settings checkbox size");
