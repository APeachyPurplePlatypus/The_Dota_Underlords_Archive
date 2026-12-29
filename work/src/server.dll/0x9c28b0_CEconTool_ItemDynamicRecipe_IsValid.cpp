// src: RTTI .?AVCEconTool_ItemDynamicRecipe@@ (vtable slot 5 server.dll:0xf96d50, client slot 7 client.dll:0xea9560);
//      str "%s %d", "Unable to find enough dynamic attributes to hold all the attributes of name %s!".
// CEconTool_ItemDynamicRecipe::IsValid  server.dll:0x9c28b0 / client.dll:0x91ac90 (920 B x2, 1CH)
#include "source2/econ_dynamic_recipe.h"

bool CEconTool_ItemDynamicRecipe::IsValid() const {
    CUtlVector<CUtlString>* pVecErrors = &m_vecErrors;

    if (!m_bStaticRecipe) {
        CUtlVector<const CEconItemAttributeDefinition*> vecUsedAttribs;
        for (int i = 0; i < m_vecComponents.Count(); ++i) {
            const char* pszAttribName = m_vecComponents[i]->GetTypeName();
            const CEconItemAttributeDefinition* pAttr = nullptr;
            int nIndex = 1;
            while (!pAttr) {
                CFmtStr fmtAttrName("%s %d", pszAttribName, nIndex++);
                const CEconItemAttributeDefinition* pFound =
                    static_cast<const CEconItemSchema*>(ItemSystem()->GetItemSchema())
                        ->GetAttributeDefinitionByName(fmtAttrName.Access());
                if (!pFound) {
                    break;
                }
                if (!vecUsedAttribs.HasElement(pFound)) {
                    pAttr = pFound;
                }
            }
            SCHEMA_INIT_CHECK(
                pAttr != nullptr,
                CFmtStr("Unable to find enough dynamic attributes to hold all the attributes of name %s!",
                        pszAttribName));
            vecUsedAttribs.AddToTail(pAttr);
        }
    }

    for (int i = 0; i < m_vecComponents.Count(); ++i) {
        m_vecComponents[i]->BFinalizeInit(pVecErrors);
    }

    if (m_vecErrors.Count() > 0) {
        return false;
    }

    return true;
}
