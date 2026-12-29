// src: RTTI (.?AVCEconItem@@, .?AVIEconItemInterface@@); str "unlocked styles";
//      public TF2 econ_item.cpp / econ_item_interface.h IsStyleUnlocked (slot 22 of IEconItemInterface).
// Matches both client.dll:0x8e4800 (408 B) and server.dll:0x998380 (408 B).
// Recipe: game/netmsg area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/econ_item_view_styles.h"
#include "source2/econ_item_def_attributes.h"

// client.dll:0x8e4800 / server.dll:0x998380 (408 B)
bool IEconItemInterface::IsStyleUnlocked(style_index_t unStyle) const {
    const CEconStyleInfo* pStyle = GetItemDefinition()->m_pVisuals->GetStyleInfo(unStyle);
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
