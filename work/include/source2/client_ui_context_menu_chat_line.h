#pragma once
// src: RTTI .?AVCDAC_UI_ContextMenu_ChatLine@@ : .?AVCUI_ContextMenu_Base@@ (constructor expanded in client.dll:0x11a4f0);
//      str "EntranceAnimation" @ 0xd241b0, "ChatLineContextMenu", "CombatChatOptionsPanel"
#include "client_ui_context_menu.h"

class CDAC_UI_ContextMenu_ChatLine : public CUI_ContextMenu_Base {
public:
    CDAC_UI_ContextMenu_ChatLine(panorama::CPanel2D* pManager, panorama::CPanel2D* pTarget)
        : CUI_ContextMenu_Base(pManager, "ChatLineContextMenu", pTarget), m_bPlayEntrance(false), m_bUnk51(false) {
        RegisterEvents();
    }

    void RegisterEvents();                  // src: client.dll:0x118940; guess: name
    bool FillOptions();                     // src: client.dll:0x118a40; guess: name (false: the menu is deleted again)
    bool OnCreateDuosMessage(int nMessage); // src: client.dll:0x119600 (registered by client.dll:0x118940); guess: parameter name (not used)
    void OnLayoutComplete(void* pArg1, void* pArg2);

    bool m_bPlayEntrance; // +0x50
    bool m_bUnk51;        // +0x51 not read yet
};
static_assert(offsetof(CDAC_UI_ContextMenu_ChatLine, m_bPlayEntrance) == 0x50, "CDAC_UI_ContextMenu_ChatLine::m_bPlayEntrance");
static_assert(sizeof(CDAC_UI_ContextMenu_ChatLine) == 0x58, "CDAC_UI_ContextMenu_ChatLine size");
