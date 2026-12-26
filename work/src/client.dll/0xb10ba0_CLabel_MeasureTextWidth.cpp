// src: RTTI (.?AVCLabel@panorama@@; client.dll:0xb10ba0, 355 B).
//      uses canonical source2/panorama/iuiengine.h, iuipanel.h, panel2d.h.
// guess: interface, helper, and method names.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#include <math.h>

#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

class IUIPanelStyle {
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0;
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0; virtual void Slot47() = 0;
    virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot50() = 0; virtual void Slot51() = 0;
    virtual void Slot52() = 0; virtual void Slot53() = 0; virtual void Slot54() = 0; virtual void Slot55() = 0;
    virtual void Slot56() = 0; virtual void Slot57() = 0; virtual void Slot58() = 0; virtual void Slot59() = 0;
    virtual void Slot60() = 0; virtual void Slot61() = 0; virtual void Slot62() = 0; virtual void Slot63() = 0;
    virtual void Slot64() = 0; virtual void Slot65() = 0; virtual void Slot66() = 0; virtual void Slot67() = 0;
    virtual void Slot68() = 0; virtual void Slot69() = 0; virtual void Slot70() = 0; virtual void Slot71() = 0;
    virtual void Slot72() = 0; virtual void Slot73() = 0; virtual void Slot74() = 0; virtual void Slot75() = 0;
    virtual void Slot76() = 0; virtual void Slot77() = 0; virtual void Slot78() = 0; virtual void Slot79() = 0;
    virtual void Slot80() = 0; virtual void Slot81() = 0; virtual void Slot82() = 0; virtual void Slot83() = 0;
    virtual void Slot84() = 0; virtual void Slot85() = 0; virtual void Slot86() = 0; virtual void Slot87() = 0;
    virtual void Slot88() = 0; virtual void Slot89() = 0; virtual void Slot90() = 0;
    virtual void GetPaddingAndBorder(
        float flWidth, float flHeight, bool bIncludeMargin,
        float* pflLeft, float* pflTop, float* pflRight, float* pflBottom) = 0; // slot 91 (+0x2d8)
};

class IUITextLayout {
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0;
    virtual void GetSize(float* pflWidth, float* pflHeight) = 0; // slot 11 (+0x58)
};

class ILabelTextMetrics {
public:
    virtual int MeasureTextWidth(const char* pchText) = 0;
};

class CLabel : public CPanel2D, public ILabelTextMetrics {
public:
    IUITextLayout* CreateTextLayout(float flMaxWidth, float flMaxHeight, bool bUnk, const char* pchText, float flScale); // src: client.dll:0xb0acc0
    virtual int MeasureTextWidth(const char* pchText) override; // src: client.dll:0xb10ba0 (355 B)
};

int CLabel::MeasureTextWidth(const char* pchText) {
    float flWidth = m_pPanel->GetActualLayoutWidth();
    float flHeight = m_pPanel->GetActualRenderHeight();

    float flPadL, flPadT, flPadR, flPadB;
    m_pPanel->AccessIUIStyle()->GetPaddingAndBorder(flWidth, flHeight, false, &flPadL, &flPadT, &flPadR, &flPadB);

    IUITextLayout* pLayout = CreateTextLayout(512000000.0f, flHeight - flPadT - flPadB, false, pchText, 0.0f);
    flWidth = 0.0f;
    if (pLayout) {
        pLayout->GetSize(&flWidth, &flHeight);
        g_pUIEngine->FreeTextLayout(pLayout);
    }
    return (int)ceil((double)flWidth);
}

} // namespace panorama
