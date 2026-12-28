#pragma once

// src: RTTI CDAC_UI_SettingsEnumDropDown, client.dll 0x1fda10 and 0x1fdb60.
#include "source2/tier1_containers.h"
#include "source2/client_settings.h"
#include "source2/client_ui_settings_convar.h"
#include "source2/panorama/panel2d.h"
#include "source2/tier1/utlstring.h"

namespace panorama {
class CDropDownMenu : public CPanel2D {
public:
    CDropDownMenu(CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0xb5e090

    void OnShow();                                             // src: client.dll:0xb603a0; guess: name
    void CloseMenu(bool bSelected);                            // src: client.dll:0xb5f960; guess: name
    bool OnOptionEvent(const CPanelPtr<IUIPanel>& pPanel);     // src: client.dll:0xb5f380; guess: name
    void SetSelected(const char* pchID);                       // src: client.dll:0xb607f0; guess: name

    CPanel2D* m_pOwnerDropDown;
    CPanel2D* m_pSelectedOption;
    bool m_bScrollToSelected;
};

// src: RTTI panorama::CDropDown, selection fields used by 0xb602e0.
class CDropDown : public CPanel2D {
public:
    CDropDown(CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0xb5dcf0
    bool BSetProperty(CPanoramaSymbol symName, const char* value) override; // src: client.dll:0xb5e660
    void OnInitializedFromLayout() override; // src: client.dll:0xb5fdf0

    // Handlers for all drop-downs, registered by the first constructor. guess: names
    bool OnDropDownHidden(const CPanelPtr<CPanel2D>& pPanel);           // src: client.dll:0xb5f560 event "Activated"
    bool OnMenuEventB(const CPanelPtr<IUIPanel>& pPanel);        // src: client.dll:0xb5ee70 event symbol 0x104cde4
    bool OnMenuEventC(const CPanelPtr<IUIPanel>& pPanel);        // src: client.dll:0xb5f750 event symbol 0x104c1a4
    bool OnMenuEventD(const CPanelPtr<IUIPanel>& pPanel);        // src: client.dll:0xb5eec0 event symbol 0x104cde8
    bool OnMenuEventE(const CPanelPtr<IUIPanel>& pPanel);        // src: client.dll:0xb5f100 event symbol 0x104cdec

    // src: guess - resolve a copy of the menu handle, invalidating it on lookup failure.
    static CDropDownMenu* ResolveMenu(CPanelPtr<CDropDownMenu>& menu) {
        if (menu.m_Handle == g_InvalidPanelHandle || !g_pUIEngine)
            return nullptr;
        IUIPanel* panel = g_pUIEngine->GetPanelPtr(menu.m_Handle);
        if (panel)
            return static_cast<CDropDownMenu*>(panel->ClientPtr());
        menu.m_Handle = g_InvalidPanelHandle;
        return nullptr;
    }

    void AddOption(CPanel2D* pOption);                // src: client.dll:0xb5e460; guess: name
    void SetSelected(const char* id, bool notify);    // src: guess - client.dll:0xb60960
    void UpdateSelection(bool notify);                // src: guess - client.dll:0xb5fae0
    void UpdateSelection(bool bNotify, bool bForce);  // src: client.dll:0xb60a20; guess: name

    CPanelPtr<CDropDownMenu> m_pDropDownMenu;
    CPanelPtr<CPanel2D> m_pOption;
    bool m_bPending;
    CUtlString m_strInitialSelection;
    CUtlString m_strSavedSelection;
};
static_assert(sizeof(CDropDown) == 0x48, "dropdown size");
}

class CDAC_UI_SettingsEnumDropDown : public panorama::CDropDown, public CDAC_iConvarPanoramaSetter {
public:
    bool BSetProperty(panorama::CPanoramaSymbol symName, const char* value) override;
    void RefreshFromConVar() override;
    ConVarRef* GetConVarRef() override;
    uint64_t GetSettingHandle() const override;
    CSplitScreenSlot GetSettingSlot() const override;

    ConVarRef m_ConVar;      // +0x50
    uint64_t m_nSetting;     // +0x60
    CSplitScreenSlot m_Slot; // +0x68
};
static_assert(sizeof(CDAC_UI_SettingsEnumDropDown) == 0x70, "settings dropdown size");
