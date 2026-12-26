// src: RTTI (.?AVCStylePropertyPosition@panorama@@, client.dll:0xb46010, 259 B);
//      uses shared source2/panorama_style_props_p19.h & source2/panorama_style_border.h.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama_style_border.h"
#include "source2/panorama_style_props_p19.h"

namespace panorama {

extern CStyleSymbol g_SymX; // src: client.dll:0x11221ae
extern CStyleSymbol g_SymY; // src: client.dll:0x1123143
extern CStyleSymbol g_SymZ; // src: client.dll:0x11231d8

class CStylePropertyPositionOps : public CStylePropertyPosition {
public:
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue); // src: client.dll:0xb46010 (259 B)
};

// client.dll:0xb46010 (259 B)
bool CStylePropertyPositionOps::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    if (sym.m_nId == g_SymPosition.m_nId) {
        if (!CStyleLength::BParseLength(&m_X, pszValue, &pszValue, 1.0f)) {
            return false;
        }
        if (!CStyleLength::BParseLength(&m_Y, pszValue, &pszValue, 1.0f)) {
            return false;
        }
        if (!CStyleLength::BParseLength(&m_Z, pszValue, &pszValue, 1.0f)) {
            return false;
        }
        return true;
    } else if (sym.m_nId == g_SymX.m_nId) {
        return CStyleLength::BParseLength(&m_X, pszValue, &pszValue, 1.0f);
    } else if (sym.m_nId == g_SymY.m_nId) {
        return CStyleLength::BParseLength(&m_Y, pszValue, &pszValue, 1.0f);
    } else if (sym.m_nId == g_SymZ.m_nId) {
        return CStyleLength::BParseLength(&m_Z, pszValue, &pszValue, 1.0f);
    }
    return false;
}

} // namespace panorama
