// src: RTTI (.?AVCStylePropertyWashColor@panorama@@, client.dll:0xb4b4b0, 150 B);
//      str "transparent" @ 0xcc3658, "None" @ 0xe36940;
//      uses shared panorama_style_props_p19.h.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_style_p16.h"
#include "source2/panorama_style_border.h"
#include "source2/panorama_style_props_p19.h"

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: imp:tier0.dll!V_stricmp_fast
}

namespace panorama {

extern bool FUN_b34550(CStyleColor* pColor, const char* pszText, const char** ppEnd); // src: client.dll:0xb34550

class CStylePropertyWashColorOps : public CStylePropertyWashColor {
public:
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue); // src: client.dll:0xb4b4b0 (150 B)
};

// client.dll:0xb4b4b0 (150 B)
bool CStylePropertyWashColorOps::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    (void)sym;
    CStyleColor* pColor = &m_Color;
    if (V_stricmp_fast("transparent", pszValue) == 0) {
        pColor->r = 0;
        pColor->g = 0;
        pColor->b = 0;
        pColor->a = 0;
        m_bSet = true;
        return true;
    }
    if (V_stricmp_fast("None", pszValue) == 0) {
        pColor->r = 255;
        pColor->g = 255;
        pColor->b = 255;
        pColor->a = 255;
        m_bSet = true;
        return true;
    }
    if (FUN_b34550(pColor, pszValue, nullptr)) {
        m_bSet = true;
        return true;
    }
    return false;
}

} // namespace panorama
