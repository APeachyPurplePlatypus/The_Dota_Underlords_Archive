// src: RTTI (.?AVCTextEntryIMEControls@panorama@@ in client.dll);
//      str "Highlight" (client.dll:0xcd2848).
// Reconstructed panorama::CTextEntryIMEControls list-management methods (client.dll:0xb67580, 0xb71a10).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast /Iwork/include).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_panel2d.h"

namespace panorama {

// src: RTTI (.?AVCTextEntryIMEControls@panorama@@ in client.dll)
class CTextEntryIMEControls : public CPanel2D {
public:
    CPanelPtr<CTextEntry> m_pTextEntry;   // +0x20
    CPanelPtr<CLabel> m_pInputWindow;     // +0x28
    CPanelPtr<CPanel2D> m_pCandidateList; // +0x30
    int32_t m_nPageSize;                  // +0x38
    int32_t m_nSelectedItem;              // +0x3c
    bool m_bShowList;                     // +0x40

    void ClearList();                     // src: client.dll:0xb67580
    void SelectItemInList(int32_t nItem); // src: client.dll:0xb71a10
};
static_assert(offsetof(CTextEntryIMEControls, m_pTextEntry) == 0x20, "m_pTextEntry");
static_assert(offsetof(CTextEntryIMEControls, m_pInputWindow) == 0x28, "m_pInputWindow");
static_assert(offsetof(CTextEntryIMEControls, m_pCandidateList) == 0x30, "m_pCandidateList");
static_assert(offsetof(CTextEntryIMEControls, m_nPageSize) == 0x38, "m_nPageSize");
static_assert(offsetof(CTextEntryIMEControls, m_nSelectedItem) == 0x3c, "m_nSelectedItem");
static_assert(offsetof(CTextEntryIMEControls, m_bShowList) == 0x40, "m_bShowList");

// client.dll:0xb67580 (307 B across 3 chunks: 0xb67580 + 0xb675e7 + 0xb676a3)
void CTextEntryIMEControls::ClearList() {
    m_nSelectedItem = -1;
    if (m_pCandidateList.Get()) {
        m_pCandidateList.Get()->m_pPanel->RemoveAndDeleteChildren();
        m_pCandidateList.Get()->m_pPanel->SetVisible(false);
    }
}

// client.dll:0xb71a10 (566 B across 3 chunks: 0xb71a10 + 0xb71a7b + 0xb71c24)
void CTextEntryIMEControls::SelectItemInList(int32_t nItem) {
    m_nSelectedItem = nItem;
    if (!m_pCandidateList.Get()) {
        return;
    }
    int nCount = m_pCandidateList.Get()->GetChildCount();
    for (int i = 0; i < nCount; ++i) {
        CPanel2D* pChild = m_pCandidateList.Get()->GetChild(i);
        if (pChild) {
            pChild->m_pPanel->RemoveClass("Highlight");
        }
    }
    if (nItem != -1 && nCount != 0) {
        int nIndex = nItem % nCount;
        CPanel2D* pChild = m_pCandidateList.Get()->GetChild(nIndex);
        if (pChild) {
            pChild->AddClass("Highlight");
        }
    }
}

} // namespace panorama
