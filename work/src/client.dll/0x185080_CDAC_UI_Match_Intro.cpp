// src: RTTI (.?AVCDAC_UI_Match_Intro@@ in client.dll:0x185080)
// Reconstructed CDAC_UI_Match_Intro::~CDAC_UI_Match_Intro.

#include "../../include/source2/client_ui_match_intro.h"

static inline void ReleaseMatchIntroItems(CUtlVectorMemAlloc<IMatchIntroPanelItem*>& vec) {
    IMatchIntroPanelItem** pCur = vec.Base();
    IMatchIntroPanelItem** pEnd = pCur + vec.Count();
    for (; pCur != pEnd; ++pCur) {
        (*pCur)->Release();
    }
    vec.Purge();
}

CDAC_UI_Match_Intro::~CDAC_UI_Match_Intro() {
    ReleaseMatchIntroItems(m_vecItems);
}
