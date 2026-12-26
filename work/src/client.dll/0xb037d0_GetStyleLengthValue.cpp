// src: guess - style length getter using IUIPanel::AccessIUIStyle (client.dll:0xb037d0, 90 B).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#include <float.h>
#include <stdint.h>

namespace panorama {

struct CUILengthValue {
    float m_flValue;
    int32_t m_eType;
};

class ILengthPanelStyle {
public:
    virtual void p00() = 0; virtual void p01() = 0; virtual void p02() = 0; virtual void p03() = 0;
    virtual void p04() = 0; virtual void p05() = 0; virtual void p06() = 0; virtual void p07() = 0;
    virtual void p08() = 0; virtual void p09() = 0; virtual void p10() = 0; virtual void p11() = 0;
    virtual void p12() = 0; virtual void p13() = 0; virtual void p14() = 0; virtual void p15() = 0;
    virtual void p16() = 0; virtual void p17() = 0; virtual void p18() = 0; virtual void p19() = 0;
    virtual void p20() = 0; virtual void p21() = 0; virtual void p22() = 0; virtual void p23() = 0;
    virtual void p24() = 0; virtual void p25() = 0; virtual void p26() = 0; virtual void p27() = 0;
    virtual void p28() = 0; virtual void p29() = 0; virtual void p30() = 0; virtual void p31() = 0;
    virtual void p32() = 0; virtual void p33() = 0; virtual void p34() = 0; virtual void p35() = 0;
    virtual void p36() = 0; virtual void p37() = 0; virtual void p38() = 0; virtual void p39() = 0;
    virtual void p40() = 0; virtual void p41() = 0; virtual void p42() = 0; virtual void p43() = 0;
    virtual void p44() = 0; virtual void p45() = 0; virtual void p46() = 0; virtual void p47() = 0;
    virtual void p48() = 0; virtual void p49() = 0; virtual void p50() = 0; virtual void p51() = 0;
    virtual void p52() = 0; virtual void p53() = 0; virtual void p54() = 0; virtual void p55() = 0;
    virtual void p56() = 0; virtual void p57() = 0; virtual void p58() = 0; virtual void p59() = 0;
    virtual void p60() = 0; virtual void p61() = 0; virtual void p62() = 0;
    virtual void GetLength(CUILengthValue* pOut) = 0; // slot 63 (+0x1f8)
};

class ILengthPanel {
public:
    virtual void p00() = 0; virtual void p01() = 0; virtual void p02() = 0; virtual void p03() = 0;
    virtual void p04() = 0; virtual void p05() = 0; virtual void p06() = 0; virtual void p07() = 0;
    virtual void p08() = 0; virtual void p09() = 0; virtual void p10() = 0; virtual void p11() = 0;
    virtual void p12() = 0; virtual void p13() = 0; virtual void p14() = 0; virtual void p15() = 0;
    virtual void p16() = 0; virtual void p17() = 0; virtual void p18() = 0; virtual void p19() = 0;
    virtual void p20() = 0; virtual void p21() = 0; virtual void p22() = 0; virtual void p23() = 0;
    virtual void p24() = 0; virtual void p25() = 0; virtual void p26() = 0; virtual void p27() = 0;
    virtual void p28() = 0; virtual void p29() = 0; virtual void p30() = 0; virtual void p31() = 0;
    virtual void p32() = 0; virtual void p33() = 0; virtual void p34() = 0; virtual void p35() = 0;
    virtual void p36() = 0; virtual void p37() = 0; virtual void p38() = 0; virtual void p39() = 0;
    virtual void p40() = 0; virtual void p41() = 0; virtual void p42() = 0; virtual void p43() = 0;
    virtual void p44() = 0; virtual void p45() = 0; virtual void p46() = 0; virtual void p47() = 0;
    virtual void p48() = 0; virtual void p49() = 0; virtual void p50() = 0; virtual void p51() = 0;
    virtual void p52() = 0; virtual void p53() = 0; virtual void p54() = 0; virtual void p55() = 0;
    virtual void p56() = 0; virtual void p57() = 0; virtual void p58() = 0; virtual void p59() = 0;
    virtual void p60() = 0; virtual void p61() = 0; virtual void p62() = 0; virtual void p63() = 0;
    virtual void p64() = 0; virtual void p65() = 0; virtual void p66() = 0; virtual void p67() = 0;
    virtual ILengthPanelStyle* AccessIUIStyle() = 0; // slot 68 (+0x220)
};

class CLengthPanelWrapper {
public:
    virtual ~CLengthPanelWrapper() {}
    ILengthPanel* m_pPanel; // +0x08
};

class CStyleLengthOwner {
public:
    float GetStyleLengthValue();

    uintptr_t m_aReserved[20];
    CLengthPanelWrapper* m_pTargetPanel; // +0xa0
};

// client.dll:0xb037d0 (90 B)
float CStyleLengthOwner::GetStyleLengthValue() {
    CUILengthValue val;
    val.m_flValue = FLT_MIN;
    val.m_eType = 0;
    m_pTargetPanel->m_pPanel->AccessIUIStyle()->GetLength(&val);
    if (val.m_eType == 4) {
        return val.m_flValue;
    }
    return 0.0f;
}

} // namespace panorama
