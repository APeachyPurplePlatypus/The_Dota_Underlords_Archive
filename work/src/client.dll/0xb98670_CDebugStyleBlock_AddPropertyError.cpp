// src: guess - CDebugStyleBlock::AddPropertyError (client.dll:0xb98670, 493 B).
//      uses str "LeftMargin", "ErrorBox", "DebugPropertyErrorBox", CTextTooltip (0xb759a0, sizeof 0x38),
//      and CUtlVector<CPanel2D*> at +0x48.
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#include <stddef.h>
#include <stdint.h>

#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"
#include "source2/tier1/utlvector.h"

namespace panorama {

class CTextTooltip : public CPanel2D {
public:
    CTextTooltip(IUIWindow* pParent, const char* pchID, bool bFlag); // src: client.dll:0xb759a0
    void SetText(const char* pchText, int nMode);                     // src: client.dll:0xb763b0

    uint16_t m_nField20;            // +0x20
    CPanelHandle m_hTargetPanel;    // +0x24
    uint32_t m_nField2C;            // +0x2c
    void* m_pField30;               // +0x30
};
static_assert(sizeof(CTextTooltip) == 0x38, "CTextTooltip size");

extern void SetPanelTooltip(CPanel2D* pPanel, CTextTooltip* pTooltip); // src: client.dll:0xaff1c0

class CDebugStyleBlock : public CPanel2D {
public:
    void AddPropertyError(CPanel2D* pPropRow, const char* pchError); // client.dll:0xb98670 (493 B)

    void* m_pField20;                       // +0x20
    int32_t m_nField28;                     // +0x28
    int32_t m_nField2C;                     // +0x2c
    int32_t m_nField30;                     // +0x30
    uint8_t m_bFlag34;                      // +0x34
    CPanelPtr<CPanel2D> m_hPanel38;         // +0x38
    CPanelPtr<CPanel2D> m_hPanel40;         // +0x40
    CUtlVector<CPanel2D*> m_vecErrorRows;   // +0x48
};
static_assert(offsetof(CDebugStyleBlock, m_vecErrorRows) == 0x48, "m_vecErrorRows");

static inline CPanel2D* FindChildClient(CPanel2D* pParent, const char* pchID) {
    IUIPanel* pChild = pParent->m_pPanel->FindChild(pchID);
    if (pChild) {
        return static_cast<CPanel2D*>(pChild->ClientPtr());
    }
    return nullptr;
}

// client.dll:0xb98670 (493 B)
void CDebugStyleBlock::AddPropertyError(CPanel2D* pPropRow, const char* pchError) {
    CPanel2D* pLeftMargin = FindChildClient(pPropRow, "LeftMargin");
    CPanel2D* pErrorBox = FindChildClient(pLeftMargin, "ErrorBox");
    if (!pErrorBox) {
        pErrorBox = new CPanel2D(pLeftMargin, "ErrorBox");
        pErrorBox->m_pPanel->AddClass("DebugPropertyErrorBox");
    }

    CTextTooltip* pTooltip = new CTextTooltip(m_pPanel->GetParentWindow(), nullptr, true);
    pTooltip->SetText(pchError, 1);
    SetPanelTooltip(pErrorBox, pTooltip);

    if (m_vecErrorRows.Find(pPropRow) < 0) {
        m_vecErrorRows.AddToTail(pPropRow);
    }
}

} // namespace panorama
