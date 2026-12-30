// src: RTTI .?AVCHTML@panorama@@ (client.dll vtable 0xcd4b68, slot 8); method and modifier names:
//      public panorama CPanel2D / Steamworks SDK ISteamHTMLSurface::KeyDown / ButtonCode_t
// Reconstructed Source 2 panorama::CHTML method:
//   OnKeyDown (0xb82710, 3 chunks 0xb82710/0xb82b9a/0xb82c33, 1457 B).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/client_panorama_html.h"

namespace panorama {

// src: public SDK inputsystem/ButtonCode.h ButtonCode_t
enum HTMLButtonCode_t {
    k_eKeyMinus = 49,
    k_eKeyEqual = 50,
    k_eKeyPadMinus = 62,
    k_eKeyPadPlus = 63,
    k_eKeyEnter = 64,
    k_eKeySpace = 65,
    k_eKeyTab = 67,
    k_eKeyEscape = 70,
    k_eKeyHome = 74,
    k_eKeyEnd = 75,
    k_eKeyPageUp = 76,
    k_eKeyPageDown = 77,
    k_eKeyUp = 88,
    k_eKeyLeft = 89,
    k_eKeyDown = 90,
    k_eKeyRight = 91,
    k_eKeyF1 = 92,
    k_eKeyF2 = 93,
    k_eKeyF3 = 94,
    k_eKeyF4 = 95,
    k_eKeyF5 = 96,
    k_eKeyF6 = 97,
    k_eKeyF7 = 98,
    k_eKeyF8 = 99,
    k_eKeyF9 = 100,
    k_eKeyF10 = 101,
};

static inline uint32_t HTMLKeyModifiers(uint32_t unModifiers) {
    uint32_t eModifiers = k_eHTMLKeyModifier_None;
    if (unModifiers & 0x03) {
        eModifiers |= k_eHTMLKeyModifier_CtrlDown;
    }
    if (unModifiers & 0x0c) {
        eModifiers |= k_eHTMLKeyModifier_AltDown;
    }
    if (unModifiers & 0x30) {
        eModifiers |= k_eHTMLKeyModifier_ShiftDown;
    }
    return eModifiers;
}

static inline uint32_t ClampKeyRepeatStep(uint8_t nRepeats) {
    uint32_t unSteps = static_cast<uint32_t>(nRepeats) + 2u;
    return (unSteps < 6u) ? unSteps : 6u;
}

// client.dll:0xb82710 (3 chunks, 1457 B)
bool CHTML::OnKeyDown(const KeyData_t& code) {
    bool bSendToBrowser = true;
    m_bKeyDown = true;
    bool bRet = true;

    switch (code.m_nKeyCode) {
    case k_eKeyEnter:
        if (m_bShowPopup) {
            break;
        }
        // fallthrough
    case k_eKeyF1:
    case k_eKeyF2:
    case k_eKeyF3:
    case k_eKeyF4:
    case k_eKeyF6:
    case k_eKeyF7:
    case k_eKeyF8:
    case k_eKeyF9:
    case k_eKeyF10:
        CPanel2D::OnKeyDown(code);
        bRet = false;
        break;

    case k_eKeyF5:
        if (g_pHTMLUIEngine->GetHTMLSurface()) {
            g_pHTMLUIEngine->GetHTMLSurface()->Reload(m_unBrowserHandle);
        }
        bSendToBrowser = false;
        break;

    case k_eKeyTab:
        if (m_bScalePageToUI || code.IsControlDown() || code.IsAltDown()) {
            bRet = false;
        }
        break;

    case k_eKeyEscape:
        bRet = false;
        bSendToBrowser = false;
        break;

    case k_eKeyUp:
        if (m_bUseCustomWheel) {
            bSendToBrowser = m_FormFocus.m_bHasFocus;
            if (!m_bShowPopup && !m_FormFocus.m_bHasFocus) {
                ScrollBy(false, static_cast<float>(static_cast<int32_t>(ClampKeyRepeatStep(code.m_nRepeats))) * -5.0f, 0.0f, false, nullptr);
            }
        }
        break;

    case k_eKeyLeft:
        if (code.IsControlDown() || code.IsAltDown()) {
            return false;
        }
        if (m_bUseCustomWheel) {
            bSendToBrowser = m_FormFocus.m_bHasFocus;
            if (!m_bShowPopup && !m_FormFocus.m_bHasFocus) {
                ScrollBy(true, static_cast<float>(static_cast<int32_t>(ClampKeyRepeatStep(code.m_nRepeats))) * -5.0f, 0.0f, false, nullptr);
            }
        }
        break;

    case k_eKeyDown:
        if (m_bUseCustomWheel) {
            bSendToBrowser = m_FormFocus.m_bHasFocus;
            if (!m_bShowPopup && !m_FormFocus.m_bHasFocus) {
                ScrollBy(false, static_cast<float>(static_cast<int32_t>(ClampKeyRepeatStep(code.m_nRepeats))) * 5.0f, 0.0f, false, nullptr);
            }
        }
        break;

    case k_eKeyRight:
        if (code.IsControlDown() || code.IsAltDown()) {
            return false;
        }
        if (m_bUseCustomWheel) {
            bSendToBrowser = m_FormFocus.m_bHasFocus;
            if (!m_bShowPopup && !m_FormFocus.m_bHasFocus) {
                ScrollBy(true, static_cast<float>(static_cast<int32_t>(ClampKeyRepeatStep(code.m_nRepeats))) * 5.0f, 0.0f, false, nullptr);
            }
        }
        break;

    case k_eKeyPageDown:
        if (code.IsControlDown() || code.IsAltDown()) {
            bSendToBrowser = !m_bUseCustomWheel;
            bRet = false;
        } else if (m_bUseCustomWheel && !m_bShowPopup && !m_FormFocus.m_bHasFocus) {
            ScrollBy(false, static_cast<float>(m_nDesiredHeight), 0.0f, false, nullptr);
        }
        break;

    case k_eKeySpace:
        if (m_bUseCustomWheel) {
            bSendToBrowser = m_FormFocus.m_bHasFocus;
            if (!m_bShowPopup && !m_FormFocus.m_bHasFocus) {
                ScrollBy(false, static_cast<float>(m_nDesiredHeight), 0.0f, false, nullptr);
            }
        }
        break;

    case k_eKeyPageUp:
        bSendToBrowser = !m_bUseCustomWheel;
        if (code.IsControlDown() || code.IsAltDown()) {
            bRet = false;
        } else if (m_bUseCustomWheel && !m_bShowPopup && !m_FormFocus.m_bHasFocus) {
            ScrollBy(false, -static_cast<float>(m_nDesiredHeight), 0.0f, false, nullptr);
        }
        break;

    case k_eKeyHome:
        if (m_bUseCustomWheel) {
            bSendToBrowser = m_FormFocus.m_bHasFocus;
            if (!m_bShowPopup && !m_FormFocus.m_bHasFocus) {
                ScrollBy(false, -(static_cast<float>(m_nContentHeight) + m_ScrollVert.m_flOffset), 0.0f, false, nullptr);
            }
        }
        break;

    case k_eKeyEnd:
        if (m_bUseCustomWheel) {
            bSendToBrowser = m_FormFocus.m_bHasFocus;
            if (!m_bShowPopup && !m_FormFocus.m_bHasFocus) {
                ScrollBy(false, static_cast<float>(m_nContentHeight) - static_cast<float>(m_nDesiredHeight), 0.0f, false, nullptr);
            }
        }
        // fallthrough (missing break in original)
    case k_eKeyEqual:
    case k_eKeyPadPlus:
        if (code.IsControlDown()) {
            AdjustZoom(0.2f, false);
        }
        break;

    case k_eKeyMinus:
    case k_eKeyPadMinus:
        if (code.IsControlDown()) {
            AdjustZoom(-0.2f, false);
        }
        break;
    }

    if (bSendToBrowser && g_pHTMLUIEngine->GetHTMLSurface()) {
        IHTMLInputEngine* pInput = g_pHTMLUIEngine->UIInputEngine();
        IHTMLSurface* pSurface = g_pHTMLUIEngine->GetHTMLSurface();
        pSurface->KeyDown(m_unBrowserHandle, pInput->GetNativeKeyCode(code.m_nKeyCode), HTMLKeyModifiers(code.m_unModifiers), false);
    }
    return bRet;
}

} // namespace panorama
