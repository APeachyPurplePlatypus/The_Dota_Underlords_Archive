// Reconstructed Source 2 panorama batch 11b (gem-w1, r5)
// Canonical recipe: MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_panel2d.h"

namespace panorama {

// =============================================================================
// 1-4. CSlottedSlider / CSlider panel event handlers
//      client.dll:0xb744d0 (150 B), 0xb74570 (150 B),
//      0xb74610 (116 B), 0xb74690 (116 B)
// =============================================================================
class CSliderEventTarget : public CPanel2D {
public:
    virtual void SliderSlot79();            // slot 79 (+0x278)
    virtual void SliderSlot80();            // slot 80 (+0x280)
    virtual bool SliderActionA(bool bFlag); // slot 81 (+0x288)
    virtual bool SliderActionB(bool bFlag); // slot 82 (+0x290)
    virtual void SliderActionC();           // slot 83 (+0x298)
    virtual void SliderActionD();           // slot 84 (+0x2a0)

    // src: guess - forwards panel event to slot 81..84 when event targets this panel
    bool OnSliderEventA(const CPanelPtr<IUIPanel>& pPanel, bool bFlag); // client.dll:0xb744d0
    bool OnSliderEventB(const CPanelPtr<IUIPanel>& pPanel, bool bFlag); // client.dll:0xb74570
    bool OnSliderEventD(const CPanelPtr<IUIPanel>& pPanel);             // client.dll:0xb74610
    bool OnSliderEventC(const CPanelPtr<IUIPanel>& pPanel);             // client.dll:0xb74690
};

bool CSliderEventTarget::OnSliderEventA(const CPanelPtr<IUIPanel>& pPanel, bool bFlag) {
    if (ToPanel2D(pPanel.Get()) != this) {
        return false;
    }
    return SliderActionA(bFlag);
}

bool CSliderEventTarget::OnSliderEventB(const CPanelPtr<IUIPanel>& pPanel, bool bFlag) {
    if (ToPanel2D(pPanel.Get()) != this) {
        return false;
    }
    return SliderActionB(bFlag);
}

bool CSliderEventTarget::OnSliderEventD(const CPanelPtr<IUIPanel>& pPanel) {
    if (ToPanel2D(pPanel.Get()) == this) {
        SliderActionD();
    }
    return false;
}

bool CSliderEventTarget::OnSliderEventC(const CPanelPtr<IUIPanel>& pPanel) {
    if (ToPanel2D(pPanel.Get()) == this) {
        SliderActionC();
    }
    return false;
}

// =============================================================================
// 5-6. CHTML controller setters: client.dll:0xb85e40 (91 B), 0xb85ea0 (91 B)
// =============================================================================
class IHTMLControllerView {
public:
    virtual void h00(); virtual void h01(); virtual void h02(); virtual void h03();
    virtual void h04(); virtual void h05(); virtual void h06(); virtual void h07();
    virtual void h08(); virtual void h09(); virtual void h10(); virtual void h11();
    virtual void h12(); virtual void h13(); virtual void h14(); virtual void h15();
    virtual void h16(); virtual void h17(); virtual void h18(); virtual void h19();
    virtual void h20();
    virtual void SetBrowserValueA(uint32_t hBrowser, int32_t nValue); // +0xa8
    virtual void SetBrowserValueB(uint32_t hBrowser, int32_t nValue); // +0xb0
};

class CHTMLBrowserView {
public:
    int32_t m_nField000[0x10d]; // +0x000..+0x434
    int32_t m_nValueA;          // +0x434
    int32_t m_nField438[4];     // +0x438..+0x448
    int32_t m_nValueB;          // +0x448
    int32_t m_nField44C[0x48];  // +0x44c..+0x56c
    uint32_t m_hBrowser;        // +0x56c

    // src: guess - forwards browser int property to IUIHTMLController (client.dll:0xb85e40, 0xb85ea0)
    void SetValueA(int32_t nValue);
    void SetValueB(int32_t nValue);
};
static_assert(offsetof(CHTMLBrowserView, m_nValueA) == 0x434, "m_nValueA");
static_assert(offsetof(CHTMLBrowserView, m_nValueB) == 0x448, "m_nValueB");
static_assert(offsetof(CHTMLBrowserView, m_hBrowser) == 0x56c, "m_hBrowser");

void CHTMLBrowserView::SetValueA(int32_t nValue) {
    if (g_pUIEngine->AccessHTMLController()) {
        reinterpret_cast<IHTMLControllerView*>(g_pUIEngine->AccessHTMLController())->SetBrowserValueA(m_hBrowser, nValue);
    }
    m_nValueA = nValue;
}

void CHTMLBrowserView::SetValueB(int32_t nValue) {
    if (g_pUIEngine->AccessHTMLController()) {
        reinterpret_cast<IHTMLControllerView*>(g_pUIEngine->AccessHTMLController())->SetBrowserValueB(m_hBrowser, nValue);
    }
    m_nValueB = nValue;
}

} // namespace panorama
