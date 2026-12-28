#pragma once
// A setting shown as a slider with a title and a value label.
// src: RTTI .?AVCDAC_UI_SettingsSlider@@ (vtable client.dll:0xd50af8, secondary 0xd50ad0), factory 0x20cd90 (0x78 bytes)
#include "client_settings.h"
#include "client_ui_settings_convar.h"
#include "panorama/panel2d.h"

namespace panorama {
class CLabel;
class CSlider;
}

class CDAC_UI_SettingsSlider : public panorama::CPanel2D, public CDAC_iConvarPanoramaSetter {
public:
    static panorama::CPanoramaSymbol GetStaticPanelType() { return s_symPanelType; } // guess: name

    bool BSetProperty(panorama::CPanoramaSymbol name, const char* value) override; // src: client.dll:0x20cfc0
    void RefreshFromConVar() override;                                             // src: client.dll:0x20d7b0
    ConVarRef* GetConVarRef() override;
    uint64_t GetSettingHandle() const override;
    CSplitScreenSlot GetSettingSlot() const override;

    // src: guess - text and display properties in 0x20cfc0 and formatting in 0x20d4b0.
    panorama::CLabel* m_pTitle;      // +0x28 src: child id "Title"
    panorama::CLabel* m_pValueLabel; // +0x30 src: child id "Value"
    panorama::CSlider* m_pSlider;    // +0x38 src: child id "Slider"
    ConVarRef m_ConVar;              // +0x40
    uint64_t m_nSetting;             // +0x50
    int m_nSettingType;              // +0x58
    CSplitScreenSlot m_Slot;         // +0x5c
    float m_flMin;                   // +0x60
    float m_flMax;                   // +0x64
    float m_flMinDisplayPercentage;  // +0x68
    float m_flValue100Percent;       // +0x6c
    bool m_bPercentage;              // +0x70
    bool m_bInvert;                  // +0x71
    bool m_bDisableIfOutOfRange;     // +0x72
    bool m_bOutOfRange;              // +0x73
    int m_nDisplayPrecision;         // +0x74

    static panorama::CPanoramaSymbol s_symPanelType; // src: client.dll:0x10a94c8; guess: name
};
static_assert(sizeof(CDAC_UI_SettingsSlider) == 0x78, "CDAC_UI_SettingsSlider size");
