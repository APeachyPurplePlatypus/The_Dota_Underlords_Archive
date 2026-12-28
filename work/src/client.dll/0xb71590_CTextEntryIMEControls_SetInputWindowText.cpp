// src: RTTI (.?AVCTextEntryIMEControls@panorama@@ in client.dll);
//      str "TextEntryIMEReadingString" (client.dll:0xcd2858), "NoReadingString" (client.dll:0xcd2878);
//      imp:tier0.dll!V_UTF32ToUTF8, imp:tier0.dll!g_pMemAlloc;
//      header source2/panorama/textentry_ime_controls.h, source2/tier1/strtools_autoencode.h.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama/textentry_ime_controls.h"
#include "source2/tier1/strtools_autoencode.h"

namespace panorama {

// client.dll:0xb71590 (1146 B)
void CTextEntryIMEControls::SetInputWindowText(const uchar32* pwszText) {
    if (!m_pInputWindow.Get()) {
        if (pwszText && *pwszText) {
            m_pInputWindow.SetClient<CLabel>(new CLabel(this, nullptr));
            m_pInputWindow.Get()->m_pPanel->AddClass("TextEntryIMEReadingString");
            m_pInputWindow.Get()->m_pPanel->SetAcceptsFocus(false);
        }
    }
    if (m_pInputWindow.Get()) {
        m_pInputWindow.Get()->SetText(pwszText ? CStrAutoEncode(pwszText).ToString() : nullptr, 0);
        bool bNoText = (pwszText == nullptr || *pwszText == 0);
        m_pInputWindow.Get()->m_pPanel->SetHasClass("NoReadingString", bNoText);
    }
}

} // namespace panorama
