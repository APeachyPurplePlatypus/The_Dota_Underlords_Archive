#pragma once
// src: RTTI (.?AVCUI_Popup_CustomLayout@@, .?AVCPanel2D@panorama@@ in client.dll:0x93f430)
//      imp:tier0.dll!V_stricmp_fast
//      str "popupbackground" @ 0xebdd90, "none" @ 0xd1bf00, "dim" @ 0xebddd4, "blur" @ 0xd00c8c
// Canonical Source 2 CUI_Popup_CustomLayout header (reads panorama_panel2d.h read-only).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "panorama_panel2d.h"

extern "C" __declspec(dllimport) int32_t V_stricmp_fast(const char* s1, const char* s2);

class CUIPopupCustomLayoutBase : public panorama::CPanel2D {
public:
    bool BSetPropertyBase(panorama::CPanoramaSymbol symName, const char* pszValue); // src: client.dll:0xaf6260
};

class CUI_Popup_CustomLayout : public CUIPopupCustomLayoutBase {
public:
    uint8_t m_Opaque20[0x30]; // +0x20..+0x50 // RULE-EXCEPTION: filler-member, opaque popup layout fields before m_nBackgroundMode (+0x50)
    int32_t m_nBackgroundMode; // +0x50

    bool BSetProperty(panorama::CPanoramaSymbol symName, const char* pszValue); // src: client.dll:0x93f430
};
static_assert(offsetof(CUI_Popup_CustomLayout, m_nBackgroundMode) == 0x50, "CUI_Popup_CustomLayout::m_nBackgroundMode");
