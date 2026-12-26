// src: RTTI (.?AVCUI_Root@@ in client.dll:0x943b80)
// Reconstructed CUI_Root::FireGameEvent.

#include "../../include/source2/client_ui_root.h"

void CUI_Root::FireGameEvent(IGameEvent* pEvent) {
    if (pEvent->GetID() == m_nWatchedEventId) {
        HandleWatchedEvent();
    }
}
