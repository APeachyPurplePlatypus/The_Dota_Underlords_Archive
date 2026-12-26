// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
// src: RTTI .?AVCTabButton@panorama@@ (vtable slot 25); attribute names "text", "selected", "html", "group", "global" from the symbol
//      initialisers client.dll:0x720d0..0x72177. The same text as CRadioButton::BSetProperties (0xaffd40).
#include "source2/panorama_panel2d.h"
#include "include/panorama_dispatch_event.h"

namespace panorama {

bool BParseStyleBool(const char* pchValue, bool* pbValue); // src: client.dll:0xb3bdc0 (str "true", "false"). guess: name

// The symbols of the tab button source file; those of the button source file have the same names (static in the original, guess).
namespace tab_button {
extern CLazyPanoramaSymbol g_symText;     // src: client.dll:0x1123e80
extern CLazyPanoramaSymbol g_symSelected; // src: client.dll:0x1123e84
extern CLazyPanoramaSymbol g_symGroup;    // src: client.dll:0x1123e88
extern CLazyPanoramaSymbol g_symGlobal;   // src: client.dll:0x1123e8c
extern CLazyPanoramaSymbol g_symHTML;     // src: client.dll:0x1123e90
}
using namespace tab_button;

// client.dll:0xba8240
bool CTabButton::BSetProperties(const CUtlVector<ParsedPanelProperty_t>& vecProperties) {
    bool bSuccess = true;
    const char* pchText = nullptr;
    for (int i = 0; i < vecProperties.Count(); ++i) {
        const ParsedPanelProperty_t& prop = vecProperties[i];
        if (prop.m_Name == g_symText.Get()) {
            pchText = prop.m_pchValue;
        } else if (prop.m_Name == g_symSelected.Get()) {
            bool bSelected = false;
            if (!BParseStyleBool(prop.m_pchValue, &bSelected))
                bSuccess = false;
            SetSelected(bSelected);
        } else if (prop.m_Name == g_symHTML.Get()) {
            bool bHTML = false;
            if (!BParseStyleBool(prop.m_pchValue, &bHTML))
                bSuccess = false;
            else
                m_eLabelTextType = bHTML ? 3 : 1;
        } else if (prop.m_Name == g_symGroup.Get()) {
            m_sGroup = prop.m_pchValue;
        } else if (prop.m_Name == g_symGlobal.Get()) {
            bool bGlobal = false;
            if (!BParseStyleBool(prop.m_pchValue, &bGlobal))
                bSuccess = false;
            m_bSelected = bGlobal;
        } else if (!BSetProperty(prop.m_Name, prop.m_pchValue)) {
            bSuccess = false;
        }
    }

    if (pchText) {
        if (!m_pLabel)
            m_pLabel = new CLabel(this, nullptr);
        m_pLabel->SetText(pchText, m_eLabelTextType);
    }
    return bSuccess;
}

} // namespace panorama
