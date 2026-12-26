// src: RTTI (.?AVCNumberEntry@panorama@@; client.dll:0xba5d90, 551 B);
//      str "min", "max", "value", "increment";
//      imp:tier0.dll!V_atoi;
//      uses canonical source2/panorama/panel2d.h.
// guess: helper and member names.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#include "source2/panorama/panel2d.h"

extern "C" {
__declspec(dllimport) int V_atoi(const char* pStr);
}

namespace panorama {

class CNumberEntry : public CPanel2D {
public:
    bool BSetProperty(CPanoramaSymbol symName, const char* pchValue) override; // src: client.dll:0xba5d90 (551 B)
    bool BaseBSetProperty(CPanoramaSymbol symName, const char* pchValue);      // src: client.dll:0xaf6260
    void SetValue(int nValue, bool bClampOrNotify);                            // src: client.dll:0xba68a0

    uint64_t m_nUnk20;    // +0x20
    uint64_t m_nUnk28;    // +0x28
    uint64_t m_nUnk30;    // +0x30
    int32_t m_nMinValue;  // +0x38
    int32_t m_nMaxValue;  // +0x3c
    int32_t m_nIncrement; // +0x40
    int32_t m_nValue;     // +0x44
};
static_assert(offsetof(CNumberEntry, m_nMinValue) == 0x38, "m_nMinValue");
static_assert(offsetof(CNumberEntry, m_nMaxValue) == 0x3c, "m_nMaxValue");
static_assert(offsetof(CNumberEntry, m_nIncrement) == 0x40, "m_nIncrement");
static_assert(offsetof(CNumberEntry, m_nValue) == 0x44, "m_nValue");

bool CNumberEntry::BSetProperty(CPanoramaSymbol symName, const char* pchValue) {
    static CPanoramaSymbol s_symMin("min");
    static CPanoramaSymbol s_symMax("max");
    static CPanoramaSymbol s_symValue("value");
    static CPanoramaSymbol s_symIncrement("increment");

    if (symName == s_symMin) {
        m_nMinValue = V_atoi(pchValue);
        if (m_nValue < m_nMinValue) {
            SetValue(m_nMinValue, true);
        }
        return true;
    }
    if (symName == s_symMax) {
        m_nMaxValue = V_atoi(pchValue);
        if (m_nValue > m_nMaxValue) {
            SetValue(m_nMaxValue, true);
        }
        return true;
    }
    if (symName == s_symValue) {
        SetValue(V_atoi(pchValue), true);
        return true;
    }
    if (symName == s_symIncrement) {
        m_nIncrement = V_atoi(pchValue);
        return true;
    }

    return BaseBSetProperty(symName, pchValue);
}

} // namespace panorama
