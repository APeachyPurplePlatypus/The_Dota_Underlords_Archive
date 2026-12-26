#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include "source2/panorama_style_p16.h"
#include "source2/panorama_style_border.h"
#include "source2/panorama_style_props_p19.h"

namespace panorama {

extern bool FUN_b3a290(float* pOut, const char* pszText, const char** ppEnd); // src: client.dll:0xb3a290
extern bool FUN_b3a190(float* pOut, const char* pszText, const char** ppEnd); // src: client.dll:0xb3a190

class CStylePropertyLineHeightOps : public CStylePropertyLineHeight {
public:
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue); // src: client.dll:0xb4c670 (107 B)
};

bool CStylePropertyLineHeightOps::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    if (sym.m_nId != g_SymLineHeight.m_nId)
        return false;
    bool bOK;
    if (!FUN_b3a290(&m_flLineHeight, pszValue, nullptr))
        bOK = FUN_b3a190(&m_flLineHeight, pszValue, nullptr);
    else
        bOK = true;
    if (bOK)
        m_bSet = true;
    return bOK;
}

} // namespace panorama
