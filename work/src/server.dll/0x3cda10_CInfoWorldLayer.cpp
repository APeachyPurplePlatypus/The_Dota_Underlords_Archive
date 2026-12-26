// src: RTTI CInfoWorldLayer; schema CInfoWorldLayer; str "ShowWorldLayer", "HideWorldLayer",
//      "ShowWorldLayerAndSpawnEntities" (datadesc input table, also bound as Script_ShowWorldLayer/Script_HideWorldLayer)
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
// The visibility flag is a CNetworkVar (work/src/server.dll/include/networkvar.h): assigning it compares, notifies
// NetworkStateChanged through the member changer and stores, which gives the shipped argument order.
#include "include/CInfoWorldLayer.h"

// server.dll:0x3cda10 (99 B)
void CInfoWorldLayer::Spawn(CEntityKeyValues* pKV) {
    CBaseEntity::Spawn(pKV);
    if (m_spawnflags & 1) {
        ShowWorldLayer();
        FUN_003cdb70();
    }
}

// server.dll:0x3cde00 (69 B)
void CInfoWorldLayer::ShowWorldLayer() {
    if (FUN_00b19590(this)) {
        m_bWorldLayerVisible = true;
    }
}

// server.dll:0x3cde50 (69 B)
void CInfoWorldLayer::HideWorldLayer() {
    if (FUN_00b19590(this)) {
        m_bWorldLayerVisible = false;
    }
}

// server.dll:0x3cdef0 (77 B)
void CInfoWorldLayer::ShowWorldLayerAndSpawnEntities() {
    FUN_003cdb70();
    ShowWorldLayer();
}
