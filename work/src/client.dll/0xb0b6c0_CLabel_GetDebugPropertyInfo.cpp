// src: RTTI (.?AVCLabel@panorama@@, vtable client.dll:0xcc0520 slot 69); str "text", "..."
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_panel2d.h"
#include "../../include/source2/panorama/debug_property_output.h"

__declspec(dllimport) int V_UnicodeLength(const char* pUTF8);                 // src: imp:tier0.dll!?V_UnicodeLength@@YAHPEBD@Z
__declspec(dllimport) char* V_UnicodeAdvance(char* pUTF8, int nCharacters);   // src: imp:tier0.dll!?V_UnicodeAdvance@@YAPEADPEADH@Z

namespace panorama {

const int k_nMaxDebugTextLength = 50;

// client.dll:0xb0b6c0
void CLabel::GetDebugPropertyInfo(CUtlVector<DebugPropertyOutput_t*>* pvecProperties) {
    CPanel2D::GetDebugPropertyInfo(pvecProperties);

    if (!m_Text.m_pBuffer)
        return;
    const char* pchText = m_Text->GetText();
    if (!pchText)
        return;

    DebugPropertyOutput_t* pProperty = new DebugPropertyOutput_t();
    pProperty->m_strName = "text";
    pProperty->m_strValue = pchText;
    if (V_UnicodeLength(pchText) > k_nMaxDebugTextLength) {
        *V_UnicodeAdvance(pProperty->m_strValue.Access(), k_nMaxDebugTextLength) = '\0';
        pProperty->m_strValue.Append("...");
    }
    pvecProperties->AddToTail(pProperty);
}

} // namespace panorama
