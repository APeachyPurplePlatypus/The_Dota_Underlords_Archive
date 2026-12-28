// src: RTTI CStylePropertyBackgroundColor, client.dll:0xcc5508 slot 6 (0xb3efd0)
#include "include/w168_panorama_fillcolor.h"

namespace panorama {

extern CStyleSymbol g_SymBackgroundColor; // src: client.dll:0x1122c3f
extern CStyleSymbol g_SymBackgroundColorOpacity; // src: client.dll:0x1122c3a
bool BParseStyleFloat(float* pOut, const char* pszText, const char** ppEnd); // src: client.dll:0xb3a290
bool BParseFillBrushList(CFillBrushCollection::CBrushVector* pBrushes, const char* pchString,
                         const char* pchUnknown, float flOpacity); // src: client.dll:0xb386f0

bool CStylePropertyBackgroundColor::BSetFromString(CStyleSymbol symParsedName, const char* pchString) {
    constexpr float unsetOpacity = -1.0f;
    constexpr float fullOpacity = 1.0f;
    const char* text = pchString;
    if (symParsedName.m_nId == g_SymBackgroundColor.m_nId) {
        m_flOpacity = unsetOpacity;
        auto* list = &m_Brushes;
        auto* brushes = list->Base();
        for (short i = 0; i < list->m_nCount; ++i)
            brushes[i].m_Brush.Purge();
        list->m_nCount = 0;
        return BParseFillBrushList(list, text, nullptr, fullOpacity);
    }

    float opacity;
    if (symParsedName.m_nId != g_SymBackgroundColorOpacity.m_nId ||
        !BParseStyleFloat(&opacity, text, &pchString))
        return false;

    m_Brushes.RemoveAllElements();
    m_flOpacity = opacity;
    return true;
}

} // namespace panorama
