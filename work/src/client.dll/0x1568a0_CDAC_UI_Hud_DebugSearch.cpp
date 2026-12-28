// The search field above the developer's list of units and items.
// src: str "DebugSearchTooltip" (client.dll:0xd2d730); the constructor client.dll:0x14e700 registers 0x156fd0 for "TextEntryChanged";
//      imp:tier0.dll!V_UnicodeCaseConvert, imp:vstdlib.dll!V_SplitString
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/interfaces/ilocalize.h"
#include <string.h>

// src: public SDK tier1/strtools.h
enum EStringConvertErrorPolicy : int {
    STRINGCONVERT_ASSERT_REPLACE = 4,
};
__declspec(dllimport) int V_UnicodeCaseConvert(const char* pIn, char* pOut, int nOutBytes, int nFlags, EStringConvertErrorPolicy ePolicy);
__declspec(dllimport) void V_SplitString(const char* pString, const char* pSeparator, CUtlVector<char*, CUtlMemory<char*, int>>& outStrings);

static const int UNICODE_CASE_FOR_SEARCH = 9; // src: client.dll:0x1568f9; guess: name, the meaning of the two bits is not known
static const int DEBUG_SEARCH_TEXT_SIZE = 1024; // guess: name

// client.dll:0x1568a0. Every word must be in the name or in its translation.
bool CDAC_UI_Hud::PassesDebugSearch(const char* pszName, const CUtlVector<char*>& vecWords) {
    if (vecWords.Count() == 0)
        return true;

    char szTranslation[DEBUG_SEARCH_TEXT_SIZE];
    char szWord[DEBUG_SEARCH_TEXT_SIZE];
    char szName[DEBUG_SEARCH_TEXT_SIZE];
    szTranslation[0] = '\0';
    szWord[0] = '\0';
    szName[0] = '\0';
    for (int i = 0; i < vecWords.Count(); ++i) {
        V_UnicodeCaseConvert(vecWords[i], szWord, sizeof(szWord), UNICODE_CASE_FOR_SEARCH, STRINGCONVERT_ASSERT_REPLACE);
        V_UnicodeCaseConvert(g_pLocalize->Find(pszName), szTranslation, sizeof(szTranslation), UNICODE_CASE_FOR_SEARCH, STRINGCONVERT_ASSERT_REPLACE);
        V_UnicodeCaseConvert(pszName, szName, sizeof(szName), UNICODE_CASE_FOR_SEARCH, STRINGCONVERT_ASSERT_REPLACE);
        if (!strstr(szTranslation, szWord) && !strstr(szName, szWord))
            return false;
    }
    return true;
}

// client.dll:0x156fd0
bool CDAC_UI_Hud::OnDebugSearchTextChanged(const panorama::CPanelPtr<panorama::IUIPanel>& hPanel) {
    CUtlString strSearch = m_pDebugSearchFilterTextEntry ? m_pDebugSearchFilterTextEntry->GetText() : "";
    strSearch.Trim();
    m_vecDebugSearchWords.RemoveAll();
    V_SplitString(strSearch.Get(), " ", m_vecDebugSearchWords);

    panorama::CPanel2D* pTooltip = FindChildInLayoutFile("DebugSearchTooltip");
    if (pTooltip) {
        pTooltip->m_pPanel->SetVisible(false);
        if (strSearch.Length() == 0)
            pTooltip->m_pPanel->SetVisible(true);
        FillDebugItemList();
    }
    return true;
}
