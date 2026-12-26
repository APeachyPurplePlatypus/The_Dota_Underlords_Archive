#pragma once
// The base classes of the context menus (client.dll).
// src: RTTI .?AVCContextMenu@panorama@@ (constructor client.dll:0xb64840, destructor 0xb64900) and .?AVCUI_ContextMenu_Base@@
//      (vtable 0xebd020; constructor expanded in 0x11a4f0 and 0x11aaa0, str "Contents", context_menu_base.xml)
#include <stddef.h>
#include <stdint.h>

#include "panorama/panel2d.h"
#include "panorama/panelptr.h"

namespace panorama {
class CContextMenu : public CPanel2D {
public:
    CContextMenu(CPanel2D* pManager, const char* pchPanelID, CPanel2D* pTarget); // src: client.dll:0xb64840; guess: parameter names
    virtual ~CContextMenu() override;                                         // src: client.dll:0xb64900

    void SetTarget(const CPanelPtr<IUIPanel>& hTarget); // src: client.dll:0xb65a50; guess: name
    void BaseOnLayoutComplete();                        // src: client.dll:0xb65880; guess: name

    uint64_t m_aUnk20[5]; // +0x20 not read yet
};
static_assert(sizeof(CContextMenu) == 0x48, "CContextMenu size");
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
