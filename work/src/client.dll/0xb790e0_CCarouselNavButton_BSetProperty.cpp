// src: RTTI (.?AVCCarouselNavButton@panorama@@; client.dll:0xb790e0, 197 B);
//      str "carouselid";
//      uses canonical source2/panorama/panel2d.h.
// guess: member name (m_strCarouselID).
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#include "source2/panorama/panel2d.h"

namespace panorama {

struct CPanelUtlString {
    void Set(const char* pchValue); // src: client.dll:0xbf6550
    void* m_pData;
};

class CCarouselNavButton : public CPanel2D {
public:
    bool BSetProperty(CPanoramaSymbol symName, const char* pchValue);     // src: client.dll:0xb790e0 (197 B)
    bool BaseBSetProperty(CPanoramaSymbol symName, const char* pchValue); // src: client.dll:0xaf6260

    CPanelUtlString m_strCarouselID; // +0x20
};
static_assert(offsetof(CCarouselNavButton, m_strCarouselID) == 0x20, "CCarouselNavButton::m_strCarouselID");

bool CCarouselNavButton::BSetProperty(CPanoramaSymbol symName, const char* pchValue) {
    static CPanoramaSymbol s_symCarouselID("carouselid");
    if (symName == s_symCarouselID) {
        m_strCarouselID.Set(pchValue);
        return true;
    }
    return BaseBSetProperty(symName, pchValue);
}

} // namespace panorama
