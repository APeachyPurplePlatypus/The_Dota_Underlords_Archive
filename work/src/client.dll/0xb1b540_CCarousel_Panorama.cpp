// src: RTTI (.?AVCCarousel@panorama@@ in client.dll)
// Reconstructed Source 2 panorama::CCarousel method (1 RVA in client.dll):
//   OnNavigate (0xb1b540, 308 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/panorama_panel2d.h"

namespace panorama {

class ICarouselUIEngine {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34();
    virtual IUIPanel* GetPanelFromHandle(const CPanelHandle& hPanel); // slot 35 (+0x118)
};
extern ICarouselUIEngine* g_pCarouselUIEngine; // src: client.dll:0x1121670

// client.dll:0xb1b540 (308 B)
bool CCarousel::OnNavigate(int32_t nRepeats, uint8_t eDir) {
    if (m_bWrap) {
        switch (eDir) {
        case 1:
        case 4:
            return OnMoveRight(nRepeats);
        case 2:
        case 8:
            return OnMoveLeft(nRepeats);
        default:
            return false;
        }
    }

    CPanel2D* pFocused = nullptr;
    if (m_pFocusedChild.m_Handle != g_InvalidPanelHandle && g_pCarouselUIEngine) {
        IUIPanel* pUI = g_pCarouselUIEngine->GetPanelFromHandle(m_pFocusedChild.m_Handle);
        if (pUI) {
            pFocused = static_cast<CPanel2D*>(pUI->ClientPtr());
        } else {
            m_pFocusedChild.m_Handle = g_InvalidPanelHandle;
        }
    }
    int32_t nIndex = pFocused ? m_pPanel->GetChildIndex(pFocused->UIPanel()) : -1;

    switch (eDir) {
    case 1:
    case 4:
        if (nIndex < m_pPanel->GetChildCount() - 1) {
            return OnMoveRight(nRepeats);
        }
        break;
    case 2:
    case 8:
        if (nIndex > 0) {
            return OnMoveLeft(nRepeats);
        }
        break;
    default:
        break;
    }
    return false;
}

} // namespace panorama
