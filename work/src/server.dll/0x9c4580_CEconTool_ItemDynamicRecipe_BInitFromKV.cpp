// src: RTTI CEconTool_ItemDynamicRecipe; str "usage", "static_recipe", "disable_delete", "context_menu_prompt",
//      "context_menu_confirm", "context_menu_confirm_title".
// CEconTool_ItemDynamicRecipe::BInitFromKV  server.dll:0x9c4580 / client.dll:0x91c960 (542 B, 3 chunks)
// Recipe: game area, 14.29 (30133) valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include /Iwork/include/source2
#include "source2/econ_dynamic_recipe.h"
#include "source2/tier1/keyvalues.h"

bool CEconTool_ItemDynamicRecipe::BInitFromKV(KeyValues* pKVDef, CUtlVector<CUtlString>* pVecErrors) {
    m_bStaticRecipe = false;
    m_bDisableDelete = false;

    if (!IEconTool::BInitFromKV(pKVDef, pVecErrors))
        return false;

    static CKeyValuesSymbol s_symUsage("usage");
    KeyValues* pUsageKV = pKVDef->FindKey(s_symUsage);
    m_bStaticRecipe = pUsageKV->GetBool("static_recipe");
    m_bDisableDelete = pUsageKV->GetBool("disable_delete");
    m_pszContextMenuPrompt = g_pEconSymbolTable->AddString(pUsageKV->GetString("context_menu_prompt", nullptr));
    m_pszContextMenuConfirm = g_pEconSymbolTable->AddString(pUsageKV->GetString("context_menu_confirm", nullptr));
    m_pszContextMenuConfirmTitle = g_pEconSymbolTable->AddString(pUsageKV->GetString("context_menu_confirm_title", nullptr));

    if (!BParseDynamicRecipeComponents(pUsageKV, &m_vecComponents, pVecErrors, this) && !pVecErrors)
        return false;

    SCHEMA_INIT_SUCCESS();
}
