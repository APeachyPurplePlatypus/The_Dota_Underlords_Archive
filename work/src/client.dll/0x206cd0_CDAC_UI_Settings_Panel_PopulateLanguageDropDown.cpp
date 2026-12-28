// Fills the language drop-down of the settings dialog.
#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/client_ui_settings_panel.h"
#include "../../include/source2/interfaces/ilocalize.h"
#include "../../include/source2/interfaces/ivengineclient2.h"
#include "../../include/source2/panorama/dropdown.h"
#include "../../include/source2/panorama_panel2d.h"
#include "../../include/source2/tier0_memalloc.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // used by tier1/language.h
#include "../../include/source2/tier1/language.h"

// src: expanded twice in client.dll:0x206cd0. guess: name, and the pointer by reference: both options written out as in the loop
// give the saved registers of this and the name to each other.
static inline void AddLabelOption(panorama::CDropDown* const& pDropDown, const char* pszID, const char* pszText) {
    panorama::CLabel* pOption = new panorama::CLabel(pDropDown, pszID);
    pOption->SetText(pszText, 0);
    pDropDown->AddOption(pOption);
}

// client.dll:0x206cd0 (620 B)
void CDAC_UI_Settings_Panel::PopulateLanguageDropDown() {
    m_pLanguageDropDown->ClearOptions();

    const bool bForced = g_pEngineClient->IsLanguageForced(1);
    const int nLanguage = g_pLocalize->GetLanguage();
    const char* pszSelected = g_pLocalize->GetLanguageName();
    if (nLanguage >= 0 && nLanguage < k_Lang_MAX)
        pszSelected = GetLanguageVGUISelectName((ELanguage)nLanguage);
    m_pLanguageCurrent->SetText(pszSelected, 0);

    if (bForced) {
        AddLabelOption(m_pLanguageDropDown, pszSelected, pszSelected);
    } else {
        pszSelected = g_pEngineClient->GetLanguageSetting(1);
        if (!pszSelected || !*pszSelected)
            pszSelected = "<system_default>";
        AddLabelOption(m_pLanguageDropDown, "<system_default>", "#dac_settings_system_default_language");
        for (int i = 0; i < k_Lang_MAX; ++i) {
            const ELanguage eLanguage = (ELanguage)i;
            const char* pszName = GetLanguageVGUISelectName(eLanguage);
            const char* pszShortName = GetLanguageShortName(eLanguage);
            panorama::CLabel* pOption = new panorama::CLabel(m_pLanguageDropDown, pszShortName);
            pOption->SetText(pszName, 0);
            m_pLanguageDropDown->AddOption(pOption);
        }
    }

    m_pLanguageDropDown->SetSelected(pszSelected, !bForced);
    m_pLanguageDropDown->m_pPanel->SetEnabled(!bForced);
}
