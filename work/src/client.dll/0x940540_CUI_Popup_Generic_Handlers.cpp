// src: RTTI .?AVCUI_Popup_Generic@@ (vtable client.dll:0xebc0e0)
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_ui_popup_generic.h"
#include "source2/panorama/button.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* psz1, const char* psz2);

// client.dll:0x940540 (315 B). The first button waits for the required text.
bool CUI_Popup_Generic::OnTextEntryChanged(const PanelRef_t& hTextEntry) {
    if (!m_strRequiredText.IsEmpty()) {
        panorama::IUIPanel* pTextEntryPanel = hTextEntry.Get();
        panorama::CTextEntry* pTextEntry = pTextEntryPanel ? static_cast<panorama::CTextEntry*>(pTextEntryPanel->ClientPtr()) : nullptr;
        const bool bTextMatches = V_stricmp_fast(m_strRequiredText.Get(), pTextEntry->GetText()) == 0;
        panorama::CPanel2D* pButtonContainer = FindChildInLayoutFile("ButtonContainer");
        if (pButtonContainer->GetChildCount() > 0)
            pButtonContainer->GetChild(0)->m_pPanel->SetEnabled(bTextMatches);
    }
    return true;
}

// client.dll:0x940740 (23 B)
bool CUI_Popup_Generic::OnButtonClicked(const PanelRef_t&, GenericPopupResult_t eResult, const char* pszResult) {
    m_nResult = eResult;
    ClosePopup(pszResult);
    return true;
}
