#pragma once
// src: RTTI (.?AVCUI_CustomLayoutPanel@@, .?AVCPanel2D@panorama@@ in client.dll:0x93c060)
//      str "layout" @ 0xebdafc
// Canonical Source 2 CUI_CustomLayoutPanel header (reads panorama_panel2d.h read-only).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "panorama_panel2d.h"

struct CCustomLayoutLoader {
    struct Parameter {
        CUtlString name;
        CUtlString value;
    };

    panorama::CPanelPtr<panorama::CPanel2D> m_TargetPanel;
    CUtlString m_LayoutFile;
    CUtlString m_ParameterText;
    CUtlVector<Parameter> m_Parameters;

    // src: guess - client.dll:0x93bca0 parses the attribute names and values.
    static void ParseLayoutParameters(const char* text, CUtlVector<Parameter>& parameters);

    void SetTargetParameter(const char* name, const char* value) {
        m_TargetPanel.Get()->m_pPanel->SetAttribute(name, value);
    }

    bool LoadLayoutFile(const char* pszLayout, const char* pszParameters); // src: client.dll:0x93b930
};

class CUI_CustomLayoutPanel : public panorama::CPanel2D {
public:
    CCustomLayoutLoader m_LayoutLoader; // +0x20

    bool BSetProperty(const panorama::CPanoramaSymbol& symName, const char* pszValue); // src: client.dll:0x93c060
};
static_assert(offsetof(CUI_CustomLayoutPanel, m_LayoutLoader) == 0x20, "CUI_CustomLayoutPanel::m_LayoutLoader");
