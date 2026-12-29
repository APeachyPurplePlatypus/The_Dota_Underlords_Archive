// src: RTTI .?AVCEconTool_ItemDynamicRecipe@@ (called by scalar deleting dtor server.dll:0x9c2870 / client.dll:0x91ac50).
// CEconTool_ItemDynamicRecipe::~CEconTool_ItemDynamicRecipe  server.dll:0x9c4310 / client.dll:0x91c6f0 (614 B x2, 5 chunks)
#include "source2/econ_dynamic_recipe.h"

CEconTool_ItemDynamicRecipe::~CEconTool_ItemDynamicRecipe() {
    m_vecComponents.PurgeAndDeleteElements();
}
