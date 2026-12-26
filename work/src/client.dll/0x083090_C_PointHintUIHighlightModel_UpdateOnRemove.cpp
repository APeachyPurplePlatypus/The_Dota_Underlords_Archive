// src: RTTI C_PointHintUIHighlightModel (vtable client.dll:0xd03ad8 slot 10, UpdateOnRemove; declared in
//      client_point_hint_highlight.h, which also places the handle at +0x8a8 below the first schema field +0x8b0).
// Removes the entity the highlight model hangs on, then the base-class UpdateOnRemove (client.dll:0x5e6330).
// Inline entity-handle lookup, client form (a): work/src/client.dll/include/w193_entity_lookup.h.
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w193_entity_lookup.h"
#include "../../include/source2/client_point_hint_highlight.h"

void C_PointHintUIHighlightModel::UpdateOnRemove()
{
    UTIL_Remove(EntityFromHandle(m_hHintEntity));
    BaseUpdateOnRemove();
}
