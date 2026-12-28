// src: RTTI panorama::CDebugStyleBlock; str "\t", "%s\r\n", "{\r\n", "PropName", "PropValue", "\r\n", "%s: %s;\r\n", "}".
// guess: method name WriteStyleText (client.dll:0xb96c40, 922 B). Area panorama.
#include "source2/panorama/debug_style_block.h"
#include "source2/panorama_panel2d.h"
#include "source2/tier1/fmtstr.h"

namespace panorama {

// client.dll:0xb96c40
void CDebugStyleBlock::WriteStyleText(CFmtStrN<8192, false>* pBuf) {
    for (uint32_t n = static_cast<uint32_t>(m_nField30); n > 0; --n)
        pBuf->Append("\t");
    pBuf->AppendFormat("%s\r\n", static_cast<CTextEntry*>(m_pSelector)->GetText());

    for (uint32_t n = static_cast<uint32_t>(m_nField30); n > 0; --n)
        pBuf->Append("\t");
    pBuf->AppendFormat("{\r\n");

    for (int i = 0; i < m_pPropertySection->m_pPanel->GetChildCount(); ++i) {
        CPanel2D* pRow = ToPanel2D(m_pPropertySection->m_pPanel->GetChild(i));
        CTextEntry* pName = static_cast<CTextEntry*>(ToPanel2D(pRow->m_pPanel->FindChild("PropName")));
        CTextEntry* pVal = static_cast<CTextEntry*>(ToPanel2D(pRow->m_pPanel->FindChild("PropValue")));

        if (pName->GetText()[0] == '\0') {
            pBuf->Append("\r\n");
        } else {
            for (uint32_t n = static_cast<uint32_t>(m_nField30) + 1; n > 0; --n)
                pBuf->Append("\t");
            if (pVal->GetText()[0] == '\0') {
                pBuf->AppendFormat("%s\r\n", pName->GetText());
            } else {
                pBuf->AppendFormat("%s: %s;\r\n", pName->GetText(), pVal->GetText());
            }
        }
    }

    for (uint32_t n = static_cast<uint32_t>(m_nField30); n > 0; --n)
        pBuf->Append("\t");
    pBuf->AppendFormat("}");
}

} // namespace panorama
