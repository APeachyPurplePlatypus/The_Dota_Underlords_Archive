// src: RTTI (.?AVCDynamicRecipeComponentSpecificItem@CEconTool_ItemDynamicRecipe@@);
//      disasm server.dll:0x9c3430 / client.dll:0x91b810 (488 B, 7 ch x2).
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/dynamic_recipe_components_g12.h"

bool CDynamicRecipeComponentSpecificItem::BVerifyItemName(
    CUtlVector<CRecipeComponentString>* pErrors) { // src: server.dll:0x9c3430, client.dll:0x91b810 (488 B, 7 ch x2)
    const char* pszName = m_sItemName.m_pString;
    CRecipeItemDefRef* pDef = GetRecipeItemSchemaHost()->m_Lookup.FindItemDefByName(&pszName);
    if (!pDef) {
        CRecipeComponentString sErr;
        sErr.Set(CFmtStrN256("CDynamicRecipeComponentSpecificItem has invalid item name: %s", m_sItemName.Get()).Access());
        if (pErrors) {
            pErrors->AddToTail(sErr);
        }
        return false;
    } else {
        uint32_t nDefIndex;
        if (pErrors && pErrors->Count() != 0) {
            m_nItemDefIndex = *pDef->GetDefIndex(&nDefIndex);
        } else {
            m_nItemDefIndex = *pDef->GetDefIndex(&nDefIndex);
        }
        return !pErrors || pErrors->Count() == 0;
    }
}
