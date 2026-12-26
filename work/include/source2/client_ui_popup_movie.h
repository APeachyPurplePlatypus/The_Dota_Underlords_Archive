#pragma once
// src: RTTI (.?AVCDAC_UI_Popup_Movie@@ in client.dll:0x1c9090;
//      str "Announcer" @ 0xd3f130)
// Canonical Source 2 CDAC_UI_Popup_Movie header (client.dll).

#include <stddef.h>
#include <stdint.h>
#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "client_ui_popup.h"

class IPopupMovieAudioSystem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37();
    virtual int32_t FindSoundMixGroup(const char* pszName);           // slot 38 (+0x130)
    virtual void SetSoundMixGroupVolume(int32_t nGroup, float flVol); // slot 39 (+0x138)
};

extern IPopupMovieAudioSystem* g_pPopupMovieAudioSystem; // src: client.dll:0x111bd30

class CPopupMoviePanel {
public:
    void PausePlayback(); // src: client.dll:0xb5ce10 (removes "IsPlaying" class on panel)
};

// src: RTTI .?AVCDAC_UI_Popup_Movie@@, constructor client.dll:0x1c8f90
class CDAC_UI_Popup_Movie : public CUI_Popup {
public:
    virtual ~CDAC_UI_Popup_Movie() override; // src: client.dll:0x1c9090
    bool OnCancel(); // src: guess - pauses movie panel if not already closed (client.dll:0x1c8f70)
    bool OnMovieStopped(const panorama::CPanelPtr<panorama::IUIPanel>& hMovie); // src: client.dll:0x1c9100 (movie player event 0x104cd80); guess: name

    CPopupMoviePanel* m_pMoviePanel;  // +0x58
    panorama::IUIEvent* m_pStopEvent; // +0x60 guess: name; sent once when the movie has stopped
    bool m_bClosed;                   // +0x68
};
static_assert(offsetof(CDAC_UI_Popup_Movie, m_pMoviePanel) == 0x58, "CDAC_UI_Popup_Movie::m_pMoviePanel");
static_assert(offsetof(CDAC_UI_Popup_Movie, m_pStopEvent) == 0x60, "CDAC_UI_Popup_Movie::m_pStopEvent");
static_assert(offsetof(CDAC_UI_Popup_Movie, m_bClosed) == 0x68, "CDAC_UI_Popup_Movie::m_bClosed");
static_assert(sizeof(CDAC_UI_Popup_Movie) == 0x70, "CDAC_UI_Popup_Movie size");
