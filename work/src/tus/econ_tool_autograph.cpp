// src: RTTI .?AVCEconTool_Autograph@@ (vtable server.dll:0xf98718), str "autograph attribute"
#include "source2/econ_item_def_attributes.h"
#include "source2/econ_item_tools.h"

// server.dll:0x9c2690 / client.dll:0x91aa70 (336 B)
bool CEconTool_Autograph::CanApplyTo(const IEconItemInterface* pTool, const IEconItemInterface* pToolSubject) const {
    const CEconItemDefinition* pItemDef = pToolSubject->GetItemDefinition();
    if (!pItemDef || pItemDef->m_pTool) {
        return false;
    }

    static CSchemaAttributeDefHandle pAttrib_Autograph("autograph attribute");
    if (FindAttribute(pToolSubject, pAttrib_Autograph)) {
        return false;
    }
    return true;
}
