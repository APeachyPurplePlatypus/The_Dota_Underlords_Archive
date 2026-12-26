// src: public TF2 econ_item_view.cpp / econ_item_schema.h (styles); str "unlocked styles"; slot 22 of the vtable server.dll:0xf96c08
#include "source2/econ_item_view_styles.h"
#include "source2/econ_item_def_attributes.h"

// server.dll:0x9c7f30 / client.dll:0x932ed0 (453 B)
bool CEconItemView::IsStyleUnlocked(style_index_t unStyle) const {
    const CEconStyleInfo* pStyle = GetStaticData()->GetStyleInfo(unStyle);
    if (pStyle && pStyle->IsAlwaysUnlocked()) {
        return true;
    }

    static CSchemaAttributeDefHandle pAttrib_UnlockedStyles("unlocked styles");
    unsigned int unUnlockedStyles;
    if (FindAttribute(this, pAttrib_UnlockedStyles, &unUnlockedStyles) && (unUnlockedStyles & (1 << unStyle))) {
        return true;
    }
    return false;
}
