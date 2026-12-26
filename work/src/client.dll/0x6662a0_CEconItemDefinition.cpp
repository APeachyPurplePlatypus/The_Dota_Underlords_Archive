// src: RTTI (.?AVCEconItemDefinition@@, .?AVIEconItemDefinition@@ in client.dll & server.dll)
// Reconstructed Source 2 CEconItemDefinition::GetVisualAsset (2 RVAs: client.dll:0x6662a0 & server.dll:0x296a40, 70 B each = +140 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/econ_item_def.h"
#include "../../include/source2/econ_item_tools.h" // item_definition_index_t

// client.dll:0x6662a0 (70 B) / server.dll:0x296a40 (70 B)
EconVisualAsset_t CEconItemDefinition::GetVisualAsset(int32_t nIndex) const {
    if (m_pBundleInfo) {
        return EconVisualAsset_t(m_pBundleInfo->vecItemDefs[nIndex]->GetDefinitionIndex().m_nValue);
    }
    return EconVisualAsset_t();
}
