// src: RTTI (.?AVCSlider@panorama@@; client.dll:0xb73780, 285 B);
//      str "direction", "vertical", "horizontal", "Horizontal";
//      uses canonical source2/panorama/iuipanel.h, panel2d.h.
// guess: member name (m_eDirection) and enum values.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);

namespace panorama {

class CSlider : public CPanel2D {
public:
    bool BSetProperty(CPanoramaSymbol symName, const char* pchValue) override; // src: client.dll:0xb73780 (285 B)
    bool BaseBSetProperty(CPanoramaSymbol symName, const char* pchValue);      // src: client.dll:0xaf6260

    void SetDirection(int32_t eDirection) {
        if (m_eDirection != eDirection) {
            m_eDirection = eDirection;
            m_pPanel->SetHasClass("Horizontal", eDirection == 1);
        }
    }

    uint64_t m_nUnk20;    // +0x20
    uint64_t m_nUnk28;    // +0x28
    uint64_t m_nUnk30;    // +0x30
    uint64_t m_nUnk38;    // +0x38
    uint64_t m_nUnk40;    // +0x40
    uint64_t m_nUnk48;    // +0x48
    uint64_t m_nUnk50;    // +0x50
    uint64_t m_nUnk58;    // +0x58
    int32_t m_eDirection; // +0x60
};
static_assert(offsetof(CSlider, m_eDirection) == 0x60, "CSlider::m_eDirection");

bool CSlider::BSetProperty(CPanoramaSymbol symName, const char* pchValue) {
    static CPanoramaSymbol s_symDirection("direction");
    if (symName == s_symDirection) {
        if (V_stricmp_fast(pchValue, "vertical") == 0) {
            SetDirection(0);
            return true;
        }
        if (V_stricmp_fast(pchValue, "horizontal") == 0) {
            SetDirection(1);
            return true;
        }
    }
    return BaseBSetProperty(symName, pchValue);
}

} // namespace panorama
