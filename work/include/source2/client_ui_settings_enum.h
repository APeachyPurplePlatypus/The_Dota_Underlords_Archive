#pragma once
// A setting shown as a row of radio buttons.
// src: RTTI .?AVCDAC_UI_SettingsEnum@@ (vtable client.dll:0xd49750, secondary 0xd499d0), factory 0x1fcfe0 (0x58 bytes)
#include "client_settings.h"
#include "client_ui_settings_convar.h"
#include "panorama/panel2d.h"
#include "panorama/panelptr.h"

namespace panorama { class CLabel; }

class CDAC_UI_SettingsEnum : public panorama::CPanel2D, public CDAC_iConvarPanoramaSetter {
public:
    static panorama::CPanoramaSymbol GetStaticPanelType() { return s_symPanelType; } // guess: name

    bool BSetProperty(panorama::CPanoramaSymbol name, const char* value) override; // src: client.dll:0x1fd240
    void RefreshFromConVar() override;                                             // src: client.dll:0x1fd3f0
    ConVarRef* GetConVarRef() override;
    uint64_t GetSettingHandle() const override;
    CSplitScreenSlot GetSettingSlot() const override;
    bool OnOptionActivated(const panorama::CPanelPtr<panorama::IUIPanel>& pPanel); // src: client.dll:0x1fd540 event "Activated"; guess: name

    ConVarRef m_ConVar;              // +0x28
    uint64_t m_nSetting;             // +0x38
    CSplitScreenSlot m_nSlot;        // +0x40
    panorama::CLabel* m_pLabel;      // +0x48 src: child id "title"
    panorama::CPanel2D* m_pOptions;  // +0x50 src: child id "values"

    static panorama::CPanoramaSymbol s_symPanelType; // src: client.dll:0x10a9438; guess: name
};
static_assert(sizeof(CDAC_UI_SettingsEnum) == 0x58, "CDAC_UI_SettingsEnum size");
