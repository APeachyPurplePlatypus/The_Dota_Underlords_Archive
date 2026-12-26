// client.dll:0xbb3ed0 (1111 B): text-input settings property parser used by panorama::CTextEntry::BSetProperty
// (client.dll:0xb67020, member at CTextEntry+0xf0); the struct's constructor is client.dll:0xbb3ea0.
// src: str "textinputid", "textinputcancellable", "textinputdoneactionstring", "textinputclass",
//      "textinputhidesuggestions", "textinputautocaps", "textinputdoublespace", "textinputmode",
//      "headerlabel", "headerdetaillabel"
// guess: the struct name TextInputSettings_t (no RTTI) and the member name at +0x20 (see the member).
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/tier1/utlstring.h"
#include "../../include/source2/panorama/panorama_types.h"

extern "C" {
__declspec(dllimport) int V_atoi(const char* str);
}

namespace panorama {

bool ParseBool(const char* pchValue, bool* pbOut);   // src: client.dll:0xb3bdc0
uint32_t ParseTextEntryModeEnum(const char* pszName); // src: client.dll:0xbb3db0

struct TextInputSettings_t { // guess: name
    bool m_bCancellable;              // +0x00 src: str "textinputcancellable"; ctor default true
    bool m_bHideSuggestions;          // +0x01 src: str "textinputhidesuggestions"
    bool m_bDoubleSpace;              // +0x02 src: str "textinputdoublespace"
    bool m_bAutoCaps;                 // +0x03 src: str "textinputautocaps"
    CUtlString m_strID;               // +0x08 src: str "textinputid"
    CUtlString m_strClass;            // +0x10 src: str "textinputclass"
    CUtlString m_strDoneActionString; // +0x18 src: str "textinputdoneactionstring"
    CUtlString m_strDoneAction;       // +0x20 guess: name; a CUtlString by layout (zeroed by ctor 0xbb3ea0, purged by ~CTextEntry), no property sets it
    CUtlString m_strHeaderLabel;      // +0x28 src: str "headerlabel"
    CUtlString m_strHeaderDetailLabel;// +0x30 src: str "headerdetaillabel"
    uint32_t m_eMode;                 // +0x38 src: str "textinputmode"

    bool BSetProperty(CPanoramaSymbol symName, const char* pchValue);
};

bool TextInputSettings_t::BSetProperty(CPanoramaSymbol symName, const char* pchValue) {
    static CPanoramaSymbol s_symID("textinputid");
    static CPanoramaSymbol s_symCancellable("textinputcancellable");
    static CPanoramaSymbol s_symDoneActionString("textinputdoneactionstring");
    static CPanoramaSymbol s_symClass("textinputclass");
    static CPanoramaSymbol s_symHideSuggestions("textinputhidesuggestions");
    static CPanoramaSymbol s_symAutoCaps("textinputautocaps");
    static CPanoramaSymbol s_symDoubleSpace("textinputdoublespace");
    static CPanoramaSymbol s_symMode("textinputmode");
    static CPanoramaSymbol s_symHeaderLabel("headerlabel");
    static CPanoramaSymbol s_symHeaderDetailLabel("headerdetaillabel");

    if (symName.m_nId == s_symID.m_nId) {
        m_strID = pchValue;
        return true;
    }
    if (symName.m_nId == s_symCancellable.m_nId) {
        m_bCancellable = V_atoi(pchValue) != 0;
        return true;
    }
    if (symName.m_nId == s_symDoneActionString.m_nId) {
        m_strDoneActionString = pchValue;
        return true;
    }
    if (symName.m_nId == s_symClass.m_nId) {
        m_strClass = pchValue;
        return true;
    }
    if (symName.m_nId == s_symHideSuggestions.m_nId) {
        m_bHideSuggestions = V_atoi(pchValue) != 0;
        return true;
    }
    if (symName.m_nId == s_symAutoCaps.m_nId) {
        m_bAutoCaps = false;
        return ParseBool(pchValue, &m_bAutoCaps);
    }
    if (symName.m_nId == s_symDoubleSpace.m_nId) {
        m_bDoubleSpace = false;
        return ParseBool(pchValue, &m_bDoubleSpace);
    }
    if (symName.m_nId == s_symMode.m_nId) {
        m_eMode = ParseTextEntryModeEnum(pchValue);
        return true;
    }
    if (symName.m_nId == s_symHeaderLabel.m_nId) {
        m_strHeaderLabel = pchValue;
        return true;
    }
    if (symName.m_nId == s_symHeaderDetailLabel.m_nId) {
        m_strHeaderDetailLabel = pchValue;
        return true;
    }
    return false;
}

} // namespace panorama
