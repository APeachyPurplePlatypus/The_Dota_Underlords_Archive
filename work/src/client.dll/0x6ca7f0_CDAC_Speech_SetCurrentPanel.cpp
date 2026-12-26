// src: object client.dll:0x10af378 (RTTI .?AVCDAC_Speech@@); callers pass CDAC_UI_UnderlordScenePanel pointers (0xda121, 0x22ba13)
#include "source2/dac_speech.h"

// client.dll:0x6ca7f0
void CDAC_Speech::SetCurrentPanel(CDAC_UI_UnderlordScenePanel* pPanel) {
    if (!pPanel)
        return;

    for (int i = m_vecPanels.Count() - 1; i >= 0; --i) {
        if (pPanel == m_vecPanels[i])
            m_vecPanels.Remove(i);
    }
    m_vecPanels.AddToTail(pPanel);
}
