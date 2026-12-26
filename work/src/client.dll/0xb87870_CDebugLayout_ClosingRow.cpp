// src: class from RTTI (.?AVCDebugLayout@panorama@@); method names are guesses.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include <string.h>
#include "include/panorama_debug_layout.h"
#include "include/panorama_style_text_layout.h"
#include "../../include/source2/tier1/fmtstr.h"

namespace panorama {

extern const char* g_pchElementTextClass; // src: client.dll:0x104d0f8 guess: name ("DebugLayoutElementText")

// client.dll:0xb87870
CPanel2D* CDebugLayout::AddClosingRow(CPanel2D* pInspectedPanel, int nDepth) {
    CPanel2D* pRow = new CPanel2D(this, nullptr);
    pRow->m_pPanel->LoadLayoutSnippet("PanelClose");

    int nTypeLength = (int)strlen(pInspectedPanel->GetPanelType().String());
    CLabel* pLabel = static_cast<CLabel*>(pRow->FindChildInLayoutFileRequired("DebugLayoutPanelClose"));
    pLabel->SetText(CFmtStr("</%s>", pInspectedPanel->GetPanelType().String()), 0);
    pLabel->AddTextClassRange(2, nTypeLength + 1, CPanoramaSymbol(g_pchElementTextClass));

    CUILength indent;
    if (pInspectedPanel->GetParentClient())
        indent.m_flValue = MeasureCharacterWidth(pLabel) * 3.0f * nDepth;
    else
        indent.m_flValue = 15.0f;
    indent.m_eType = 1;
    pRow->FindChildInLayoutFileRequired("Indent")->m_pPanel->AccessIUIStyleDirty()->SetWidth(indent);

    SetRowSearchClass(MatchSearchText(pInspectedPanel), pRow);
    return pRow;
}

} // namespace panorama
