// src: RTTI .?AVCStylePropertyUIScale@panorama@@ (client.dll); parses "<n>%" components via client.dll:0xb3a4a0
// Style property parse method; compiled with --toolset 14.29.30037 --profile valve -- /fp:fast /I work/include

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_style_p16.h"
#include "source2/panorama_style_border.h"
#include "source2/panorama_style_props_p19.h"

namespace panorama {

extern CStyleSymbol g_SymUIScaleX; // guess: per-axis symbol name; src: client.dll:0x1122b0e
extern CStyleSymbol g_SymUIScaleY; // guess: per-axis symbol name; src: client.dll:0x11231df
extern CStyleSymbol g_SymUIScaleZ; // guess: per-axis symbol name; src: client.dll:0x1122dd0
extern bool FUN_b3a4a0(float* pOut, const char* pszText, const char** ppEnd); // src: client.dll:0xb3a4a0

class CStylePropertyUIScaleOps : public CStylePropertyUIScale {
public:
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue); // src: client.dll:0xb4af20 (386 B)
};

bool CStylePropertyUIScaleOps::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    if (sym.m_nId == g_SymUIScale.m_nId) {
        if (!FUN_b3a4a0(&m_vScale.x, pszValue, &pszValue)) {
            return false;
        }
        m_vScale.x *= 0.01f;
        pszValue = SkipStyleWhitespace(pszValue);
        if (pszValue && *pszValue) {
            if (!FUN_b3a4a0(&m_vScale.y, pszValue, &pszValue)) {
                return false;
            }
            m_vScale.y *= 0.01f;
            if (!FUN_b3a4a0(&m_vScale.z, pszValue, &pszValue)) {
                return false;
            }
            m_vScale.z *= 0.01f;
            return true;
        }
        m_vScale.y = m_vScale.x;
        m_vScale.z = m_vScale.x;
        return true;
    }
    if (sym.m_nId == g_SymUIScaleX.m_nId) {
        if (!FUN_b3a4a0(&m_vScale.x, pszValue, &pszValue)) {
            return false;
        }
        m_vScale.x *= 0.01f;
        return true;
    }
    if (sym.m_nId == g_SymUIScaleY.m_nId) {
        if (!FUN_b3a4a0(&m_vScale.y, pszValue, &pszValue)) {
            return false;
        }
        m_vScale.y *= 0.01f;
        return true;
    }
    if (sym.m_nId == g_SymUIScaleZ.m_nId) {
        if (!FUN_b3a4a0(&m_vScale.z, pszValue, &pszValue)) {
            return false;
        }
        m_vScale.z *= 0.01f;
        return true;
    }
    return false;
}

} // namespace panorama
