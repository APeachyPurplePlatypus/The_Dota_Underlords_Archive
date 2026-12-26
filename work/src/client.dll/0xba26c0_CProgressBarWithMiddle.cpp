// src: RTTI (.?AVCProgressBarWithMiddle@panorama@@ in client.dll, slots 7 & 26 of vtable);
//      str "min", "max", "lowervalue", "uppervalue"; imp:tier0.dll!V_atof
// panorama::CProgressBarWithMiddle::BSetProperty (client.dll 0xba26c0, 619 B) and
// panorama::CProgressBarWithMiddle::OnLayoutTraverse (client.dll 0xba2ad0, 583 B).
#include "source2/panorama/panel2d.h"
#include "source2/panorama/iuipanelstyle.h"

extern "C" __declspec(dllimport) double V_atof(const char* str); // imp:tier0.dll!V_atof

namespace panorama {

class CProgressBarWithMiddle : public CPanel2D {
public:
    void OnLayoutTraverse(float flFinalWidth, float flFinalHeight) override; // src: client.dll:0xba2ad0
    bool BSetProperty(CPanoramaSymbol symName, const char* pchValue) override; // src: client.dll:0xba26c0

    float m_flMin;        // +0x20 guess: name
    float m_flMax;        // +0x24 guess: name
    float m_flLowerValue; // +0x28 guess: name
    float m_flUpperValue; // +0x2c guess: name
    CPanel2D* m_pLeft;    // +0x30 guess: name
    CPanel2D* m_pMiddle;  // +0x38 guess: name
    CPanel2D* m_pRight;   // +0x40 guess: name
};

static_assert(offsetof(CProgressBarWithMiddle, m_flMin) == 0x20, "CProgressBarWithMiddle::m_flMin");
static_assert(offsetof(CProgressBarWithMiddle, m_flUpperValue) == 0x2c, "CProgressBarWithMiddle::m_flUpperValue");
static_assert(offsetof(CProgressBarWithMiddle, m_pRight) == 0x40, "CProgressBarWithMiddle::m_pRight");

bool CProgressBarWithMiddle::BSetProperty(CPanoramaSymbol symName, const char* pchValue) {
    static CPanoramaSymbol s_symMin("min");
    static CPanoramaSymbol s_symMax("max");
    static CPanoramaSymbol s_symLowerValue("lowervalue");
    static CPanoramaSymbol s_symUpperValue("uppervalue");

    if (symName == s_symMin) {
        float flMin = (float)V_atof(pchValue);
        if (flMin != m_flMin) {
            m_flMin = flMin;
            m_pPanel->InvalidateSizeAndPosition();
        }
        return true;
    }
    if (symName == s_symMax) {
        float flMax = (float)V_atof(pchValue);
        if (flMax != m_flMax) {
            m_flMax = flMax;
            m_pPanel->InvalidateSizeAndPosition();
        }
        return true;
    }
    if (symName == s_symLowerValue) {
        float flLower = (float)V_atof(pchValue);
        if (flLower != m_flLowerValue) {
            m_flLowerValue = flLower;
            m_pPanel->InvalidateSizeAndPosition();
        }
        return true;
    }
    if (symName == s_symUpperValue) {
        float flUpper = (float)V_atof(pchValue);
        if (flUpper != m_flUpperValue) {
            m_flUpperValue = flUpper;
            m_pPanel->InvalidateSizeAndPosition();
        }
        return true;
    }

    return CPanel2D::BSetProperty(symName, pchValue);
}

void CProgressBarWithMiddle::OnLayoutTraverse(float flFinalWidth, float flFinalHeight) {
    enum { Unset, Pixels, Percent };
    float flRange = m_flMax - m_flMin;
    float flLowerFrac = (m_flLowerValue - m_flMin) / flRange;
    float flUpperFrac = (m_flUpperValue - m_flMin) / flRange;
    if (flUpperFrac < flLowerFrac) {
        flUpperFrac = flLowerFrac;
    }

    float flLeft, flTop, flRight, flBottom;
    m_pPanel->AccessIUIStyle()->GetPaddingAndBorder(
        flFinalWidth, flFinalHeight, false, &flLeft, &flTop, &flRight, &flBottom);

    float flScale = m_pPanel->GetActualUIScaleX();
    float flAvailable = (flFinalWidth - (flLeft + flRight)) / flScale;

    CUILength leftWidth{flAvailable * flLowerFrac, Pixels};
    CUILength middleWidth{(flUpperFrac - flLowerFrac) * flAvailable, Pixels};
    CUILength height{100.0f, Percent};
    CUILength rightWidth{(1.0f - flUpperFrac) * flAvailable, Pixels};
    CUILength rightPosX{flAvailable * flUpperFrac, Pixels};

    m_pLeft->SetSize(leftWidth, height);
    m_pMiddle->SetSize(middleWidth, height);
    m_pMiddle->SetPosition(leftWidth, {0.0f, Pixels}, {0.0f, Pixels}, false);
    m_pRight->SetSize(rightWidth, height);
    m_pRight->SetPosition(rightPosX, {0.0f, Pixels}, {0.0f, Pixels}, false);

    m_pPanel->OnLayoutTraverse(flFinalWidth, flFinalHeight);
}

} // namespace panorama
