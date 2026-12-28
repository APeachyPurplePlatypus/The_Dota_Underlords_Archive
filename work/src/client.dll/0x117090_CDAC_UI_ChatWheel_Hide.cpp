// src: RTTI .?AVCDAC_UI_ChatWheel@@; str "WordBubble%d"; called by the command "dac_chat_wheel_hide" (client.dll:0x117d90)
#define PANORAMA_GAME_INLINE_NEW
#include "include/p9_dac_ui_chatwheel.h"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/interfaces/iinputservice.h"
#include "source2/tier1/fmtstr.h"

const int k_nNoChatMessage = 0x400; // guess: name

// client.dll:0x117090 (253 B). Sends the chosen phrase and puts the cursor back.
void CDAC_UI_ChatWheel::Hide() {
    if (!m_bActive)
        return;
    const int nPhrase = GetPhraseUnderPointer();
    if (nPhrase >= 0 && nPhrase < m_vecPhrases.Count()) {
        const Phrase_t& phrase = m_vecPhrases[nPhrase];
        if (phrase.m_bValid && phrase.m_nMessageID != k_nNoChatMessage && g_pDACUIHud)
            g_pDACUIHud->SendChatMessage(phrase.m_nMessageID, false);
    }
    g_pInputService->SetCursorPos(m_nCursorX, m_nCursorY);
    if (m_nSelectedPhrase != -1) {
        if (panorama::CPanel2D* pBubble = FindChildInLayoutFile(CFmtStr("WordBubble%d", m_nSelectedPhrase)))
            pBubble->m_pPanel->RemoveClass(g_symChatWheelSelected);
    }
    m_pPanel->AddClass(g_symChatWheelHidden);
    m_bActive = false;
}
