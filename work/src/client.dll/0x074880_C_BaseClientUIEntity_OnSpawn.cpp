// src: RTTI .?AVC_BaseClientUIEntity@@ (client.dll vtable 0xd08550, slot 7; inherited by C_PointClientUIHUD and
//      C_PointClientUIDialog); imp:tier0.dll!g_pMemAlloc
// Reconstructed Source 2 client C_BaseClientUIEntity method:
//   OnSpawn (0x74880, 152 B; guess: name).

#include "../../include/source2/client_point_client_ui_hud.h"
#include "../../include/source2/entity_spawner.h"

// client.dll:0x74880 (152 B)
void C_BaseClientUIEntity::OnSpawn(CEntityKeyValues* pKV) {
    ClientUIEntity_EntityInstanceSpawn(this, pKV);
    Spawn(pKV);
    if (pKV) {
        m_pSpawnKeyValues = new CEntityKeyValues;
        CEntityKeyValuesArenaScope arenaScope(m_pSpawnKeyValues);
        m_pSpawnKeyValues->CopyFrom(pKV, true);
    }
}
