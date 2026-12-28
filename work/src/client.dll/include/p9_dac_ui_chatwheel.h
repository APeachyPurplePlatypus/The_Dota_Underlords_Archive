#pragma once
// CDAC_UI_ChatWheel (client.dll game UI panel, panel type "DACChatWheel", layout dac_ui_chat_wheel.xml), laid out by
// worker p9 for its single-source link-time constructor and factory rows.  Size from the factory allocation, event
// names from the event-type initialisers, child-pointer names from the layout ids the constructor looks up.
// A source that includes this header defines PANORAMA_GAME_INLINE_NEW first.
#include "p8_event_registration.h"
#include "../../../include/source2/tier1/utlvector.h"

extern panorama::CPanoramaSymbol g_Event_DACHudUpdate; // src: client.dll:0x10a8f28

// guess: names. Style-class symbols the constructor fills in ("Hidden" 0x10a8a88, "Selected" 0x10a8a8c).
extern panorama::CPanoramaSymbol g_symChatWheelHidden;   // src: client.dll:0x10a8a88 str "Hidden"
extern panorama::CPanoramaSymbol g_symChatWheelSelected; // src: client.dll:0x10a8a8c str "Selected"

// src: RTTI .?AVCDAC_UI_ChatWheel@@ (vtable client.dll:0xd1c418), constructor 0x116290, factory 0x116200 (0x80 bytes)
class CDAC_UI_ChatWheel : public panorama::CPanel2D {
public:
    CDAC_UI_ChatWheel(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x116290
    virtual ~CDAC_UI_ChatWheel();                                            // src: client.dll:0x116430

    void OnLayoutTraverse(float flWidth, float flHeight) override; // src: client.dll:0x117190 slot 7
    bool OnHudUpdate();  // src: client.dll:0x1164e0 event "DACHudUpdate"
    void Show();                 // src: client.dll:0x116f50; guess: name, after the command "dac_chat_wheel_show"
    void UpdatePhrases();        // src: client.dll:0x1176b0; guess: name (fills m_vecPhrases for the unit or the default wheel)
    void Hide();                 // src: client.dll:0x117090; guess: name, after the command "dac_chat_wheel_hide"
    int GetPhraseUnderPointer(); // src: client.dll:0x117bf0; guess: name (index into m_vecPhrases, or below 0)
    // guess: name. Last call of the constructor: reads the "chat_wheel_type" attribute (default "DefaultChatWheel")
    // and rebuilds the phrase entries.
    void BuildPhrases(); // src: client.dll:0x117970

    // guess: name and members. 16-byte phrase entry (client.dll:0x1170b6 indexes with `shl 4`; 0x117778 clears
    // a flag, a 32-bit id and a pointer).
    struct Phrase_t {
        bool m_bValid;
        int32_t m_nMessageID;
        const char* m_pszPhrase; // localization token shown as the dialog variable "phrase" (client.dll:0x117b15)
    };

    // guess: name. The one chat wheel (set by the constructor, cleared by the destructor; read by the
    // dac_chat_wheel_* commands).
    static CDAC_UI_ChatWheel* s_pChatWheel; // src: client.dll:0x1131b00

    bool m_bActive;          // +0x20 guess: name (false after the layout load; set while the wheel is shown, 0x11701d)
    bool m_bPhrasesDirty;    // +0x21 guess: name (true by default; cleared by 0x116f50, tested by the rebuild 0x1176b0)
    int32_t m_nCursorX;      // +0x24 guess: name (cursor position taken when the wheel opens, 0x117004)
    int32_t m_nCursorY;      // +0x28
    // Three fractions of the screen height, stored when the wheel opens; named after the convars.
    float m_flOuterRadius;    // +0x2c src: "dac_unitchatwheel_outer_radius" (0x116fbd)
    float m_flUICenterRadius; // +0x30 src: "dac_unitchatwheel_ui_center_radius" (0x116fdf)
    float m_flDeadZoneRadius; // +0x34 src: "dac_unitchatwheel_dead_zone_radius" (0x116fce)
    float m_flPointerX;      // +0x38 guess: name (pointer offset written by OnHudUpdate, 0x1166c5 / 0x1166c0)
    float m_flPointerY;      // +0x3c
    int32_t m_nSelectedPhrase; // +0x40 guess: name (0 when the wheel opens; compared with -1 in OnHudUpdate)
    CUtlVector<Phrase_t> m_vecPhrases; // +0x48
    panorama::CPanel2D* m_pBubble;           // +0x60 child "Bubble"
    panorama::CPanel2D* m_pWheelPointer;     // +0x68 child "WheelPointer"
    panorama::CPanel2D* m_pArrow;            // +0x70 child "Arrow"
    panorama::CPanel2D* m_pPhrasesContainer; // +0x78 child "PhrasesContainer"
};
static_assert(offsetof(CDAC_UI_ChatWheel, m_vecPhrases) == 0x48, "CDAC_UI_ChatWheel layout");
static_assert(sizeof(CDAC_UI_ChatWheel) == 0x80, "CDAC_UI_ChatWheel size");
