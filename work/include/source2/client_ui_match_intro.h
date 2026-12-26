#pragma once
// src: RTTI (.?AVCDAC_UI_Match_Intro@@ in client.dll:0x185080)
// Canonical Source 2 CDAC_UI_Match_Intro header (reads gameeventmanager.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "gameeventmanager.h"
#include "panorama_panel2d.h"

class IMatchIntroPanelItem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10();
    virtual void Release(); // slot 11 (+0x58)
};

class CDAC_UI_Match_Intro : public panorama::CPanel2D {
public:
    CDAC_UI_Match_Intro(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x184e80
    virtual ~CDAC_UI_Match_Intro() override; // src: client.dll:0x185080

    bool OnMatchIntroFinish(); // src: client.dll:0x185bf0 event "DACMatchIntroFinish"

    bool OnShowEndingScreen(); // src: client.dll:0x185d10 event "DACShowEndingScreen"

    void ShowOutroPlayers(); // src: client.dll:0x1854e0; guess: name
    void ShowOutroBots(); // src: client.dll:0x185fb0; guess: name (fills the profiles of the bots, only in the game mode 8)
    void HideIntro(); // src: client.dll:0x185180; guess: name (drops the classes "FadeOut" of the hud and "HoldMatchIntro")

    int32_t m_nPlayerWaitCount;                           // +0x20 guess: name; "DACMatchIntroFinish" events sent while players are missing
    bool m_bEnding;                                       // +0x24 guess: name; set by the handler of "DACShowEndingScreen" (0x185d10)
    CUtlVectorMemAlloc<IMatchIntroPanelItem*> m_vecItems; // +0x28..+0x40
    uint64_t m_nTail40;                                   // +0x40..+0x48
};
static_assert(offsetof(CDAC_UI_Match_Intro, m_vecItems) == 0x28, "CDAC_UI_Match_Intro::m_vecItems");
static_assert(sizeof(CDAC_UI_Match_Intro) == 0x48, "CDAC_UI_Match_Intro size");
