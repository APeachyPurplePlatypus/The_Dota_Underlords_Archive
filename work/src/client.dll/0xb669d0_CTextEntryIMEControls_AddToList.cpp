// src: RTTI (.?AVCTextEntryIMEControls@panorama@@ in client.dll);
//      str "TextEntryIMECandidateList" (client.dll:0xcd27c0), "TextEntryIMECandidateRow" (0xcd27e0),
//      "TextEntryIMECandidateRowPrefix" (0xcd2800), "%d " (0xcd2820), "TextEntryIMECandidateRowSuffix" (0xcd2828);
//      imp:tier0.dll!V_UTF32ToUTF8, imp:tier0.dll!g_pMemAlloc;
//      header source2/panorama/textentry_ime_controls.h, source2/tier1/strtools_autoencode.h, source2/tier1/fmtstr.h.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama/textentry_ime_controls.h"
#include "source2/tier1/fmtstr.h"
#include "source2/tier1/strtools_autoencode.h"

namespace panorama {

// client.dll:0xb669d0 (1446 B)
void CTextEntryIMEControls::AddToList(const uchar32* pwszText) {
    if (!m_pCandidateList.Get()) {
        m_pCandidateList.SetClient<CPanel2D>(new CPanel2D(this, nullptr));
        m_pCandidateList.Get()->m_pPanel->AddClass("TextEntryIMECandidateList");
        m_pCandidateList.Get()->m_pPanel->SetAcceptsFocus(false);
        m_pCandidateList.Get()->m_pPanel->SetVisible(m_bShowList);
    }
    int nIndex = m_pCandidateList.Get()->m_pPanel->GetChildCount() + 1;
    CPanel2D* pRow = new CPanel2D(m_pCandidateList.Get(), nullptr);
    pRow->m_pPanel->AddClass("TextEntryIMECandidateRow");
    pRow->m_pPanel->SetAcceptsFocus(false);

    CLabel* pPrefix = new CLabel(pRow, nullptr);
    pPrefix->m_pPanel->AddClass("TextEntryIMECandidateRowPrefix");
    pPrefix->m_pPanel->SetAcceptsFocus(false);
    int nDisplayIndex = nIndex;
    if (nDisplayIndex > 9) {
        nDisplayIndex %= m_nPageSize;
    }
    pPrefix->SetText(CFmtStr("%d ", nDisplayIndex), 0);

    CLabel* pSuffix = new CLabel(pRow, nullptr);
    pSuffix->m_pPanel->AddClass("TextEntryIMECandidateRowSuffix");
    pSuffix->m_pPanel->SetAcceptsFocus(false);
    pSuffix->SetText(CStrAutoEncode(pwszText).ToString(), 0);
}

} // namespace panorama
