// src: public Source SDK 2013 game/server/point_spotlight.cpp CPointSpotlight::SpotlightDestroy; called by SpotlightUpdate (0x9049a0)
#define GAME_DLL
#include "source2/networkvar.h"
#include "source2/server_point_spotlight.h"
#include "source2/entity_io.h"
#include "source2/server_entity_handle_lookup.h"

// src: public Source SDK game/server/util.cpp UTIL_Remove
inline void UTIL_Remove(CBaseEntity* pEntity) {
    if (!pEntity)
        return;
    FUN_00b2b7e0(g_pGameEntitySystem, pEntity);
}

// server.dll:0x904820 (371 B)
void CPointSpotlight::SpotlightDestroy() {
    if (HandleIdentity(g_pEntityList, m_hSpotlight)) {
        m_OnOff.FireOutput(this, this);

        UTIL_Remove(EntityInstanceFromHandle(g_pEntityList, m_hSpotlight));
        UTIL_Remove(EntityInstanceFromHandle(g_pEntityList, m_hSpotlightTarget));
    }
}
