#pragma once
// src: RTTI (.?AVCTextEntryIMEControls@panorama@@ in client.dll);
//      mac552 typeinfo N8panorama21CTextEntryIMEControlsE;
//      methods client.dll:0xb669d0 (AddToList), 0xb67580 (ClearList),
//      0xb71590 (SetInputWindowText), 0xb71a10 (SelectItemInList).

#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_panel2d.h"

namespace panorama {

class CTextEntryIMEControls : public CPanel2D {
public:
    CPanelPtr<CTextEntry> m_pTextEntry;   // +0x20
    CPanelPtr<CLabel> m_pInputWindow;     // +0x28
    CPanelPtr<CPanel2D> m_pCandidateList; // +0x30
    int32_t m_nPageSize;                  // +0x38
    int32_t m_nSelectedItem;              // +0x3c
    bool m_bShowList;                     // +0x40

    void ClearList();                                // src: client.dll:0xb67580
    void SelectItemInList(int32_t nItem);            // src: client.dll:0xb71a10
    void SetInputWindowText(const uchar32* pwszText); // src: client.dll:0xb71590
    void AddToList(const uchar32* pwszText);          // src: client.dll:0xb669d0
};
static_assert(offsetof(CTextEntryIMEControls, m_pTextEntry) == 0x20, "CTextEntryIMEControls::m_pTextEntry");
static_assert(offsetof(CTextEntryIMEControls, m_pInputWindow) == 0x28, "CTextEntryIMEControls::m_pInputWindow");
static_assert(offsetof(CTextEntryIMEControls, m_pCandidateList) == 0x30, "CTextEntryIMEControls::m_pCandidateList");
static_assert(offsetof(CTextEntryIMEControls, m_nPageSize) == 0x38, "CTextEntryIMEControls::m_nPageSize");
static_assert(offsetof(CTextEntryIMEControls, m_nSelectedItem) == 0x3c, "CTextEntryIMEControls::m_nSelectedItem");
static_assert(offsetof(CTextEntryIMEControls, m_bShowList) == 0x40, "CTextEntryIMEControls::m_bShowList");
static_assert(sizeof(CTextEntryIMEControls) == 0x48, "CTextEntryIMEControls size mismatch");

} // namespace panorama
