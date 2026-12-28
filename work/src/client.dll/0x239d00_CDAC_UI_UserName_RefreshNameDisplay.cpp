// src: RTTI .?AVCDAC_UI_UserName@@; str "{g:dac_persona:", "nl:", "nt:", "nc:", "nick:", "user_account_id}" (client.dll:0x239d00)
#include "source2/client_ui_user_name.h"
#include "source2/panorama/iuilocalization.h"

// client.dll:0x239d00 (295 B). Gives the label its text once, afterwards only makes the variable in it read again.
void CDAC_UI_UserName::RefreshNameDisplay() {
    if (m_bLabelTextOutdated) {
        CUtlString strText("{g:dac_persona:");
        if (!(m_nNameOptions & k_eUserNameOption_OmitNl))
            strText.Append("nl:");
        if (!(m_nNameOptions & k_eUserNameOption_OmitNt))
            strText.Append("nt:");
        if (!(m_nNameOptions & k_eUserNameOption_OmitNc))
            strText.Append("nc:");
        if (m_nNameOptions & k_eUserNameOption_Nick)
            strText.Append("nick:");
        strText.Append("user_account_id}");
        m_pLabel->SetTextWithType(strText, 3);
        m_bLabelTextOutdated = false;
    } else {
        panorama::UIEngine()->UILocalize()->OnDialogVariableChanged(UIPanel(), "user_account_id");
    }
}
