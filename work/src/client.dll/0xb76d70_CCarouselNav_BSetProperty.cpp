// src: RTTI (.?AVCCarouselNav@panorama@@ in client.dll),
//      str "carouselid" @ 0xcd38e8, "maxpips" @ 0xcd38f8, "wraparound" @ 0xcd3900,
//      "steps" @ 0xcd390c, "ignoredisabledchildren" @ 0xcd3918, "disablenav" @ 0xcd3930, "DisableNav" @ 0xcd3940.
// panorama::CCarouselNav::BSetProperty (client.dll:0xb76d70, 709 B).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"
#include "source2/tier1/utlstring.h"

extern "C" __declspec(dllimport) int V_atoi(const char* pchStr);

namespace panorama {

bool BParseBool(const char* pchValue, bool* pbOut); // src: client.dll:0xb3bdc0 guess: name

class CCarouselNav : public CPanel2D {
public:
    bool BSetProperty(CPanoramaSymbol symName, const char* pchValue) override; // slot 26: client.dll:0xb76d70

    CUtlString m_sCarouselID;         // +0x20
    CPanelHandle m_hCarousel;         // +0x28
    int32_t m_nMaxPips;               // +0x30
    int32_t m_nStep;                  // +0x34
    bool m_bWrapAround;               // +0x38
    int32_t m_nSelectedIndex;         // +0x3c
    int32_t m_nPendingIndex;          // +0x40
    bool m_bIgnoreDisabledChildren;   // +0x44
    CPanel2D* m_pItemPips;            // +0x48
    CPanel2D* m_pPreviousItemButton;  // +0x50
    CPanel2D* m_pNextItemButton;      // +0x58
};
static_assert(offsetof(CCarouselNav, m_nMaxPips) == 0x30, "CCarouselNav::m_nMaxPips");
static_assert(offsetof(CCarouselNav, m_bWrapAround) == 0x38, "CCarouselNav::m_bWrapAround");
static_assert(offsetof(CCarouselNav, m_bIgnoreDisabledChildren) == 0x44, "CCarouselNav::m_bIgnoreDisabledChildren");
static_assert(sizeof(CCarouselNav) == 0x60, "CCarouselNav size");

// client.dll:0xb76d70 (709 B)
bool CCarouselNav::BSetProperty(CPanoramaSymbol symName, const char* pchValue) {
    static CPanoramaSymbol s_symCarouselID("carouselid");
    static CPanoramaSymbol s_symMaxPips("maxpips");
    static CPanoramaSymbol s_symWrapAround("wraparound");
    static CPanoramaSymbol s_symSteps("steps");
    static CPanoramaSymbol s_symIgnoreDisabledChildren("ignoredisabledchildren");
    static CPanoramaSymbol s_symDisableNav("disablenav");

    if (symName == s_symCarouselID) {
        m_sCarouselID = pchValue;
        return true;
    }
    if (symName == s_symMaxPips) {
        m_nMaxPips = V_atoi(pchValue);
        return true;
    }
    if (symName == s_symWrapAround) {
        return BParseBool(pchValue, &m_bWrapAround);
    }
    if (symName == s_symSteps) {
        m_nStep = V_atoi(pchValue);
    } else if (symName == s_symIgnoreDisabledChildren) {
        return BParseBool(pchValue, &m_bIgnoreDisabledChildren);
    } else if (symName == s_symDisableNav) {
        m_pPanel->AddClass("DisableNav");
        return true;
    }
    return CPanel2D::BSetProperty(symName, pchValue);
}

} // namespace panorama
