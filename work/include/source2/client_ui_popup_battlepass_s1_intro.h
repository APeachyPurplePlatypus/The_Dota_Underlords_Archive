#pragma once
// src: RTTI .?AVCDAC_UI_Popup_Battlepass_S1_Intro@@, constructor client.dll:0x1b2d90
//      (str "CarouselContent", "CarouselNav", "ItemPips")
#include <stddef.h>
#include <stdint.h>

#include "client_ui_popup.h"

class CDAC_UI_Popup_Battlepass_S1_Intro : public CUI_Popup {
public:
    bool OnPageSelectIncrement(int nDelta); // src: client.dll:0x1b2f50 events "PageSelect", "PageSelectIncrement"
    void UpdateSelectedPage();              // src: client.dll:0x1b2fb0; guess: name (str "SelectedPage%d")

    panorama::CPanel2D* m_pCarouselContent; // +0x58 child "CarouselContent"
    panorama::CPanel2D* m_pItemPips;        // +0x60 child "ItemPips" of "CarouselNav"
    int32_t m_nSelectedPage;                // +0x68 guess: name
    panorama::CPanel2D* m_pUnk70;           // +0x70 guess: type; null in the constructor
};
static_assert(offsetof(CDAC_UI_Popup_Battlepass_S1_Intro, m_pCarouselContent) == 0x58, "m_pCarouselContent");
static_assert(sizeof(CDAC_UI_Popup_Battlepass_S1_Intro) == 0x78, "CDAC_UI_Popup_Battlepass_S1_Intro size");
