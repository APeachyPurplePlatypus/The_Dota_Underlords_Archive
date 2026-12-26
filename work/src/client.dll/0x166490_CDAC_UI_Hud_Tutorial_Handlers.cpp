// src: events "DACTutorialShowInstruction" and "DACHudUpdate" registered by client.dll:0x165c30;
//      str "MouthIsAnimating", "MouthIsOpen"; imp:tier0.dll!V_UnicodeAdvance, imp:vstdlib.dll!V_SplitString
#include "include/cdac_ui_hud_tutorial.h"
#include "source2/interfaces/ilocalize.h"
#include "source2/tier1/convar.h"
#include "source2/tier1/utlvector.h"

__declspec(dllimport) void V_SplitString(const char* pString, const char* pSeparator, CUtlVector<char*, CUtlMemory<char*, int>>& outStrings);
__declspec(dllimport) char* V_UnicodeAdvance(char* pUTF8, int nChars);
extern "C" __declspec(dllimport) double Plat_FloatTime();
int V_UTF8ToUChar32(const char* pUTF8, uint32_t& uValueOut, bool& bErrorOut); // src: client.dll:0xc12930, public SDK tier1/strtools_unicode.cpp

extern ConVar dac_tutorial_text_advance_delay;             // src: client.dll:0x1148ed0
extern ConVar dac_tutorial_ricky_mouth_animation_interval; // src: client.dll:0x1148f60

const int k_nDefaultTextSteps = 3; // guess: name

// client.dll:0x166490
bool CDAC_UI_Hud_Tutorial::OnTutorialShowInstruction(const char* pszToken, float flDuration) {
    m_pNextCharacter = const_cast<char*>(g_pLocalize->Find(pszToken));
    m_strVisibleText = "";
    m_pRickyText->SetText("", 2);
    m_pRickyTextHidden->SetText(m_pNextCharacter, 2);
    m_flLastCharacterTime = Plat_FloatTime();
    m_flLastTextUpdate = Plat_FloatTime();
    m_flTextDuration = Plat_FloatTime() + flDuration;
    if (m_bAnimateText) {
        CUtlVector<char*, CUtlMemory<char*, int>> vecWords;
        V_SplitString(m_pNextCharacter, " ", vecWords);
        m_flCharacterInterval = flDuration / (vecWords.Count() > 0 ? vecWords.Count() : k_nDefaultTextSteps);
    } else {
        int nCharacters = 0;
        char* pch = m_pNextCharacter;
        while (pch && *pch) {
            pch = V_UnicodeAdvance(pch, 1);
            ++nCharacters;
        }
        m_flCharacterInterval = flDuration / (nCharacters > 0 ? nCharacters : k_nDefaultTextSteps);
    }
    if (m_flCharacterInterval <= 0.0)
        m_flCharacterInterval = dac_tutorial_text_advance_delay.GetFloat();
    return true;
}

// client.dll:0x166b40
bool CDAC_UI_Hud_Tutorial::OnHudUpdate() {
    while (Plat_FloatTime() - m_flLastCharacterTime > m_flCharacterInterval) {
        if (m_pNextCharacter && *m_pNextCharacter) {
            bool bStepDone = false;
            if (*m_pNextCharacter == ' ' || !m_bAnimateText)
                bStepDone = true;
            uint32_t uCharacter;
            bool bError;
            m_nCharacterBytes = V_UTF8ToUChar32(m_pNextCharacter, uCharacter, bError);
            m_strVisibleText.Append(m_pNextCharacter, m_nCharacterBytes);
            m_pNextCharacter = V_UnicodeAdvance(m_pNextCharacter, 1);
            m_pRickyText->SetText(m_strVisibleText, 2);
            if (!bStepDone)
                continue;
        }
        m_flLastCharacterTime += m_flCharacterInterval;
    }
    if (m_flTextDuration - Plat_FloatTime() > 0.0) {
        m_pPanel->SetHasClass("MouthIsAnimating", true);
        if (Plat_FloatTime() - m_flLastTextUpdate > dac_tutorial_ricky_mouth_animation_interval.GetFloat()) {
            m_flLastTextUpdate = Plat_FloatTime();
            bool bMouthOpen = !m_pPanel->HasClass("MouthIsOpen");
            m_pPanel->SetHasClass("MouthIsOpen", bMouthOpen);
        }
    } else {
        m_pPanel->SetHasClass("MouthIsAnimating", false);
        m_pPanel->SetHasClass("MouthIsOpen", false);
    }
    UpdateState();
    SendDelayedEvents();
    UpdateDebugText();
    return true;
}
