// src: RTTI (.?AVCDebugLayout@panorama@@); VPROF "CDebugLayout::AppendElementOpenTag",
//      "CDebugLayout::AppendElementOpenTag - GetDebugPropertyInfo",
//      "CDebugLayout::AppendElementOpenTag - add properties";
//      strings "&lt;", "&gt;", " /&gt;", "<span class=\"%s\">%s</span>", " address=", " styleflags=".
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/panorama_debug_layout.h"
#include "source2/panorama_panel2d.h"
#include "source2/panorama/debug_property_output.h"
#include "source2/tier0/vprof.h"
#include "source2/tier1/utlstringbuilder.h"

extern "C" __declspec(dllimport) bool V_BasicHtmlEntityEncode(char* pDest, int nDestSize, const char* pIn, int nInSize,
                                                              bool bPreserveWhitespace); // src: imp:tier0.dll!V_BasicHtmlEntityEncode

namespace panorama {

extern const char* g_pchDebugLayoutElementClass;        // src: client.dll:0x104d0f8 // guess: name
extern const char* g_pchDebugLayoutAttributeNameClass;  // src: client.dll:0x104d100 // guess: name
extern const char* g_pchDebugLayoutAttributeValueClass; // src: client.dll:0x104d108 // guess: name

// client.dll:0xb87a70 (2,043 B)
void CDebugLayout::UpdatePanelRow(CPanel2D* pRow, CPanel2D* pInspectedPanel, bool bHasChildren) {
    VPROF_BUDGET("CDebugLayout::AppendElementOpenTag", "PanoramaUI");

    static CUtlStringBuilder s_str;
    s_str.Clear();
    s_str.EnsureCapacity(4096);

    CUtlVector<DebugPropertyOutput_t*> vecProperties(0, 12);
    {
        VPROF_BUDGET("CDebugLayout::AppendElementOpenTag - GetDebugPropertyInfo", "PanoramaUI");
        pInspectedPanel->GetDebugPropertyInfo(&vecProperties);
    }

    s_str.Append("&lt;");

    char szEncoded[1024];
    V_BasicHtmlEntityEncode(szEncoded, sizeof(szEncoded), pInspectedPanel->GetPanelType().String(),
                            static_cast<int>(strlen(pInspectedPanel->GetPanelType().String())), false);
    s_str.AppendFormat("<span class=\"%s\">%s</span>", g_pchDebugLayoutElementClass, szEncoded);

    if (m_bShowDevInfo) {
        s_str.AppendFormat("<span class=\"%s\"> address=\"</span>", g_pchDebugLayoutAttributeNameClass);
        s_str.AppendFormat("<span class=\"%s\">%p</span>", g_pchDebugLayoutAttributeValueClass, pInspectedPanel);
        s_str.AppendFormat("<span class=\"%s\">\"</span>", g_pchDebugLayoutAttributeNameClass);

        s_str.AppendFormat("<span class=\"%s\"> styleflags=\"</span>", g_pchDebugLayoutAttributeNameClass);
        s_str.AppendFormat("<span class=\"%s\">0x%x</span>", g_pchDebugLayoutAttributeValueClass,
                           pInspectedPanel->m_pPanel->GetStyleFlags());
        s_str.AppendFormat("<span class=\"%s\">\"</span>", g_pchDebugLayoutAttributeNameClass);
    }

    {
        VPROF_BUDGET("CDebugLayout::AppendElementOpenTag - add properties", "PanoramaUI");
        for (int i = 0; i < vecProperties.Count(); i++) {
            DebugPropertyOutput_t* pProp = vecProperties[i];
            V_BasicHtmlEntityEncode(szEncoded, sizeof(szEncoded), pProp->m_strName.Get(), pProp->m_strName.Length(), false);
            s_str.AppendFormat("<span class=\"%s\"> %s=\"</span>", g_pchDebugLayoutAttributeNameClass, szEncoded);
            V_BasicHtmlEntityEncode(szEncoded, sizeof(szEncoded), pProp->m_strValue.Get(), pProp->m_strValue.Length(), false);
            s_str.AppendFormat("<span class=\"%s\">%s</span>", g_pchDebugLayoutAttributeValueClass, szEncoded);
            V_BasicHtmlEntityEncode(szEncoded, sizeof(szEncoded), pProp->m_strName.Get(), pProp->m_strName.Length(), false);
            s_str.AppendFormat("<span class=\"%s\">\"</span>", g_pchDebugLayoutAttributeNameClass);
        }
        vecProperties.PurgeAndDeleteElements();
    }

    s_str.Append(bHasChildren ? "&gt;" : " /&gt;");
    static_cast<CLabel*>(pRow)->SetText(s_str.String(), 3);
}

} // namespace panorama
