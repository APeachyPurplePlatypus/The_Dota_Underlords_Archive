#pragma once

#include "client_ui_popup.h"

// src: RTTI CDAC_UI_Popup_Season1Intro, client.dll:0x1cf3d0, str "PopupSeason1Intro".
class CDAC_UI_Popup_Season1Intro : public CUI_Popup {
public:
    explicit CDAC_UI_Popup_Season1Intro(panorama::CPanel2D* pParent);
    ~CDAC_UI_Popup_Season1Intro() override;
    void Unk_80() override; // client.dll:0x1cf5e0

    panorama::IUIEvent* m_pOnCloseEvent;
    void* m_pTrailerContext; // src: guess - constructor resolves "trailer" through this object.
    void* m_pTrailer;
};
static_assert(offsetof(CDAC_UI_Popup_Season1Intro, m_pOnCloseEvent) == 0x58, "close event");
static_assert(offsetof(CDAC_UI_Popup_Season1Intro, m_pTrailerContext) == 0x60, "trailer context");
static_assert(offsetof(CDAC_UI_Popup_Season1Intro, m_pTrailer) == 0x68, "trailer");
static_assert(sizeof(CDAC_UI_Popup_Season1Intro) == 0x70, "Season 1 intro popup size");
