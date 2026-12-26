// src: RTTI (.?AVCScrollBar@panorama@@; client.dll:0xbabaf0, 249 B);
//      str "DragScrolling", "Flick";
//      uses canonical source2/panorama/iuipanel.h, panel2d.h.
// guess: secondary interface (IUIScrollBar) and method names.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

class IUIScrollBar {
public:
    virtual void Unk_0() = 0;
    virtual void Unk_1() = 0;
    virtual void Unk_2() = 0;
    virtual void Unk_3() = 0;
    virtual void Unk_4() = 0;
    virtual void Unk_5() = 0;
    virtual float GetRangeMax() = 0;                               // slot 6 (+0x30)
    virtual void Unk_7() = 0;
    virtual float GetRangeMin() = 0;                               // slot 8 (+0x40)
    virtual void SetScrollPos(float flPos, bool bImmediate) = 0;   // slot 9 (+0x48)
    virtual void Unk_10() = 0;
    virtual void Unk_11() = 0;
    virtual float GetCurrentScrollPos() = 0;                       // slot 12 (+0x60)
    virtual bool OnDragScroll(int nPos, int nStart) = 0;
};

class CScrollBar : public CPanel2D, public IUIScrollBar {
public:
    virtual void StopFlick(); // slot 79 (+0x278)
    bool OnDragScroll(int nPos, int nStart) override; // src: client.dll:0xbabaf0 (249 B)
};

bool CScrollBar::OnDragScroll(int nPos, int nStart) {
    if (!m_pPanel->HasClass("DragScrolling")) {
        m_pPanel->AddClass("DragScrolling");
        if (m_pPanel->HasClass("Flick")) {
            m_pPanel->RemoveClass("Flick");
            m_pPanel->ApplyStyles(true);
            StopFlick();
        }
    }

    int nCur = static_cast<int>(GetCurrentScrollPos());
    int nMax = static_cast<int>(GetRangeMax() - GetRangeMin());
    int nTarget = nCur + (nPos - nStart);
    if (nTarget >= 0 && nTarget < nMax) {
        SetScrollPos(static_cast<float>(nTarget), true);
    }
    return true;
}

} // namespace panorama
