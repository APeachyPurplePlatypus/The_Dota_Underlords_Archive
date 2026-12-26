// src: RTTI (.?AVCStylePropertyTransform3D@panorama@@, client.dll:0xb4cdb0, 472 B);
//      str "none" @ 0xd1bf00; imp (tier0.dll!V_stricmp_fast, tier0.dll!g_pMemAlloc);
//      uses shared source2/panorama_style_p16.h & source2/panorama_style_border.h.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama_style_p16.h"
#include "source2/panorama_style_border.h"

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: tier0.dll!V_stricmp_fast
}

namespace panorama {

extern bool BParseTransform3D(CTransform3D** ppOut, const char* pszText, const char** ppEnd, float flDefault); // src: client.dll:0xb3b330

class CStylePropertyTransform3DParse : public CStylePropertyTransform3D {
public:
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue); // src: guess - parses transform3d function list (client.dll:0xb4cdb0, 472 B)
};

// client.dll:0xb4cdb0 (472 B)
bool CStylePropertyTransform3DParse::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    (void)sym;
    m_bMatrixDirty = true;
    m_vecTransforms.PurgeAndDeleteElements();
    if (!V_stricmp_fast(pszValue, "none") || *pszValue == '\0') {
        m_bIsInterpolating = true;
        return true;
    }
    do {
        CTransform3D* pTransform = nullptr;
        if (!BParseTransform3D(&pTransform, pszValue, &pszValue, 1.0f)) {
            return false;
        }
        CTransform3D* pParsed = pTransform;
        if (pParsed) {
            m_bMatrixDirty = true;
            m_vecTransforms.AddToTail(pParsed);
            m_bIsInterpolating = true;
        }
        pszValue = SkipStyleWhitespace(pszValue);
    } while (*pszValue != '\0');
    m_bIsInterpolating = true;
    return true;
}

} // namespace panorama
