// src: RTTI .?AVCStylePropertyAlign@panorama@@ (client.dll); horizontal keywords via client.dll:0xb391d0, vertical via client.dll:0xb3c190
// Style property parse method; compiled with --toolset 14.29.30037 --profile valve -- /fp:fast /I work/include

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_style_p16.h"
#include "source2/panorama_style_border.h"
#include "source2/panorama_style_props_p19.h"

namespace panorama {

extern CStyleSymbol g_SymHorizontalAlign; // guess: per-axis symbol name; src: client.dll:0x1121dad
extern CStyleSymbol g_SymVerticalAlign;   // guess: per-axis symbol name; src: client.dll:0x1122dd1
extern bool FUN_b391d0(uint8_t* pOut, const char* pszText, const char** ppEnd); // src: client.dll:0xb391d0
extern bool FUN_b3c190(uint8_t* pOut, const char* pszText, const char** ppEnd); // src: client.dll:0xb3c190

class CStylePropertyAlignOps : public CStylePropertyAlign {
public:
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue); // src: client.dll:0xb480f0 (149 B)
};

bool CStylePropertyAlignOps::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    if (sym.m_nId == g_SymAlign.m_nId) {
        if (!FUN_b391d0(&m_eHorizontal, pszValue, &pszValue)) {
            return false;
        }
        if (!FUN_b3c190(&m_eVertical, pszValue, &pszValue)) {
            return false;
        }
        return true;
    }
    if (sym.m_nId == g_SymHorizontalAlign.m_nId) {
        return FUN_b391d0(&m_eHorizontal, pszValue, &pszValue);
    }
    if (sym.m_nId == g_SymVerticalAlign.m_nId) {
        return FUN_b3c190(&m_eVertical, pszValue, &pszValue);
    }
    return false;
}

} // namespace panorama
