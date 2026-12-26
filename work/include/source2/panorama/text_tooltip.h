#pragma once
// panorama::CTextTooltip, a tooltip with one label (panorama.lib inside client.dll).
// src: RTTI .?AVCTextTooltip@panorama@@ (constructors client.dll:0xb758b0, 0xb759a0; sizeof 0x38 from its new expressions).
#include "source2/panorama_tooltip_base.h"



namespace panorama {

class CTextTooltip : public CTooltip {
public:
    CTextTooltip(IUIWindow* pWindow, const char* pchID, bool bUnk); // src: client.dll:0xb759a0; guess: name of bUnk
    void SetText(const char* pchText, int nTextType);               // src: client.dll:0xb763b0 (slot 79 of the label) guess: name

    CLabel* m_pText; // +0x30 guess: name
};
static_assert(sizeof(CTextTooltip) == 0x38, "CTextTooltip size");

} // namespace panorama
