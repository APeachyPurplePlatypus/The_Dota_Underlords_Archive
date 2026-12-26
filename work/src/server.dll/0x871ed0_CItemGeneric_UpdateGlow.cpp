// src: RTTI (.?AVCItemGeneric@@, .?AVCGlowProperty@@ in server.dll);
//      schema (work/schemas/server.dll.json: CItemGeneric 0x9e8, CGlowProperty 0x48);
//      called by CItemGenericTriggerHelper::EndTouch (server.dll:0x872340).
// Reconstructed Source 2 server CItemGeneric::UpdateGlow (0x871ed0, 460 B).

#define GAME_DLL
#include <stddef.h>
#include <stdint.h>

#include "source2/server_glow_property.h"
#include "source2/server_item_generic.h"

static inline uint32_t ReadGlowColor32(const uint8_t color[4]) {
    uint32_t nRaw = 0;
    nRaw = *reinterpret_cast<const uint32_t*>(color);
    return nRaw;
}

// server.dll:0x871ed0 (460 B) // src: guess - updates CItemGeneric glow state based on trigger status
void Server_ItemGenericUpdateGlow(CItemGeneric* pItem) {
    CServerGlowProperty* pGlow = EntityGlow(pItem);
    if (pItem->m_bGlowWhenInTrigger && pItem->m_bPlayerInTriggerRadius) {
        pGlow->m_iGlowType = 3;
        pGlow->m_nGlowRange = static_cast<int>(pItem->m_flTriggerRadius * 2.0f);
        pGlow->m_nGlowRangeMin = 0;
        pGlow->m_glowColorOverride = ReadGlowColor32(pItem->m_glowColor);
        pGlow->m_bGlowing = true;
    } else {
        pGlow->StopGlowing();
        pGlow->m_nGlowRange = 0;
        pGlow->m_nGlowRangeMin = 0;
        GlowColor32 cBlack(0, 0, 0, 0);
        pGlow->m_glowColorOverride = cBlack.GetRawColor();
        pGlow->m_bGlowing = false;
    }
}
