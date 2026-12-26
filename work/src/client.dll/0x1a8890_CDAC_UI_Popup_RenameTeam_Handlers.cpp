// src: RTTI .?AVCDAC_UI_Popup_RenameTeam@@ (handlers registered by the constructor client.dll:0x1a84e0)
#include "source2/popup_rename_team_g15.h"
#include "source2/tier1/utlstring.h"

const uint32_t k_nMaxTeamNameLength = 32; // guess: name

// client.dll:0x1a8890
bool CDAC_UI_Popup_RenameTeam::OnTeamNameChanged() {
    const char* pszName = m_pTeamNameEntry->GetText();
    const bool bValidName = (uint32_t)strlen(m_pTeamNameEntry->GetText()) <= k_nMaxTeamNameLength &&
                            strcmp(m_TeamInfo.team_name().c_str(), pszName) != 0;
    m_pConfirmPanel->m_pPanel->SetVisible(bValidName);
    return true;
}

// client.dll:0x1a9540
bool CDAC_UI_Popup_RenameTeam::OnSetTeamName() {
    if ((uint32_t)strlen(m_pTeamNameEntry->GetText()) <= k_nMaxTeamNameLength) {
        CUtlString strName(m_pTeamNameEntry->GetText());
        if ((uint32_t)strName.Length() > k_nMaxTeamNameLength)
            strName.SetLength(k_nMaxTeamNameLength);
        SetTeamName(strName.Get());
        m_pConfirmPanel->m_pPanel->SetFocus();
    }
    return true;
}
