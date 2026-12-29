// src: client.dll:0x5ffa10, C_PrecipitationBlocker UpdateOnRemove (slot 10).
#include "source2/client_precipitation_blocker.h"
#include "source2/client_glow_object_manager.h"

void C_PrecipitationBlocker::UpdateOnRemove() {
    if (m_bGlowRegistered) {
        const uint32_t entityHandle = GetEntityRefEHandle(this).m_Index;
        if (g_pGlowObjectManager)
            g_pGlowObjectManager->UnregisterGlowObject(entityHandle);
    }

    C_BaseEntity::UpdateOnRemove();
}
