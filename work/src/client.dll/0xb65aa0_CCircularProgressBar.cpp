// src: RTTI .?AVCCircularProgressBar@panorama@@ (client.dll)
// Recipe: panorama area, --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include
#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#include "source2/panorama_fillcolor_p17.h" // CUILength
#include "source2/panorama/circular_progress_bar.h"
#include "source2/panorama/iuipanelstyle.h"
#include "source2/tier1/fmtstr.h"

extern "C" __declspec(dllimport) double V_atof(const char* str); // imp:tier0.dll!V_atof

namespace panorama {

enum { k_EUILengthPercent = 2 }; // guess: name; unit of CUILength (the "%" of 0xb39b00)

// client.dll:0xb65aa0
bool CCircularProgressBar::BSetProperty(CPanoramaSymbol symName, const char* pchValue) {
    static CPanoramaSymbol s_symMin("min");
    static CPanoramaSymbol s_symMax("max");
    static CPanoramaSymbol s_symValue("value");
    if (symName == s_symMin) {
        SetMin((float)V_atof(pchValue));
        return true;
    }
    if (symName == s_symMax) {
        SetMax((float)V_atof(pchValue));
        return true;
    }
    if (symName == s_symValue) {
        SetValue((float)V_atof(pchValue));
        return true;
    }
    return CPanel2D::BSetProperty(symName, pchValue);
}

CCircularProgressBar::CCircularProgressBar(CPanel2D* pParent, const char* pszID)
    : CPanel2D(pParent, pszID), m_flMin(0.0f), m_flMax(1.0f), m_flValue(0.0f) {
    m_pBackground = new CPanel2D(this, CFmtStrN<64>("%s_BG", pszID));
    m_pBackground->m_pPanel->AddClass("CircularProgressBarBG");
    m_pForeground = new CPanel2D(this, CFmtStrN<64>("%s_FG", pszID));
    m_pForeground->m_pPanel->AddClass("CircularProgressBarFG");
    UpdateClip();
}

// client.dll:0xb65d20
CPanel2D* CreatePanel_CCircularProgressBar(const char* pchPanelID, IUIPanel* pParent) {
    return new CCircularProgressBar(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}

// client.dll:0xb65f00
void CCircularProgressBar::UpdateClip() {
    float flAngle = 360.0f / (m_flMax - m_flMin) * (m_flValue - m_flMin);
    CUILength center = {50.0f, k_EUILengthPercent};
    m_pForeground->m_pPanel->AccessIUIStyleDirty()->SetClipRadial(true, center, center, 0.0f, flAngle);
}

} // namespace panorama
