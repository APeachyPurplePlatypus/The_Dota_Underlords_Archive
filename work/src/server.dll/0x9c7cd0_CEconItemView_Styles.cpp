// src: RTTI .?AVCEconItemView@@, .?AVCDACItemDefinition@@; public TF2 econ_item_view.cpp CEconItemView::GetSkin and
//      GetPlayerDisplayModel (the style of the item first, then the definition's own value).
#include "source2/econ_item_view_styles.h"

// server.dll:0x9c7cd0 (296 B)
const char* CEconItemView::GetPlayerDisplayModel(int iClass) const {
    const CDACItemDefinition* pData = GetStaticData();
    if (!pData) {
        return nullptr;
    }
    if (GetStaticData()->GetNumStyles()) {
        const CEconItemVisuals* pVisuals = GetStaticData()->GetVisuals();
        const CEconStyleInfo* pStyle = pVisuals->GetStyleInfo(GetStyle());
        if (pStyle && pStyle->GetPlayerDisplayModel()) {
            return pStyle->GetPlayerDisplayModel();
        }
    }
    return pData->GetPlayerDisplayModel(iClass);
}

// server.dll:0x9c7e00 (290 B)
int CEconItemView::GetSkin() const {
    if (GetStaticData()->GetNumStyles()) {
        const CEconItemVisuals* pVisuals = GetStaticData()->GetVisuals();
        const CEconStyleInfo* pStyle = pVisuals->GetStyleInfo(GetStyle());
        return pStyle ? pStyle->GetSkin() : -1;
    }
    return GetStaticData()->GetSkin();
}
