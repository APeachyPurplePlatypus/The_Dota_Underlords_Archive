// src: RTTI (.?AVCUI_PageManager@@ in client.dll:0x93d7a0)
// Reconstructed CUI_PageManager::~CUI_PageManager.

#include "../../include/source2/client_ui_page_manager.h"

CUI_PageManager::~CUI_PageManager() {
    PurgeAndDeleteElements(m_mapPagesB);
    PurgeAndDeleteElements(m_mapPagesA);
}
