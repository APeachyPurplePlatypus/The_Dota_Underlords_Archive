// src: RTTI .?AVCStylePropertyFlowChildren@panorama@@ (client.dll); str "none" @ 0xd1bf00, "down" @ 0xcc86e8, "up" @ 0xcc86f0,
//      "down-wrap" @ 0xcc86f8, "down-wrap-left" @ 0xcc8708, "right-wrap" @ 0xcc8718, "up-wrap" @ 0xcc8728, "left-wrap" @ 0xcc8730
// Style property parse method; compiled with --toolset 14.29.30037 --profile valve -- /fp:fast /I work/include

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

class CStylePropertyFlowChildrenOps : public CStylePropertyFlowChildren {
public:
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue); // src: client.dll:0xb44810 (399 B)
};

bool CStylePropertyFlowChildrenOps::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    (void)sym;
    if (V_stricmp_fast("none", pszValue) == 0) {
        m_eFlow = 1;
        return true;
    }
    if (V_stricmp_fast("down", pszValue) == 0) {
        m_eFlow = 2;
        return true;
    }
    if (V_stricmp_fast("right", pszValue) == 0) {
        m_eFlow = 3;
        return true;
    }
    if (V_stricmp_fast("up", pszValue) == 0) {
        m_eFlow = 4;
        return true;
    }
    if (V_stricmp_fast("left", pszValue) == 0) {
        m_eFlow = 5;
        return true;
    }
    if (V_stricmp_fast("down-wrap", pszValue) == 0) {
        m_eFlow = 6;
        return true;
    }
    if (V_stricmp_fast("down-wrap-left", pszValue) == 0) {
        m_eFlow = 10;
        return true;
    }
    if (V_stricmp_fast("right-wrap", pszValue) == 0) {
        m_eFlow = 7;
        return true;
    }
    if (V_stricmp_fast("up-wrap", pszValue) == 0) {
        m_eFlow = 8;
        return true;
    }
    if (V_stricmp_fast("left-wrap", pszValue) == 0) {
        m_eFlow = 9;
        return true;
    }
    return false;
}

} // namespace panorama
