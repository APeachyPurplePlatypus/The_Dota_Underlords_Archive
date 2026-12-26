// src: str "PanelClose", "DebugLayoutPanelClose", "</%s>", "Indent" (client.dll:0xb87870)
// client.dll:0xb87870 (509 B) - CDebugLayout::CreatePanelCloseRow
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "source2/panorama/panel2d.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/iuipanelstyle.h"
#include "source2/tier1/fmtstr.h"

namespace panorama {

// src: client.dll:0xaff650 - CPanoramaSymbol::String()
extern const char* SymbolString(const CPanoramaSymbol& sym);

// src: client.dll:0x104d0f8 - static symbol string pointer for closing tag class/style
extern const char* g_pszDebugLayoutCloseTagStyle;

// src: client.dll:0xb12c60 - CLabel range style helper
// src: client.dll:0xb8ac10 - CDebugLayout label line-height/indent query
// src: client.dll:0xb8b6f0 - CDebugLayout row insert index helper
// src: client.dll:0xb88270 - CDebugLayout row insert helper
struct DebugLayoutLength {
    float m_flValue;
    int32_t m_eType;
};

class IDebugLayoutStyle {
public:
    virtual ~IDebugLayoutStyle() = 0; // placeholder slot 0
    void SetMarginLeft(DebugLayoutLength length) {
        using Fn = void (*)(IDebugLayoutStyle*, DebugLayoutLength);
        (*reinterpret_cast<Fn**>(this))[64](this, length); // slot 64 (+0x200)
    }
};

class CDebugLayoutLabel : public CPanel2D {
public:
    virtual void SetText(const char* pszText, bool bAllowHtml); // slot 79 (+0x278)
    void SetRangeStyle(int nStart, int nLen, CPanoramaSymbol symStyle); // src: client.dll:0xb12c60
    float GetCharWidth(); // src: client.dll:0xb8ac10
};

class CDebugLayout : public CPanel2D {
public:
    int FindInsertIndex(CPanel2D* pTarget); // src: client.dll:0xb8b6f0
    void InsertRow(int nIndex, CPanel2D* pRow);   // src: client.dll:0xb88270
    CPanel2D* CreatePanelCloseRow(CPanel2D* pTarget, int nDepth);
};

static inline CPanoramaSymbol MakeCloseTagStyle() {
    return CPanoramaSymbol(g_pszDebugLayoutCloseTagStyle);
}

// src: guess - creates the closing tag row panel for a node in the Panorama layout debugger
// client.dll:0xb87870
CPanel2D* CDebugLayout::CreatePanelCloseRow(CPanel2D* pTarget, int nDepth) {
    CPanel2D* pRow = new CPanel2D(this, nullptr);
    pRow->m_pPanel->LoadLayoutSnippet("PanelClose");

    size_t nTypeLen = strlen(SymbolString(pTarget->GetPanelType()));

    IUIPanel* pCloseUI = pRow->m_pPanel->FindChildInLayoutFileRequired("DebugLayoutPanelClose");
    CDebugLayoutLabel* pClose = static_cast<CDebugLayoutLabel*>(pCloseUI ? pCloseUI->ClientPtr() : nullptr);

    pClose->SetText(CFmtStr("</%s>", SymbolString(pTarget->GetPanelType())).Access(), false);
    pClose->SetRangeStyle(2, static_cast<int>(nTypeLen) + 1, CPanoramaSymbol(g_pszDebugLayoutCloseTagStyle));

    IUIPanel* pParent = pTarget->m_pPanel->GetParent();
    float flIndent = (pParent && pParent->ClientPtr())
        ? (pClose->GetCharWidth() * 3.0f * static_cast<float>(nDepth))
        : 15.0f;

    DebugLayoutLength indent = { flIndent, 1 };
    IUIPanel* pIndentUI = pRow->m_pPanel->FindChildInLayoutFileRequired("Indent");
    CPanel2D* pIndent = static_cast<CPanel2D*>(pIndentUI ? pIndentUI->ClientPtr() : nullptr);
    reinterpret_cast<IDebugLayoutStyle*>(pIndent->m_pPanel->AccessIUIStyleDirty())->SetMarginLeft(indent);

    InsertRow(FindInsertIndex(pTarget), pRow);
    return pRow;
}

} // namespace panorama
