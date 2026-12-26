// src: RTTI (.?AVCStylePropertyForegroundColor@panorama@@, client.dll:0xb4c810, 157 B);
//      str "panorama::CFillBrush::Purge" (client.dll:0xb3d620), "panorama::CFillBrushCollection::FillBrush_t";
//      uses shared source2/panorama_fillcolor_p17.h.
// guess: BParseProperty - clears existing brush entries and parses the foreground fill brush collection.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama_fillcolor_p17.h"

namespace panorama {

// client.dll:0xb386f0: parses a fill brush collection string with default opacity.
extern bool CFillBrushCollection_Parse(CFillBrushCollection::CBrushVector* pBrushes, const char* pszValue, const char** ppEnd, float flDefaultOpacity);

class CStylePropertyForegroundColorParse : public CStyleProperty {
public:
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue); // src: client.dll:0xb4c810 (157 B)

    CFillBrushCollection::CBrushVector m_Brushes; // +0x10..+0x30
};
static_assert(offsetof(CStylePropertyForegroundColorParse, m_Brushes) == 0x10, "m_Brushes");

// client.dll:0xb4c810 (157 B)
bool CStylePropertyForegroundColorParse::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    (void)sym;
    CFillBrushCollection::CBrushVector* pBrushes = &m_Brushes;
    CFillBrushCollection::FillBrush_t* pBase = pBrushes->Base();
    for (short i = 0; i < pBrushes->m_nCount; ++i) {
        pBase[i].m_Brush.Purge();
    }
    pBrushes->m_nCount = 0;
    return CFillBrushCollection_Parse(pBrushes, pszValue, nullptr, 1.0f);
}

} // namespace panorama
