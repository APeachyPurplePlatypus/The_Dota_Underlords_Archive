#pragma once
// src: RTTI (.?AVCDynamicRecipeComponentCriteriaMatch@CEconTool_ItemDynamicRecipe@@ in server.dll & client.dll);
//      disasm server.dll:0x9c3640 / client.dll:0x91ba20 (98 B x2, str "allow_bundles");
//      reads frozen source2/dynamic_recipe_components_g12.h read-only.
// Canonical Source 2 CDynamicRecipeComponentCriteriaMatch header.

#include <stddef.h>
#include <stdint.h>

#include "source2/dynamic_recipe_components_g12.h"
#include "source2/gameeventmanager.h"

class CDynamicRecipeComponentCriteriaBase : public CDynamicRecipeComponentBaseFields {
public:
    bool BInitFromKVBase(KeyValues* pKV, void* pSchema, void* pErrors); // src: server.dll:0x9c5290, client.dll:0x91d640
};
static_assert(sizeof(CDynamicRecipeComponentCriteriaBase) == 0x68, "CDynamicRecipeComponentCriteriaBase size");

class CDynamicRecipeComponentCriteriaMatch : public CDynamicRecipeComponentCriteriaBase {
public:
    bool m_bAllowBundles; // +0x68

    bool BInitFromKV(KeyValues* pKV, void* pSchema, void* pErrors); // src: server.dll:0x9c3640, client.dll:0x91ba20 (98 B x2)
};
static_assert(offsetof(CDynamicRecipeComponentCriteriaMatch, m_bAllowBundles) == 0x68, "m_bAllowBundles");
