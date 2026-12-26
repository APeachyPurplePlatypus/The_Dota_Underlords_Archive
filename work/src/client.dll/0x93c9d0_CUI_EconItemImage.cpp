// src: RTTI (.?AVCUI_EconItemImage@@ in client.dll:0x93c9d0)
// Reconstructed CUI_EconItemImage::Clone.

#include "../../include/source2/client_ui_econ_item_image.h"

CUI_EconItemImage* CUI_EconItemImage::Clone() {
    if (!IsClonable()) {
        return nullptr;
    }
    CUI_EconItemImage* pClone = new CUI_EconItemImage(GetParentClient(), nullptr);
    InitClonedPanel(pClone); // IUIPanelClient slot 76
    return pClone;
}
