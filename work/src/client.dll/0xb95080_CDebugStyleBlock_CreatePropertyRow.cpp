// src: guess - CDebugStyleBlock::CreatePropertyRow (client.dll:0xb95080, 1218 B).
//      uses str "PropRow", "DebugPropertyRow", "LeftMargin", "DebugPropertyLeftMargin",
//      "InsertRowButton", "DeleteRowButton", "DebugPropRowButton", "PropName", "DebugPropertyName",
//      "PropColon", "DebugPropertyColon", "PropValue", "DebugPropertyValue",
//      "PropSemicolon", "DebugPropertySemicolon", CTextEntry (0xb660b0, sizeof 0x1e8),
//      and CDebugStyleBlock layout from 0xb91790_CDebugStyleBlock_Ctor.cpp / 0xb91e50.
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#include <float.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama/button.h"
#include "source2/panorama/debug_style_block.h"
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"
#include "source2/panorama_panel2d.h"
#include "source2/panorama_style_border.h"

namespace panorama {

class CInputCaptureRegistrar;

class CWindowInputAccess {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual CInputCaptureRegistrar* GetInputEngine(); // slot 5 (+0x28)
};

class CInputCaptureRegistrar {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void RegisterInputCapture(IUIPanel* pPanel, IInputCapture* pCapture); // slot 30 (+0xf0)
};

class CDebugTextEntry : public CPanel2D {
public:
    static void* operator new(size_t nSize); // src: client.dll:0x8d90d0
    CDebugTextEntry(CPanel2D* pParent, const char* pchID); // src: client.dll:0xb660b0
    void SetMultilineOrFlag(bool bFlag);                   // src: client.dll:0xb71fa0
    void SetText(const char* pchText);                     // src: client.dll:0xb71c50

    uint8_t m_OpaqueHead[0x148]; // +0x20..+0x168 // RULE-EXCEPTION: filler-member, opaque CTextEntry state before m_bAutoSelect (+0x168)
    bool m_bAutoSelect;          // +0x168
    uint8_t m_OpaqueTail[0x7f];  // +0x169..+0x1e8 // RULE-EXCEPTION: filler-member, opaque CTextEntry tail (sizeof 0x1e8)
};
static_assert(sizeof(CDebugTextEntry) == 0x1e8, "CDebugTextEntry size");
static_assert(offsetof(CDebugTextEntry, m_bAutoSelect) == 0x168, "m_bAutoSelect");

// client.dll:0xb95080 (1218 B)
CPanel2D* CDebugStyleBlock::CreatePropertyRow(const char* pchName, const char* pchValue) {
    CPanel2D* pRow = new CPanel2D(m_pPropertySection, "PropRow");
    pRow->m_pPanel->SetTabIndex(FLT_MAX);
    pRow->m_pPanel->AddClass("DebugPropertyRow");

    CPanel2D* pLeftMargin = new CPanel2D(pRow, "LeftMargin");
    pLeftMargin->m_pPanel->AddClass("DebugPropertyLeftMargin");
    pLeftMargin->m_pPanel->SetTabIndex(-FLT_MAX);

    CButton* pInsertBtn = new CButton(pLeftMargin, "InsertRowButton");
    pInsertBtn->m_pPanel->AddClass("DebugPropRowButton");
    CLabel* pPlusLabel = new CLabel(pInsertBtn, nullptr);
    pPlusLabel->SetText("+", 0);

    CButton* pDeleteBtn = new CButton(pLeftMargin, "DeleteRowButton");
    pDeleteBtn->m_pPanel->AddClass("DebugPropRowButton");
    CLabel* pCloseLabel = new CLabel(pDeleteBtn, nullptr);
    pCloseLabel->SetText("X", 0);

    CDebugTextEntry* pPropName = new CDebugTextEntry(pRow, "PropName");
    pPropName->SetMultilineOrFlag(true);
    pPropName->m_pPanel->SetTabIndex(FLT_MAX);
    pPropName->m_pPanel->AddClass("DebugPropertyName");
    pPropName->SetText(pchName);
    reinterpret_cast<CWindowInputAccess*>(m_pPanel->GetParentWindow())->GetInputEngine()->RegisterInputCapture(pPropName->UIPanel(), this);

    CLabel* pColon = new CLabel(pRow, "PropColon");
    pColon->m_pPanel->AddClass("DebugPropertyColon");
    pColon->SetText(":", 0);
    pColon->m_pPanel->SetVisible(pchValue != nullptr);

    CDebugTextEntry* pPropValue = new CDebugTextEntry(pRow, "PropValue");
    pPropValue->SetMultilineOrFlag(true);
    pPropValue->m_pPanel->SetTabIndex(FLT_MAX);
    pPropValue->m_pPanel->AddClass("DebugPropertyValue");
    pPropValue->SetText(pchValue ? pchValue : "");
    pPropValue->m_pPanel->SetVisible(pchValue != nullptr);
    reinterpret_cast<CWindowInputAccess*>(m_pPanel->GetParentWindow())->GetInputEngine()->RegisterInputCapture(pPropValue->UIPanel(), this);

    CLabel* pSemicolon = new CLabel(pRow, "PropSemicolon");
    pSemicolon->m_pPanel->AddClass("DebugPropertySemicolon");
    pSemicolon->SetText(";", 0);
    pSemicolon->m_pPanel->SetVisible(pchValue != nullptr);

    pPropName->m_bAutoSelect = true;
    pPropValue->m_bAutoSelect = true;

    if (pchName[0] != '\0' && (pchName[0] != '/' || (pchName[1] != '/' && pchName[1] != '*' && pchName[1] != '\0'))) {
        CStyleSymbol sym = ParseStylePropertyName(pchName);
        if (sym.m_nId != 0xFF) {
            CStyleProperty* pProp = UIEngine()->UIStyleFactory()->CreateStyleProperty(sym);
            if (pProp) {
                SetPropertyHelpTooltip(pRow, pProp->GetDescription(sym));
                UIEngine()->UIStyleFactory()->FreeStyleProperty(pProp);
            }
        }
    }

    return pRow;
}

} // namespace panorama
