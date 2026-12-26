#pragma once
// src: RTTI (.?AVCDAC_Wanted_Poster_Title@@, .?AVCPanel2D@panorama@@ in client.dll:0x244d10)
//      str "customBGStyle" @ 0xd56d48
// Canonical Source 2 CDAC_Wanted_Poster_Title header (reads panorama_panel2d.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "panorama_panel2d.h"

extern bool WantedPoster_ParseInt(void* pVal, int32_t* pOut); // src: client.dll:0xb3bdc0
extern bool WantedPoster_BaseSetProperty(panorama::CPanel2D* pPanel, panorama::CPanoramaSymbol sym, void* pVal); // src: client.dll:0xaf6260

class CDAC_Wanted_Poster_Title : public panorama::CPanel2D {
public:
    int32_t m_nCustomBGStyle; // +0x20

    bool BSetProperty(panorama::CPanoramaSymbol sym, void* pVal); // src: client.dll:0x244d10
};
static_assert(offsetof(CDAC_Wanted_Poster_Title, m_nCustomBGStyle) == 0x20, "CDAC_Wanted_Poster_Title::m_nCustomBGStyle");
