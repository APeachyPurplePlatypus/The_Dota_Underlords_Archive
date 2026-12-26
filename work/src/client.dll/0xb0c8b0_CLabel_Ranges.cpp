// src: RTTI .?AVCLabel@panorama@@ (vtable client.dll:0xcc0520); str "event:", "javascript:", "LabelHREF",
//      "onmouseout=\"", "onmouseover=\"". guess: the names without a string.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_panel2d.h"
#include <string.h>

extern "C" __declspec(dllimport) int _V_strncmp(const char* s1, const char* s2, int n);       // src: imp:tier0.dll!_V_strncmp
extern "C" __declspec(dllimport) int _V_strnicmp_fast(const char* s1, const char* s2, int n); // src: imp:tier0.dll!_V_strnicmp_fast

namespace panorama {

// client.dll:0xb0c8b0
bool CLabel::FireRangeEvent(CUtlVector<CUtlString>* pvecEvents, int nEvent) {
    if (!pvecEvents || !pvecEvents->IsValidIndex(nEvent))
        return false;

    const char* pchEvent = pvecEvents->Element(nEvent).Get();
    if (_V_strncmp(pchEvent, "event:", 6) == 0) {
        const char* pchEnd = pchEvent + 6;
        IUIEvent* pEvent = UIEngine()->CreateEventFromString(UIPanel(), pchEnd, &pchEnd);
        if (!pEvent)
            return false;
        UIEngine()->DispatchEvent(pEvent);
        return true;
    }
    if (_V_strncmp(pchEvent, "javascript:", 11) == 0) {
        UIEngine()->RunScript(UIPanel(), pchEvent + 11, "LabelHREF", 0, 0, false);
        return true;
    }
    return false;
}

// client.dll:0xb0e260
bool CLabel::OnTextBufferChanged(const CPanelPtr<IUIPanel>& pPanel, ILabelTextBuffer* pBuffer, int nFirstChanged) {
    if (m_HTML.m_pBuffer == pBuffer)
        ParseMarkup(pBuffer->GetText() + nFirstChanged, nFirstChanged != 0, true);
    m_bTextChanged = true;
    m_pPanel->InvalidateSizeAndPosition();
    return true;
}

// The next two do the work of ParseEventAttribute with a fixed name. The three functions follow each other in the shipped
// module and belong to the same source file. These two are not byte-identical yet (260 of 273 bytes: the shipped code has a
// second exit without a value).
// client.dll:0xb0fe60
int CLabel::ParseMouseOutAttribute(const char* pchTag) {
    bool bInQuotes = false;
    for (const char* pch = pchTag; *pch; ++pch) {
        if (!bInQuotes && *pch == '>')
            break;
        if (*pch == '"') {
            bInQuotes = !bInQuotes;
        } else if (!bInQuotes && _V_strnicmp_fast(pch, "onmouseout=\"", 12) == 0) {
            const char* pchValue = pch + 12;
            for (const char* pchEnd = pchValue; *pchEnd && *pchEnd != '>'; ++pchEnd) {
                if (*pchEnd == '"') {
                    if (!m_pvecMouseOutEvents)
                        m_pvecMouseOutEvents = new CUtlVector<CUtlString>();
                    int nEvent = m_pvecMouseOutEvents->AddToTail();
                    m_pvecMouseOutEvents->Element(nEvent).SetDirect(pchValue, (int)(pchEnd - pchValue));
                    return nEvent;
                }
            }
            return -1;
        }
    }
    return -1;
}

// client.dll:0xb0ff80
int CLabel::ParseMouseOverAttribute(const char* pchTag) {
    bool bInQuotes = false;
    for (const char* pch = pchTag; *pch; ++pch) {
        if (!bInQuotes && *pch == '>')
            break;
        if (*pch == '"') {
            bInQuotes = !bInQuotes;
        } else if (!bInQuotes && _V_strnicmp_fast(pch, "onmouseover=\"", 13) == 0) {
            const char* pchValue = pch + 13;
            for (const char* pchEnd = pchValue; *pchEnd && *pchEnd != '>'; ++pchEnd) {
                if (*pchEnd == '"') {
                    if (!m_pvecMouseOverEvents)
                        m_pvecMouseOverEvents = new CUtlVector<CUtlString>();
                    int nEvent = m_pvecMouseOverEvents->AddToTail();
                    m_pvecMouseOverEvents->Element(nEvent).SetDirect(pchValue, (int)(pchEnd - pchValue));
                    return nEvent;
                }
            }
            return -1;
        }
    }
    return -1;
}

// client.dll:0xb100a0
int CLabel::ParseEventAttribute(const char* pchTag, const char* pchAttribute, CUtlVector<CUtlString>** ppvecEvents) {
    int nAttributeLength = (int)strlen(pchAttribute);
    bool bInQuotes = false;
    for (const char* pch = pchTag; *pch; ++pch) {
        if (!bInQuotes && *pch == '>')
            break;
        if (*pch == '"') {
            bInQuotes = !bInQuotes;
        } else if (!bInQuotes && _V_strnicmp_fast(pch, pchAttribute, nAttributeLength) == 0) {
            const char* pchValue = pch + (int)strlen(pchAttribute);
            for (const char* pchEnd = pchValue; *pchEnd && *pchEnd != '>'; ++pchEnd) {
                if (*pchEnd == '"') {
                    if (!*ppvecEvents)
                        *ppvecEvents = new CUtlVector<CUtlString>();
                    int nEvent = (*ppvecEvents)->AddToTail();
                    (*ppvecEvents)->Element(nEvent).SetDirect(pchValue, (int)(pchEnd - pchValue));
                    return nEvent;
                }
            }
            return -1;
        }
    }
    return -1;
}

// client.dll:0xb107c0
void CLabel::ClearRanges() {
    for (int i = 0; i < m_vecRanges.Count(); ++i) {
        LabelTextRange_t& range = m_vecRanges[i];
        if (range.m_pStyle)
            UIEngine()->FreePanelStyle(range.m_pStyle);
        if (range.m_bOwnsInlinePanel) {
            IUIPanel* pPanel = m_pPanel->FindChild(range.m_strInlinePanelID.Get());
            if (pPanel)
                delete pPanel->ClientPtr();
        }
    }
    m_vecRanges.RemoveAll();
    m_pHoverRange = nullptr;
    m_pMouseDownRange = nullptr;
    if (m_pvecLinkEvents) {
        delete m_pvecLinkEvents;
        m_pvecLinkEvents = nullptr;
    }
    if (m_pvecMouseOverEvents) {
        delete m_pvecMouseOverEvents;
        m_pvecMouseOverEvents = nullptr;
    }
    if (m_pvecMouseOutEvents) {
        delete m_pvecMouseOutEvents;
        m_pvecMouseOutEvents = nullptr;
    }
    if (m_pvecContextMenuEvents) {
        delete m_pvecContextMenuEvents;
        m_pvecContextMenuEvents = nullptr;
    }
}

} // namespace panorama
