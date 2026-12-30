#pragma once
// src: RTTI .?AVCDAC_UI_Popup_Map_Challenge@@, constructor client.dll:0x1c5e40 (id "PopupMapChallenge", layout
//      dac_ui_popup_map_challenge.xml); child names from the ids the constructor looks up.
#include "client_dac_streetfight_id.h"
#include "panorama_event_arglist_types.h"
#include <stddef.h>
#include <stdint.h>

#include "client_ui_popup.h"
#include "dac_shareddefs.h"

class CDAC_UI_Popup_Map_Challenge : public CUI_Popup {
public:
    bool OnLaunchSelectedPuzzle(); // src: guess - registered at client.dll:0x1c5f0d
    bool OnLaunchSelectedStreetfight(); // src: client.dll:0x1c8740 event "DACLaunchSelectedChallengeStreetFight"

    uint16_t m_nChallengeID;                    // +0x58 guess: name (0x1c61e0 stores the shown challenge)
    DACPuzzleID_t m_nPuzzleID;                  // +0x5c guess: name
    UnderlordID_t m_nUnderlordID;               // +0x60 second argument of the "DACLaunchStreetfight" event
    DACStreetfightID_t m_nStreetfightID;        // +0x64 first argument of the "DACLaunchStreetfight" event
    void* m_pUnk68;                             // +0x68 not read yet
    panorama::CPanel2D* m_pChallengeDescription; // +0x70 child "ObjectiveDescription" or "ChallengeDescription"
    panorama::CPanel2D* m_pUnk78;               // +0x78 the other one
    panorama::CPanel2D* m_pModeRestrictionLabel; // +0x80 child "ModeRestrictionLabel"
    panorama::CPanel2D* m_pChallengeImagePanel; // +0x88 child "ChallengeImagePanel"
    panorama::CPanel2D* m_pPuzzleHistogram;     // +0x90 child "PuzzleHistogram"
    int32_t m_nUnk98;                           // +0x98 zeroed by the constructor
};
static_assert(offsetof(CDAC_UI_Popup_Map_Challenge, m_nUnderlordID) == 0x60, "CDAC_UI_Popup_Map_Challenge::m_nUnderlordID");
static_assert(offsetof(CDAC_UI_Popup_Map_Challenge, m_nStreetfightID) == 0x64, "CDAC_UI_Popup_Map_Challenge::m_nStreetfightID");
static_assert(offsetof(CDAC_UI_Popup_Map_Challenge, m_nUnk98) == 0x98, "CDAC_UI_Popup_Map_Challenge::m_nUnk98");
