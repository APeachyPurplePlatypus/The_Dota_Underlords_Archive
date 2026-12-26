// src: RTTI (.?AVCCountdown@panorama@@; client.dll:0xba6c60, 584 B);
//      str "start-time", "end-time", "update-interval", "time-dialog-variable";
//      imp:tier0.dll!V_atoi64, V_atoui64, V_atof;
//      uses canonical source2/panorama/panel2d.h.
// guess: helper and member names.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#include "source2/panorama/panel2d.h"

extern "C" {
__declspec(dllimport) int64_t V_atoi64(const char* pStr);
__declspec(dllimport) uint64_t V_atoui64(const char* pStr);
__declspec(dllimport) double V_atof(const char* pStr);
}

namespace panorama {

class CCountdownString {
public:
    bool IsEqual(const char* pchStr) const; // src: client.dll:0xbf74c0
    void Set(const char* pchStr);           // src: client.dll:0xbf6550

    char* m_pString; // +0x00
};

class CCountdown : public CPanel2D {
public:
    bool BSetProperty(CPanoramaSymbol symName, const char* pchValue) override; // src: client.dll:0xba6c60 (584 B)
    bool BaseBSetProperty(CPanoramaSymbol symName, const char* pchValue);      // src: client.dll:0xaf6260
    void OnCountdownPropertyChanged();                                         // src: client.dll:0xba7320

    int64_t m_nStartTime;                // +0x20
    uint64_t m_nEndTime;                 // +0x28
    float m_flUpdateInterval;            // +0x30
    uint32_t m_nUnk34;                   // +0x34
    CCountdownString m_strTimeDialogVar; // +0x38
};
static_assert(offsetof(CCountdown, m_nStartTime) == 0x20, "m_nStartTime");
static_assert(offsetof(CCountdown, m_nEndTime) == 0x28, "m_nEndTime");
static_assert(offsetof(CCountdown, m_flUpdateInterval) == 0x30, "m_flUpdateInterval");
static_assert(offsetof(CCountdown, m_strTimeDialogVar) == 0x38, "m_strTimeDialogVar");

bool CCountdown::BSetProperty(CPanoramaSymbol symName, const char* pchValue) {
    static CPanoramaSymbol s_symStartTime("start-time");
    static CPanoramaSymbol s_symEndTime("end-time");
    static CPanoramaSymbol s_symUpdateInterval("update-interval");
    static CPanoramaSymbol s_symTimeDialogVar("time-dialog-variable");

    if (symName == s_symStartTime) {
        int64_t nStartTime = V_atoi64(pchValue);
        if (m_nStartTime != nStartTime) {
            m_nStartTime = nStartTime;
            OnCountdownPropertyChanged();
        }
        return true;
    }
    if (symName == s_symEndTime) {
        uint64_t nEndTime = V_atoui64(pchValue);
        if (m_nEndTime != nEndTime) {
            m_nEndTime = nEndTime;
            OnCountdownPropertyChanged();
        }
        return true;
    }
    if (symName == s_symUpdateInterval) {
        float flInterval = static_cast<float>(V_atof(pchValue));
        if (m_flUpdateInterval != flInterval) {
            m_flUpdateInterval = flInterval;
            OnCountdownPropertyChanged();
        }
        return true;
    }
    if (symName == s_symTimeDialogVar) {
        if (!m_strTimeDialogVar.IsEqual(pchValue)) {
            m_strTimeDialogVar.Set(pchValue);
            OnCountdownPropertyChanged();
        }
        return true;
    }

    return BaseBSetProperty(symName, pchValue);
}

} // namespace panorama
