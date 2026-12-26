// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
// src: RTTI .?AVCRadioButton@panorama@@, .?AVCTextButton@panorama@@, .?AVCToggleButton@panorama@@ (vtable slot 25); attribute names "text", "selected",
//      "html", "group", "global" from the symbol initialisers client.dll:0x64ed0..0x64f70. guess: free-function name.
#include <string.h>
#include "source2/panorama_panel2d.h"
#include "include/panorama_dispatch_event.h"
#include "source2/panorama_events_p22.h"

namespace panorama {

bool BParseStyleBool(const char* pchValue, bool* pbValue); // src: client.dll:0xb3bdc0 (str "true", "false"). guess: name

extern CLazyPanoramaSymbol g_symText;     // src: client.dll:0x11217c0
extern CLazyPanoramaSymbol g_symSelected; // src: client.dll:0x11217cc
extern CLazyPanoramaSymbol g_symGroup;    // src: client.dll:0x11217d0
extern CLazyPanoramaSymbol g_symHTML;     // src: client.dll:0x11217d4
extern CLazyPanoramaSymbol g_symGlobal;   // src: client.dll:0x11217d8

// client.dll:0xaffb80
bool BRadioSelectionAffectsPanel(CPanel2D* pPanel, const char* pchGroup, CPanel2D* pSelected, const char* pchSelectedGroup, bool bGlobal) {
    if (strcmp(pchGroup ? pchGroup : "", pchSelectedGroup ? pchSelectedGroup : "") == 0) {
        if (bGlobal)
            return true;

        IUIPanel* pRoot = pPanel ? pPanel->UIPanel() : nullptr;
        IUIPanel* pSelectedRoot = pSelected ? pSelected->UIPanel() : nullptr;

        CPanoramaSymbol symLayoutFile;
        symLayoutFile.m_nId = 0xffff;
        for (IUIPanel* pParent = pRoot; pParent && symLayoutFile.m_nId == 0xffff; pParent = pParent->GetParent())
            symLayoutFile = pParent->GetLayoutFileLoadedFrom();

        // The outermost panel of the same layout file instance, for both buttons.
        for (IUIPanel* pPanelIter = pRoot; pPanelIter; pPanelIter = pPanelIter->GetParent()) {
            CPanoramaSymbol symLoadedFrom = pPanelIter->GetLayoutFileLoadedFrom();
            if (symLoadedFrom.m_nId != 0xffff && symLoadedFrom.m_nId != symLayoutFile.m_nId) {
                if (pPanelIter->GetLayoutFile() == symLayoutFile)
                    pRoot = pPanelIter;
                break;
            }
            pRoot = pPanelIter;
        }
        for (IUIPanel* pPanelIter = pSelectedRoot; pPanelIter; pPanelIter = pPanelIter->GetParent()) {
            CPanoramaSymbol symLoadedFrom = pPanelIter->GetLayoutFileLoadedFrom();
            if (symLoadedFrom.m_nId != 0xffff && symLoadedFrom.m_nId != symLayoutFile.m_nId) {
                if (pPanelIter->GetLayoutFile() == symLayoutFile)
                    pSelectedRoot = pPanelIter;
                break;
            }
            pSelectedRoot = pPanelIter;
        }
        if (pRoot == pSelectedRoot)
            return true;
    }
    return false;
}

// client.dll:0xaffd40
bool CRadioButton::BSetProperties(const CUtlVector<ParsedPanelProperty_t>& vecProperties) {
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

// client.dll:0xafffb0
bool CTextButton::BSetProperties(const CUtlVector<ParsedPanelProperty_t>& vecProperties) {
    bool bSuccess = true;
    const char* pchText = nullptr;
    for (int i = 0; i < vecProperties.Count(); ++i) {
        const ParsedPanelProperty_t& prop = vecProperties[i];
        if (prop.m_Name == g_symText.Get()) {
            pchText = prop.m_pchValue;
        } else if (prop.m_Name == g_symHTML.Get()) {
            bool bHTML = false;
            if (!BParseStyleBool(prop.m_pchValue, &bHTML))
                bSuccess = false;
            else
                m_eTextType = bHTML ? 3 : 1;
        } else if (!BSetProperty(prop.m_Name, prop.m_pchValue)) {
            bSuccess = false;
        }
    }

    if (pchText)
        SetText(pchText, m_eTextType);
    return bSuccess;
}

// client.dll:0xb00110
bool CToggleButton::BSetProperties(const CUtlVector<ParsedPanelProperty_t>& vecProperties) {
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
