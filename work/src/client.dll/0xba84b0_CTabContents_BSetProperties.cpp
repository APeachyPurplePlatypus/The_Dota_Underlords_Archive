// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
// src: RTTI .?AVCTabContents@panorama@@ (vtable slot 25); attribute symbols selected (0x1123e84),
//      group (0x1123e88), global (0x1123e8c), tabid (0x1123e94) from client.dll:0x720d0..0x72190.
//      Companion to CTabButton::BSetProperties (client.dll:0xba8240).

#include "source2/panorama_panel_factories_p23.h"
#include "source2/panorama/lazy_symbol.h"

namespace panorama {

bool BParseStyleBool(const char* pchValue, bool* pbValue); // src: client.dll:0xb3bdc0 (str "true", "false"). guess: name

namespace tab_contents {
extern CLazyPanoramaSymbol g_symSelected; // src: client.dll:0x1123e84
extern CLazyPanoramaSymbol g_symGroup;    // src: client.dll:0x1123e88
extern CLazyPanoramaSymbol g_symGlobal;   // src: client.dll:0x1123e8c
extern CLazyPanoramaSymbol g_symTabID;    // src: client.dll:0x1123e94
}
using namespace tab_contents;

// client.dll:0xba84b0 (424 B)
bool CTabContents::BSetProperties(const CUtlVector<ParsedPanelProperty_t>& vecProperties) {
    bool bSuccess = true;
    for (int i = 0; i < vecProperties.Count(); ++i) {
        const ParsedPanelProperty_t& prop = vecProperties[i];
        if (prop.m_Name == g_symSelected.Get()) {
            bool bSelected = false;
            if (!BParseStyleBool(prop.m_pchValue, &bSelected))
                bSuccess = false;
            SetSelected(bSelected);
        } else if (prop.m_Name == g_symGroup.Get()) {
            m_strTabID = prop.m_pchValue;
        } else if (prop.m_Name == g_symGlobal.Get()) {
            bool bGlobal = false;
            if (!BParseStyleBool(prop.m_pchValue, &bGlobal))
                bSuccess = false;
            m_bSelected = bGlobal;
        } else if (prop.m_Name == g_symTabID.Get()) {
            m_strTabGroup = prop.m_pchValue;
        } else if (!BSetProperty(prop.m_Name, prop.m_pchValue)) {
            bSuccess = false;
        }
    }
    return bSuccess;
}

} // namespace panorama
