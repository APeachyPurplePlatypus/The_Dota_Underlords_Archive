// src: RTTI .?AVCStylePropertyTextOverflow@panorama@@, .?AVCStylePropertyMixBlendMode@panorama@@ (client.dll)
//      str "clip" @ 0xccca48, "ellipsis" @ 0xcc7a08, "shrink" @ 0xcc7a14, "normal" @ 0xd72298, "multiply" @ 0xcc9100, "screen" @ 0xcc910c
// Style property parse methods; compiled with --toolset 14.29.30037 --profile valve -- /fp:fast

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_style_p16.h"
#include "source2/panorama_style_border.h"
#include "source2/panorama_style_props_p19.h"

extern "C" {
__declspec(dllimport) int _V_strnicmp_fast(const char* s1, const char* s2, int n); // src: imp:tier0.dll!_V_strnicmp_fast
}

namespace panorama {

class CStylePropertyTextOverflowOps : public CStylePropertyTextOverflow {
public:
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue); // src: client.dll:0xb43920 (165 B)
};

class CStylePropertyMixBlendModeOps : public CStylePropertyMixBlendMode {
public:
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue); // src: client.dll:0xb47cf0 (172 B)
};

bool CStylePropertyTextOverflowOps::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    (void)sym;
    const char* psz = SkipStyleWhitespace(pszValue);
    if (_V_strnicmp_fast(psz, "clip", 5) == 0) {
        m_eOverflow = 0;
        return true;
    }
    if (_V_strnicmp_fast(psz, "ellipsis", 9) == 0) {
        m_eOverflow = 1;
        return true;
    }
    if (_V_strnicmp_fast(psz, "shrink", 7) == 0) {
        m_eOverflow = 2;
        return true;
    }
    return false;
}

bool CStylePropertyMixBlendModeOps::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    (void)sym;
    const char* psz = SkipStyleWhitespace(pszValue);
    if (_V_strnicmp_fast(psz, "normal", 7) == 0) {
        m_eBlendMode = 0;
        m_bSet = true;
        return true;
    }
    if (_V_strnicmp_fast(psz, "multiply", 9) == 0) {
        m_eBlendMode = 1;
        m_bSet = true;
        return true;
    }
    if (_V_strnicmp_fast(psz, "screen", 7) == 0) {
        m_eBlendMode = 2;
        m_bSet = true;
        return true;
    }
    return false;
}

} // namespace panorama
