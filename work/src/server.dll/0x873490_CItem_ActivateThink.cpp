// src: RTTI (.?AVCItem@@ in server.dll); datadesc table of CItem at server.dll:0x872695
//      (entry after str "m_OnPlayerTouch" stores 0x873490); schema via include/CItem_think.h.
// Reconstructed CItem think callback: once the item has come to rest, clear the flag,
// refresh the collision bounds and cancel the think.
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /d2OptimizeMagicStatics-`).

#define SOURCE2_NO_GLOBAL_NEW
#include "include/CItem_think.h"

// server.dll:0x873490 (68 B)
void FUN_00873490(CItem* pItem) {
    if (pItem->m_bActivateWhenAtRest) {
        pItem->m_bActivateWhenAtRest = false;
        CollisionProp_MarkSurroundingBoundsDirty(&pItem->m_Collision);
        pItem->SetThink(nullptr, 0.0f, nullptr, nullptr);
    }
}
