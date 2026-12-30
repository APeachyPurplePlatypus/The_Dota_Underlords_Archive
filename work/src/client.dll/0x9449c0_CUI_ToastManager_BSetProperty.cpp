// src: RTTI (.?AVCUI_ToastManager@@) + strings ("toastduration", "maxtoastsvisible",
//      "maxtoastbehavior", "preservefadedtoasts", "delaytime", "addtoaststohead",
//      "deleteoldest", "queue", "true") + client.dll:0x9449c0 (764 B)
#include <cstring>
#include "source2/panorama_panel2d.h"

extern "C" {
__declspec(dllimport) int V_atoi(const char* pszStr);                      // src: imp:tier0.dll!V_atoi
__declspec(dllimport) double V_atof(const char* pszStr);                   // src: imp:tier0.dll!V_atof
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);  // src: imp:tier0.dll!V_stricmp_fast
}

namespace panorama {
bool BParseTime(double* pflOut, const char* pchValue, const char** ppchEnd); // src: guess - client.dll:0xb3add0 (str " ,);")
}

enum EMaxToastBehavior : int32_t {
    k_EMaxToastBehavior_Queue = 0,
    k_EMaxToastBehavior_DeleteOldest = 1,
};

class CUI_ToastManager : public panorama::CPanel2D {
public:
    virtual bool BSetProperty(panorama::CPanoramaSymbol symName, const char* pchValue) override; // src: client.dll:0x9449c0
    void SetMaxToastsVisible(int32_t nMaxToasts); // src: guess - client.dll:0x944cc0

    int32_t m_nActiveToastCount;          // +0x20
    float m_flToastDuration;              // +0x24 // src: str "toastduration"
    int32_t m_nPendingToastCount;         // +0x28
    int32_t m_nMaxToastsVisible;          // +0x2c // src: str "maxtoastsvisible"
    EMaxToastBehavior m_eMaxToastBehavior;// +0x30 // src: str "maxtoastbehavior"
    bool m_bPreserveFadedToasts;          // +0x34 // src: str "preservefadedtoasts"
    float m_flDelayTime;                  // +0x38 // src: str "delaytime"
    bool m_bAddToastsToHead;              // +0x3c // src: str "addtoaststohead"
    bool m_bField3d;                      // +0x3d
};
static_assert(sizeof(CUI_ToastManager) == 0x40, "CUI_ToastManager size");

bool CUI_ToastManager::BSetProperty(panorama::CPanoramaSymbol symName, const char* pchValue) {
    static const panorama::CPanoramaSymbol s_symToastDuration("toastduration");
    static const panorama::CPanoramaSymbol s_symMaxToastsVisible("maxtoastsvisible");
    static const panorama::CPanoramaSymbol s_symMaxToastBehavior("maxtoastbehavior");
    static const panorama::CPanoramaSymbol s_symPreserveFadedToasts("preservefadedtoasts");
    static const panorama::CPanoramaSymbol s_symDelayTime("delaytime");
    static const panorama::CPanoramaSymbol s_symAddToastsToHead("addtoaststohead");

    if (symName == s_symToastDuration) {
        double flDuration = 0.0;
        if (!panorama::BParseTime(&flDuration, pchValue, nullptr))
            return false;
        m_flToastDuration = static_cast<float>(flDuration);
        return true;
    }
    if (symName == s_symMaxToastsVisible) {
        int32_t nMaxToasts = V_atoi(pchValue);
        if (nMaxToasts <= 0)
            return false;
        SetMaxToastsVisible(nMaxToasts);
        return true;
    }
    if (symName == s_symMaxToastBehavior) {
        if (strcmp(pchValue, "deleteoldest") == 0) {
            m_eMaxToastBehavior = k_EMaxToastBehavior_DeleteOldest;
        } else if (strcmp(pchValue, "queue") == 0) {
            m_eMaxToastBehavior = k_EMaxToastBehavior_Queue;
        }
    } else if (symName == s_symPreserveFadedToasts) {
        m_bPreserveFadedToasts = (V_stricmp_fast(pchValue, "true") == 0);
    } else if (symName == s_symDelayTime) {
        m_flDelayTime = static_cast<float>(V_atof(pchValue));
    } else if (symName == s_symAddToastsToHead) {
        m_bAddToastsToHead = (V_stricmp_fast(pchValue, "true") == 0);
    }

    return panorama::CPanel2D::BSetProperty(symName, pchValue);
}
