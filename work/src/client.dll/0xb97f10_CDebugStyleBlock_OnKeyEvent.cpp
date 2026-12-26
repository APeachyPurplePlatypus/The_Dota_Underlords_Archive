// src: RTTI (.?AVCDebugStyleBlock@panorama@@; client.dll:0xb97f10, 246 B);
//      str "PropRow";
//      uses canonical source2/panorama/iuipanel.h, panel2d.h.
// guess: secondary interface, KeyData_t layout, and method names.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

struct KeyData_t {
    uint32_t m_nEventType; // +0x00
    int32_t m_nKeyCode;    // +0x04
    uint64_t m_nUnk08;     // +0x08
    uint32_t m_nShift : 2; // +0x10 bits 0..1
    uint32_t m_nAlt : 2;   // +0x10 bits 2..3
    uint32_t m_nCtrl : 2;  // +0x10 bits 4..5
    uint32_t m_nRest : 26;
};

class IDebugStyleBlockKeyHandler {
public:
    virtual bool OnStyleRowKeyDown(IUIPanel* pPanel, const KeyData_t& code) = 0;
};

class CDebugStyleBlock : public CPanel2D, public IDebugStyleBlockKeyHandler {
public:
    void OnPropRowActionA(IUIPanelClient* pRow); // src: client.dll:0xb94fc0
    void OnPropRowActionB(IUIPanelClient* pRow); // src: client.dll:0xb95910
    bool OnStyleRowKeyDown(IUIPanel* pPanel, const KeyData_t& code) override; // src: client.dll:0xb97f10 (246 B)
};

bool CDebugStyleBlock::OnStyleRowKeyDown(IUIPanel* pPanel, const KeyData_t& code) {
    CPanel2D* pClient = pPanel ? static_cast<CPanel2D*>(pPanel->ClientPtr()) : nullptr;
    if (code.m_nKeyCode == 0x40) {
        if (code.m_nCtrl && !code.m_nAlt && !code.m_nShift) {
            pClient->OnKeyDown(code);
            IUIPanel* pRow = pClient->m_pPanel->FindAncestor("PropRow");
            OnPropRowActionA(pRow ? pRow->ClientPtr() : nullptr);
            return true;
        }
    } else if (code.m_nKeyCode == 0x42) {
        if (code.m_nCtrl && !code.m_nAlt && !code.m_nShift) {
            IUIPanel* pRow = pClient->m_pPanel->FindAncestor("PropRow");
            OnPropRowActionB(pRow ? pRow->ClientPtr() : nullptr);
            return true;
        }
    }
    return false;
}

} // namespace panorama
