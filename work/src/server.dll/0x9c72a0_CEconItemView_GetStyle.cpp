// src: RTTI .?AVCEconItemView@@ (slot 15); public TF2 econ_item_view.cpp CEconItemView::GetStyle.
#include "source2/server_econ_item_view.h"

// server.dll:0x9c72a0 (176 B)
style_index_t CEconItemView::GetStyle() const {
    if (INVALID_STYLE_INDEX != m_nOverrideStyle) {
        return m_nOverrideStyle;
    }
    CEconAttrSOCData* pSOCData = GetSOCData();
    if (pSOCData) {
        return pSOCData->GetStyle();
    }
    return 0;
}
