// src: RTTI .?AVCDAC_UI_ChatWheel@@; str "DefaultChatWheel", "chat_wheel_type", "Phrase%d", "Phrase", "phrase" (client.dll:0x117970)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "include/p9_dac_ui_chatwheel.h"
#include "source2/panorama/lazy_symbol.h"
#include "source2/tier1/fmtstr.h"

// guess: names, after the class of each symbol.
extern panorama::CLazyPanoramaSymbol g_symHidden;   // src: client.dll:0x1161368 str "Hidden"
extern panorama::CLazyPanoramaSymbol g_symSelected; // src: client.dll:0x11615a8 str "Selected"

// client.dll:0x117970
void CDAC_UI_ChatWheel::BuildPhrases() {
    static panorama::CPanoramaSymbol s_symDefaultChatWheel("DefaultChatWheel");
    m_pPanel->SwitchClass("chat_wheel_type", s_symDefaultChatWheel);

    int nPhrases = m_vecPhrases.Count();
    int nPanels = m_pPhrasesContainer->GetChildCount();
    int nSlots = nPanels > nPhrases ? nPanels : nPhrases;
    for (int i = 0; i < nSlots; ++i) {
        const Phrase_t* pPhrase = (uint32_t)i < (uint32_t)nPhrases ? &m_vecPhrases[i] : nullptr;
        panorama::CPanel2D* pPanel = i < m_pPhrasesContainer->GetChildCount() ? m_pPhrasesContainer->GetChild(i) : nullptr;
        if (pPhrase && pPhrase->m_bValid) {
            if (!pPanel) {
                pPanel = new panorama::CPanel2D(m_pPhrasesContainer, CFmtStr("Phrase%d", i));
                pPanel->m_pPanel->LoadLayoutSnippet("Phrase");
            }
            pPanel->SetDialogVariableLocString("phrase", pPhrase->m_pszPhrase);
            pPanel->RemoveClass(g_symSelected.Get());
        } else if (pPanel) {
            pPanel->AddClass(g_symHidden.Get());
        }
    }
}
