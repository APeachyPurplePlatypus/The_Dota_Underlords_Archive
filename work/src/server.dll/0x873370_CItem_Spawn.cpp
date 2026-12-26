// src: RTTI CItem (server.dll:0x873370, 41 B; vtable slot shared by CItem and CItemGeneric)
// Refreshes the collision property then installs the item touch callback.
// FUN_00873840 is the unnamed touch callback stored in m_pfnTouch.
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, /d2OptimizeMagicStatics- area flag).
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_item_generic.h"

void FUN_00873840(CBaseEntity* pSelf, CBaseEntity* pOther); // server.dll:0x873840

// server.dll:0x873370 (41 B)
void FUN_00873370(CItem* pItem) {
    CollisionProp_UpdateCollision(&pItem->m_Collision);
    pItem->m_pfnTouch = &FUN_00873840;
}
