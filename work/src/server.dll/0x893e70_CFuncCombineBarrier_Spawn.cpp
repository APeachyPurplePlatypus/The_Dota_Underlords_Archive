// src: RTTI .?AVCFuncCombineBarrier@@ slot 7 (Spawn).
#include "source2/server_func_brush.h"
#include "source2/entity_handle_parts.h"
#include "source2/server_entity_name_search.h"
#include "source2/server_filter_multiple.h"

void FuncBrushSpawn(CFuncBrush* pSelf, const CEntityKeyValues* pKeyValues); // src: server.dll:0x8933c0 (slot 7 of CFuncBrush)

// server.dll:0x893e70 (229 B)
void CFuncCombineBarrier::Spawn(const CEntityKeyValues* pKeyValues) {
    FuncBrushSpawn(this, pKeyValues);
    if (m_iFilterName.m_pString) {
        CBaseFilter* pFilter = dynamic_cast<CBaseFilter*>(FindEntityByName(nullptr, m_iFilterName, this));
        SetHandlePartsFromEntity(m_hFilter, pFilter);
    }
}
