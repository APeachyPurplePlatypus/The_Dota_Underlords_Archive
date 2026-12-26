#pragma once
// The argument of the panel event HTMLFormHasFocus: the form field of a web page that has the focus.
// src: RTTI .?AV?$CUIPanelEvent2@UHtmlFormHasFocus_t@panorama@@PEBD@panorama@@ (client.dll) for the type name; the layout and the
//      copies from client.dll:0xb7b9b0 (copy constructor), 0xb7a3e0 (default constructor, assignment), 0xb7c4d0 (destructor).
// guess: member names
#include <stddef.h>
#include "../tier1/utlstring.h"

namespace panorama {

struct HtmlFormHasFocus_t {
    HtmlFormHasFocus_t() : m_bFieldFlag0(false), m_bFieldFlag1(false), m_bExtra(true) {}

    bool m_bHasFocus;          // +0x00
    CUtlString m_strFormName;  // +0x08
    CUtlString m_strFieldName; // +0x10
    bool m_bFieldFlag0;        // +0x18
    bool m_bFieldFlag1;        // +0x19
    CUtlString m_strValue;     // +0x20
    bool m_bExtra;             // +0x28; client.dll:0xb812e0 clears it before it sends the event
};
static_assert(offsetof(HtmlFormHasFocus_t, m_strValue) == 0x20, "HtmlFormHasFocus_t::m_strValue");
static_assert(sizeof(HtmlFormHasFocus_t) == 0x30, "HtmlFormHasFocus_t size");

} // namespace panorama
