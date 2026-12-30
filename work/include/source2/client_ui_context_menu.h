#pragma once
// The base classes of the context menus (client.dll).
// src: RTTI .?AVCContextMenu@panorama@@ (constructor client.dll:0xb64840, destructor 0xb64900) and .?AVCUI_ContextMenu_Base@@
//      (vtable 0xebd020; constructor expanded in 0x11a4f0 and 0x11aaa0, str "Contents", context_menu_base.xml)
#include <stddef.h>
#include <stdint.h>

#include "panorama/panel2d.h"
#include "panorama/panelptr.h"

namespace panorama {
class CButton;

class CContextMenu : public CPanel2D {
public:
    CContextMenu(CPanel2D* pManager, const char* pchPanelID, CPanel2D* pTarget); // src: client.dll:0xb64840; guess: parameter names
    virtual ~CContextMenu() override;                                         // src: client.dll:0xb64900
    virtual void OnLayoutTraverse(float flFinalWidth, float flFinalHeight) override; // slot 7; src: client.dll:0xb65880
    virtual void OnDismissMenu();                                             // slot 79 (+0x278); guess: name

    void SetTarget(const CPanelPtr<IUIPanel>& hTarget); // src: client.dll:0xb65a50; guess: name
    void BaseOnLayoutComplete();                        // src: client.dll:0xb65880; guess: name
    CButton* AddSimpleButton(const char* pchText, IUIEvent* pEvent);                           // src: client.dll:0xb64b30; guess: name
    bool OnContextMenuEvent(const CPanelPtr<IUIPanel>& pPanel, IUIEvent* pEvent);              // src: client.dll:0xb65600; guess: name
    bool OnContextMenuEventFromString(const CPanelPtr<IUIPanel>& pPanel, const char* pchEvent); // src: client.dll:0xb65710; guess: name

    CPanelPtr<CPanel2D> m_pTargetPanel;  // +0x20
    CPanelPtr<CPanel2D> m_pContentPanel; // +0x28
    IUIEvent* m_pDismissEvent;           // +0x30
    double m_flLastDismissTime;          // +0x38
    float m_flDismissDelay;              // +0x40 guess: name
    bool m_bNeedsReposition;             // +0x44 guess: name
};
static_assert(offsetof(CContextMenu, m_flLastDismissTime) == 0x38, "CContextMenu::m_flLastDismissTime");
static_assert(offsetof(CContextMenu, m_flDismissDelay) == 0x40, "CContextMenu::m_flDismissDelay");
static_assert(sizeof(CContextMenu) == 0x48, "CContextMenu size");

// src: RTTI .?AVCSimpleContextMenu@panorama@@ (vtable client.dll:0xcd11e0, constructor client.dll:0xb64890,
//      loads "file://{resources}/layout/contextmenu.xml")
class CSimpleContextMenu : public CContextMenu {
public:
    CSimpleContextMenu(IUIWindow* pWindow, const char* pchPanelID, CPanel2D* pTarget); // src: client.dll:0xb64890; guess: parameter names
    void AddMenuItem(const char* pchText, const char* pchEvent);                       // src: client.dll:0xb64a20; guess: name
};
static_assert(sizeof(CSimpleContextMenu) == 0x48, "CSimpleContextMenu size");
} // namespace panorama

class CUI_ContextMenu_Base : public panorama::CContextMenu {
public:
    CUI_ContextMenu_Base(panorama::CPanel2D* pManager, const char* pchPanelID, panorama::CPanel2D* pTarget)
        : panorama::CContextMenu(pManager, pchPanelID, pTarget) {
        m_pPanel->BLoadLayout("file://{resources}/layout/context_menus/context_menu_base.xml", false, false);
        panorama::IUIPanel* pContents = m_pPanel->FindChildInLayoutFile("Contents");
        m_pContents = pContents ? static_cast<panorama::CPanel2D*>(pContents->ClientPtr()) : nullptr;
    }
    virtual ~CUI_ContextMenu_Base() override {}

    panorama::CPanel2D* m_pContents; // +0x48
};
static_assert(sizeof(CUI_ContextMenu_Base) == 0x50, "CUI_ContextMenu_Base size");
