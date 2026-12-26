// src: guess - CDebugStyleAnimation::CreateFrameRow (client.dll:0xb91e50, 525 B).
//      uses str "FrameRow", "DebugFrameRow", "LeftMargin", "DebugFrameLeftMargin",
//      "InsertFrameRowButton", "DeleteFrameRowButton", "DebugPropRowButton", "FrameStyleBlock",
//      and CDebugStyleBlock layout from 0xb91790_CDebugStyleBlock_Ctor.cpp.
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#include <float.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"
#include "source2/panorama/button.h"
#include "source2/panorama_panel2d.h"

namespace panorama {

// src: RTTI (.?AVIInputCapture@panorama@@, .?AVCDefaultInputCapture@panorama@@ in client.dll)
class IInputCapture {
public:
    virtual ~IInputCapture();
};

struct DebugStyleBlockKey {
    uint16_t m_nA;
    uint16_t m_nB;
    uint32_t m_nC;
};

class CDefaultInputCapture : public IInputCapture {
public:
    CDefaultInputCapture();
    ~CDefaultInputCapture() override;
    DebugStyleBlockKey m_Key; // +0x28 in CDebugStyleBlock
};

struct DebugPropVec {
    int32_t m_nSize;
    int32_t m_nPad;
    void* m_pMemory;
    int32_t m_nAlloc;
    int32_t m_nGrow;
};

class CDebugStyleBlock : public CPanel2D, public CDefaultInputCapture {
public:
    CDebugStyleBlock(CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0xb91790
    ~CDebugStyleBlock() override;

    int32_t m_nField30;             // +0x30
    uint8_t m_bFlag34;              // +0x34
    CPanelPtr<CPanel2D> m_hPanel38; // +0x38
    CPanelPtr<CPanel2D> m_hPanel40; // +0x40
    DebugPropVec m_vecProps;        // +0x48
    CPanel2D* m_pSelector;          // +0x60
    CPanel2D* m_pPropertySection;   // +0x68
};
static_assert(sizeof(CDebugStyleBlock) == 0x70, "CDebugStyleBlock size");

class CDebugStyleAnimation : public CPanel2D {
public:
    CDebugStyleBlock* CreateFrameRow(); // client.dll:0xb91e50 (525 B)

    DebugStyleBlockKey m_Key;     // +0x20
    void* m_pField28;             // +0x28
    void* m_pField30;             // +0x30
    void* m_pField38;             // +0x38
    CPanel2D* m_pFrameSection;    // +0x40
};

// client.dll:0xb91e50 (525 B)
CDebugStyleBlock* CDebugStyleAnimation::CreateFrameRow() {
    CPanel2D* pRow = new CPanel2D(m_pFrameSection, "FrameRow");
    pRow->m_pPanel->SetTabIndex(FLT_MAX);
    pRow->m_pPanel->AddClass("DebugFrameRow");

    CPanel2D* pLeftMargin = new CPanel2D(pRow, "LeftMargin");
    pLeftMargin->m_pPanel->AddClass("DebugFrameLeftMargin");
    pLeftMargin->m_pPanel->SetTabIndex(-FLT_MAX);

    CButton* pInsertBtn = new CButton(pLeftMargin, "InsertFrameRowButton");
    pInsertBtn->m_pPanel->AddClass("DebugPropRowButton");
    CLabel* pPlusLabel = new CLabel(pInsertBtn, nullptr);
    pPlusLabel->SetText("+", 0);

    CButton* pDeleteBtn = new CButton(pLeftMargin, "DeleteFrameRowButton");
    pDeleteBtn->m_pPanel->AddClass("DebugPropRowButton");
    CLabel* pCloseLabel = new CLabel(pDeleteBtn, nullptr);
    pCloseLabel->SetText("X", 0);

    CDebugStyleBlock* pBlock = new CDebugStyleBlock(pRow, "FrameStyleBlock");
    pBlock->m_nField30 = 1;
    uint16_t nA = m_Key.m_nA;
    uint16_t nB = m_Key.m_nB;
    uint32_t nC = m_Key.m_nC;
    pBlock->m_Key.m_nA = nA;
    pBlock->m_Key.m_nB = nB;
    pBlock->m_Key.m_nC = nC;
    return pBlock;
}

} // namespace panorama
