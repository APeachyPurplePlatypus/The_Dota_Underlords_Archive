// src: RTTI (.?AVCHTMLSimpleNavigationWrapper@panorama@@, .?AVCHTML@panorama@@).
// panorama::CHTMLSimpleNavigationWrapper gamepad analog handler:
//   CHTMLSimpleNavigationWrapper::OnGamePadAnalog (client.dll:0xb801e0, 383 B, 5 chunks)
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_NEW
#include <math.h>

#include "source2/client_panorama_html.h"
#include "source2/panorama/iuiinputengine.h"
#include "source2/panorama_panels_p21.h"

namespace panorama {

// client.dll:0xb801e0 (383 B, 5 chunks)
bool CHTMLSimpleNavigationWrapper::OnGamePadAnalog(const GamePadData_t& code) {
    if (m_bForwarding)
        return false;
    m_bForwarding = true;
    if (!m_pHTMLPanel) {
        const char* pchId = m_symWrappedId.String();
        IUIPanel* pFound = m_pPanel->FindChildTraverse(pchId);
        m_pHTMLPanel = pFound ? static_cast<CHTML*>(pFound->ClientPtr()) : nullptr;
    }

    if (code.m_eCode == 25 || code.m_eCode == 43) {
        IUIInputEngine* pInput = UIEngine() ? UIEngine()->UIInputEngine() : nullptr;
        float flDeadZone = pInput->GetAnalogDeadZone(25) * 0.5f;
        CHTML* pTarget = m_pHTMLPanel;
        float flY = code.m_flAnalogY;
        float flX = code.m_flAnalogX;
        if (fabsf(flY) > flDeadZone) {
            pTarget->ScrollBy(false, flY * (-15.0f * 0.001f), 1.0f, false, nullptr);
        }
        if (fabsf(flX) > flDeadZone) {
            pTarget->ScrollBy(true, flX * (15.0f * 0.001f), 1.0f, false, nullptr);
        }
    } else if (code.m_eCode != 26 && code.m_eCode != 33 && code.m_eCode != 38) {
        m_pHTMLPanel->HandleHTMLGamePadAnalog(code, nullptr);
    }

    bool bResult = CPanel2D::OnGamePadAnalog(code);
    m_bForwarding = false;
    return bResult;
}

} // namespace panorama
