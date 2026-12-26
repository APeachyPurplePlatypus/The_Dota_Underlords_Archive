#pragma once
// src: RTTI (.?AVCStyleProperty@panorama@@, .?AVCStylePropertyTextShadow@panorama@@,
//            .?AVCStylePropertyTextAlign@panorama@@ in client.dll);
//      imp:tier0.dll!?V_stristr_fast@@YAPEBDPEBD0@Z;
//      str "left", "center", "right", "justify";
//      verified against client.dll:0xb4c1c0, 0xb50d50, 0xb7b9b0.
// Standalone Source 2 Panorama CSS style text-align parser, text-shadow clone & HTML init params header
// (reads frozen panorama_style_props2_p20.h and tier1_containers.h 100% read-only;
//  zero frozen-header edits, zero shadow structs, zero opaque filler).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <new>

#include "source2/panorama_style_props2_p20.h"
#include "source2/tier1_containers.h"

__declspec(dllimport) const char* V_stristr_fast(const char* pStr, const char* pSearch); // src: imp:tier0.dll!?V_stristr_fast@@YAPEBDPEBD0@Z

namespace panorama {

// 1. CStylePropertyTextAlign::BParseProperty (inherits frozen CStylePropertyTextAlign read-only)
class CStylePropertyTextAlignOps : public CStylePropertyTextAlign {
public:
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue); // client.dll:0xb4c1c0 (196 B)
};

// 2. Real-class Clone factory on frozen CStylePropertyTextShadow (client.dll:0xb50d50, 186 B)
CStyleProperty* CloneStylePropertyTextShadow(const CStylePropertyTextShadow* pSrc);

// 3. HTML browser creation parameters copy-ctor (client.dll:0xb7b9b0, 164 B, exact-refs)
struct CHTMLUtlString : public CUtlString {
    CHTMLUtlString() { m_pString = nullptr; }
    CHTMLUtlString(const CHTMLUtlString& rhs) {
        m_pString = nullptr;
        Set(rhs.Get());
    }
};
static_assert(sizeof(CHTMLUtlString) == sizeof(CUtlString), "CHTMLUtlString size");

struct CHTMLBrowserInitParams {
    bool m_bPopup;                // +0x00
    CHTMLUtlString m_sInitialURL; // +0x08
    CHTMLUtlString m_sUserAgent;  // +0x10
    bool m_bAllowJS;              // +0x18
    bool m_bTransparent;          // +0x19
    CHTMLUtlString m_sReferer;    // +0x20
    bool m_bIgnoreCertErrors;     // +0x28

    CHTMLBrowserInitParams(const CHTMLBrowserInitParams& rhs);
};
static_assert(offsetof(CHTMLBrowserInitParams, m_sInitialURL) == 0x08, "CHTMLBrowserInitParams::m_sInitialURL");
static_assert(offsetof(CHTMLBrowserInitParams, m_sUserAgent) == 0x10, "CHTMLBrowserInitParams::m_sUserAgent");
static_assert(offsetof(CHTMLBrowserInitParams, m_sReferer) == 0x20, "CHTMLBrowserInitParams::m_sReferer");
static_assert(offsetof(CHTMLBrowserInitParams, m_bIgnoreCertErrors) == 0x28, "CHTMLBrowserInitParams::m_bIgnoreCertErrors");

} // namespace panorama
