// src: RTTI (.?AVCTextEntry@panorama@@ in client.dll, 0xb66270, 1541 B, 5 chunks);
//      vtables 0xcd19a0 (CPanel2D), 0xcd1c28 (ITextInputControl), 0xcd1ca0 (IIMEUITextField);
//      header source2/panorama_panel2d.h.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "include/text_input_daisywheel.h"
#include "source2/panorama/textentry_ime_controls.h"
#include "source2/panorama_panel2d.h"

namespace panorama {

// client.dll:0xb66270 (1541 B, 5 chunks: 0xb66270 + 0xb66281 + 0xb6634d + 0xb663d2 + 0xb6655a)
CTextEntry::~CTextEntry() {
    if (m_hTextInputHandler.Get())
        delete m_hTextInputHandler.Get();

    for (int i = 0; i < m_vecUndo.Count(); ++i)
        delete[] m_vecUndo[i];
    m_vecUndo.RemoveAll();

    for (int i = 0; i < m_vecRedo.Count(); ++i)
        delete[] m_vecRedo[i];
    m_vecRedo.RemoveAll();

    if (!m_bAllowCopyPaste) {
        for (int i = 0; i < m_vecText.Count(); ++i)
            m_vecText[i] = 0;
    }

    if (m_hAutoComplete.Get()) {
        if (CPanel2D* pAutoComplete = m_hAutoComplete.Get()) {
            delete pAutoComplete;
            m_hAutoComplete.SetClient<CPanel2D>(nullptr);
        }
    }

    if (m_pIMEControls.Get()) {
        if (CTextEntryIMEControls* pControls = m_pIMEControls.Get()) {
            delete pControls;
            m_pIMEControls.SetClient<CTextEntryIMEControls>(nullptr);
        }
    }
}

} // namespace panorama
