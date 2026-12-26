#pragma once
// CUI_ContextMenuManager (client UI library) and its game subclass CDAC_UI_ContextMenuManager (client.dll).
// src: RTTI .?AVCUI_ContextMenuManager@@ (vtable client.dll:0xebd2a8; bases CPanel2D, IUIPanelClient), factory
//      client.dll:0x93b670 (0x20 bytes); RTTI .?AVCDAC_UI_ContextMenuManager@@ (vtable client.dll:0xd1bc88),
//      destructor client.dll:0x11a230.
// p3 2026-11-28: was a stand-in (filler base CDAC_UI_ContextMenuMgrBase, private 46-slot engine interface, private
// delegate / event-symbol structs); now on the canonical CPanel2D / IUIEngine.
#include <stddef.h>
#include <stdint.h>
#include "tier0_memalloc.h"
#include "panorama_event.h"
#include "panorama_panel2d.h"

extern panorama::CPanoramaSymbol g_Event_DACShowPlayerContextMenu; // src: client.dll:0x10a8b04 (CUIPanelEvent1<uint64>)

class CUI_ContextMenuManager : public panorama::CPanel2D {
public:
    CUI_ContextMenuManager(panorama::CPanel2D* pParent, const char* pchPanelID) : panorama::CPanel2D(pParent, pchPanelID)
    {
        m_pPanel->SetHitTest(false);
    }
    bool CanShowContextMenu(const panorama::CPanelPtr<panorama::IUIPanel>& hTarget); // src: client.dll:0x93b740; guess: name
    virtual ~CUI_ContextMenuManager() override {} // deleting destructor client.dll:0x93b700
};
static_assert(sizeof(CUI_ContextMenuManager) == 0x20, "CUI_ContextMenuManager size");

class CDAC_UI_ContextMenuManager : public CUI_ContextMenuManager {
public:
    virtual ~CDAC_UI_ContextMenuManager() override; // src: client.dll:0x11a230

    // src: client.dll:0x11a2c0 (str "PersonaContextMenu", "file://{resources}/layout/dac_ui_context_menu_player.xml");
    // guess: parameter name (the 64-bit argument is decoded as a Steam id).
    bool OnShowChatLineContextMenu(const panorama::CPanelPtr<panorama::IUIPanel>& hTarget); // src: client.dll:0x11a4f0 event "DACShowChatLineContextMenu"
    bool OnShowPlayerContextMenu(const panorama::CPanelPtr<panorama::IUIPanel>& pPanel, uint64_t ulSteamID);
};
static_assert(sizeof(CDAC_UI_ContextMenuManager) == 0x20, "CDAC_UI_ContextMenuManager size");
