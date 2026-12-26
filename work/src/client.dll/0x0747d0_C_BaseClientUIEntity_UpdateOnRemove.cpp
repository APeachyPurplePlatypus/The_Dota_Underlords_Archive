// src: RTTI .?AVC_BaseClientUIEntity@@ (client.dll vtable 0xd08550, slot 10; inherited by C_PointClientUIDialog)
// Reconstructed Source 2 client C_BaseClientUIEntity method:
//   UpdateOnRemove (0x747d0, 164 B; Source SDK name).

#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/client_point_client_ui_hud.h"
#define CLIENT_DLL
#include "../../include/source2/entity_spawner.h"

void operator delete(void* pMem, size_t nSize) noexcept; // src: client.dll:0xacbeb0

// client.dll:0x747d0 (164 B)
void C_BaseClientUIEntity::UpdateOnRemove() {
    if (m_bGlowRegistered) {
        uint32_t hEntity = GetEntityRefEHandle(this).m_Index;
        if (g_pClientUIEntityGlowManager) {
            g_pClientUIEntityGlowManager->UnregisterGlowObject(hEntity);
        }
    }
    ClientUIEntity_BaseUpdateOnRemove(this);
    delete m_pSpawnKeyValues;
    m_pSpawnKeyValues = nullptr;
}
