// src: RTTI (.?AVCDebugger@panorama@@; client.dll:0xb03f30, 133 B);
//      uses canonical source2/panorama/iuiengine.h, iuipanel.h, panel2d.h.
// guess: secondary interface and method names (IDebuggerInputListener / OnInputSelect / StopPicking).
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

class IDebuggerInputListener;

class IUIInputEngine {
public:
    virtual void Unk_0() = 0;
    virtual void Unk_1() = 0;
    virtual void Unk_2() = 0;
    virtual void Unk_3() = 0;
    virtual void Unk_4() = 0;
    virtual void Unk_5() = 0;
    virtual void Unk_6() = 0;
    virtual void RemoveInputListener(IDebuggerInputListener* pListener) = 0; // slot 7 (+0x38)
    virtual void Unk_8() = 0;
    virtual void Unk_9() = 0;
    virtual void SetFocusPanel(IUIPanel* pPanel) = 0; // slot 10 (+0x50)
};

class IUIWindow {
public:
    virtual void Unk_0() = 0;
    virtual void Unk_1() = 0;
    virtual void Unk_2() = 0;
    virtual void Unk_3() = 0;
    virtual void Unk_4() = 0;
    virtual void Unk_5() = 0;
    virtual void Unk_6() = 0;
    virtual void Unk_7() = 0;
    virtual void Unk_8() = 0;
    virtual void Unk_9() = 0;
    virtual void Unk_10() = 0;
    virtual void Unk_11() = 0;
    virtual void Unk_12() = 0;
    virtual void Unk_13() = 0;
    virtual void Unk_14() = 0;
    virtual void Unk_15() = 0;
    virtual void Unk_16() = 0;
    virtual void Unk_17() = 0;
    virtual void Unk_18() = 0;
    virtual void SetDebugOverlayPanel(IUIPanel* pPanel) = 0; // slot 19 (+0x98)
};

class IDebuggerInputListener {
public:
    virtual bool OnInputSelect(IUIPanel* pPanel) = 0;
};

class CDebugger : public CPanel2D, public IDebuggerInputListener {
public:
    void SelectPanel(IUIPanel* pPanel, bool bHighlight); // src: client.dll:0xb05ba0
    bool OnInputSelect(IUIPanel* pPanel) override;       // src: client.dll:0xb03f30
    void StopPicking();

    void* m_pSelectedData;  // +0x28
    void* m_pHoveredData;   // +0x30
    void* m_pInspector;     // +0x38
    bool m_bPickingEnabled; // +0x40
};
static_assert(offsetof(CDebugger, m_bPickingEnabled) == 0x40, "CDebugger::m_bPickingEnabled");

void CDebugger::StopPicking() {
    if (m_bPickingEnabled) {
        g_pUIEngine->UIInputEngine()->RemoveInputListener(this);
        g_pUIEngine->UIInputEngine()->SetFocusPanel(nullptr);
        m_bPickingEnabled = false;
    }
}

bool CDebugger::OnInputSelect(IUIPanel* pPanel) {
    SelectPanel(pPanel, true);
    StopPicking();
    m_pPanel->GetParentWindow()->SetDebugOverlayPanel(nullptr);
    return true;
}

} // namespace panorama
