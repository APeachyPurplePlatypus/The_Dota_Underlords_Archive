// src: RTTI (.?AVCAnimatedImageStrip@panorama@@ in client.dll;
//      str "defaultframe" @ 0xcd0e80, str "frametime" @ 0xcd0e90, str "animating" @ 0xcd0ea0;
//      imp:tier0.dll!V_atoi)
// Reconstructed Source 2 panorama::CAnimatedImageStrip method (1 RVA in client.dll, +438 B):
//   CAnimatedImageStrip::BSetProperty (0xb63e50, 438 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/panorama_panel2d.h"

extern "C" {
__declspec(dllimport) int V_atoi(const char* str);
}

namespace panorama {

struct CImageStripSymInit {
    uint16_t m_nId;
    explicit CImageStripSymInit(const char* pszName); // src: client.dll:0xaff4f0
};
static_assert(sizeof(CImageStripSymInit) == 2, "CImageStripSymInit size");

struct CImageStripHelpers {
    static bool ParseDouble(double* pOut, const char* pszVal, bool bFlag);                // src: client.dll:0xb3add0
    static bool ParseBool(const char* pszVal, bool* pOut);                                // src: client.dll:0xb3bdc0
    static bool BaseSetProperty(CPanel2D* pSelf, CPanoramaSymbol sym, const char* pszVal); // src: client.dll:0xaf6260
};

// client.dll:0xb63e50 (438 B)
bool CAnimatedImageStrip::BSetProperty(const CPanoramaSymbol& symName, const char* pchValue) {
    static CImageStripSymInit s_symDefaultFrame("defaultframe");
    static CImageStripSymInit s_symFrameTime("frametime");
    static CImageStripSymInit s_symAnimating("animating");

    uint16_t nId = symName.m_nId;
    if (nId == s_symDefaultFrame.m_nId) {
        m_nDefaultFrame = V_atoi(pchValue);
        return true;
    }
    if (nId == s_symFrameTime.m_nId) {
        double dVal = 0.0;
        if (!CImageStripHelpers::ParseDouble(&dVal, pchValue, false)) {
            return false;
        }
        m_flFrameTime = static_cast<float>(dVal);
        return true;
    }
    if (nId == s_symAnimating.m_nId) {
        return CImageStripHelpers::ParseBool(pchValue, &m_bAnimating);
    }
    CPanoramaSymbol symCopy;
    symCopy.m_nId = nId;
    return CImageStripHelpers::BaseSetProperty(this, symCopy, pchValue);
}

} // namespace panorama
