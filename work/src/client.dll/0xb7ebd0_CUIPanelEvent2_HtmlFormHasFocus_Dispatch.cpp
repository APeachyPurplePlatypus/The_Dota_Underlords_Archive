// src: RTTI (.?AV?$CUIPanelEvent2@UHtmlFormHasFocus_t@panorama@@PEBD@panorama@@, client.dll:0xb7ebd0, 389 B);
//      uses canonical source2/panorama_event.h.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama_event.h"

namespace panorama {

struct CHtmlFormOwnedString {
    char* m_pString; // +0x00

    CHtmlFormOwnedString() : m_pString(nullptr) {}
    CHtmlFormOwnedString(const CHtmlFormOwnedString& rhs) : m_pString(nullptr) {
        Set(rhs.m_pString ? rhs.m_pString : "");
    }
    ~CHtmlFormOwnedString() {
        if (m_pString) {
            Purge();
        }
    }

    void Set(const char* pchValue); // src: client.dll:0xbf7c40
    void Purge();                   // src: client.dll:0xaf4d00
};
static_assert(sizeof(CHtmlFormOwnedString) == 0x08, "CHtmlFormOwnedString size");

struct HtmlFormHasFocus_t {
    bool m_bHasFocus;                    // +0x00 (offset +0x18 in event)
    CHtmlFormOwnedString m_strFormName;  // +0x08 (offset +0x20 in event)
    CHtmlFormOwnedString m_strFieldName; // +0x10 (offset +0x28 in event)
    bool m_bFieldFlag0;                  // +0x18 (offset +0x30 in event)
    bool m_bFieldFlag1;                  // +0x19 (offset +0x31 in event)
    CHtmlFormOwnedString m_strValue;     // +0x20 (offset +0x38 in event)
    bool m_bExtra;                       // +0x28 (offset +0x40 in event)
};
static_assert(offsetof(HtmlFormHasFocus_t, m_strFormName) == 0x08, "HtmlFormHasFocus_t::m_strFormName");
static_assert(offsetof(HtmlFormHasFocus_t, m_strFieldName) == 0x10, "HtmlFormHasFocus_t::m_strFieldName");
static_assert(offsetof(HtmlFormHasFocus_t, m_bFieldFlag0) == 0x18, "HtmlFormHasFocus_t::m_bFieldFlag0");
static_assert(offsetof(HtmlFormHasFocus_t, m_bFieldFlag1) == 0x19, "HtmlFormHasFocus_t::m_bFieldFlag1");
static_assert(offsetof(HtmlFormHasFocus_t, m_strValue) == 0x20, "HtmlFormHasFocus_t::m_strValue");
static_assert(offsetof(HtmlFormHasFocus_t, m_bExtra) == 0x28, "HtmlFormHasFocus_t::m_bExtra");
static_assert(sizeof(HtmlFormHasFocus_t) == 0x30, "HtmlFormHasFocus_t size");

bool CallDispatch(const CUIPanelEvent2<HtmlFormHasFocus_t, const char*>* pEvent, const CUtlAbstractDelegate& del) {
    return pEvent->Dispatch(del);
}

template class CUIPanelEvent2<HtmlFormHasFocus_t, const char*>;

} // namespace panorama
