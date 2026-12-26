// src: public Source SDK game/server/util.cpp UTIL_ScreenFadeAll
#include "include/screen_fade.h"
#include "source2/server_entity_index_lookup.h"

// server.dll:0x989db0
void UTIL_ScreenFadeAll(const Color& color, float fadeTime, float fadeHold, int flags) {
    ScreenFade_t fade;
    UTIL_ScreenFadeBuild(fade, color, fadeTime, fadeHold, flags);
    for (int i = 1; i <= gpGlobals->m_nMaxClients; i++) {
        CBaseEntity* pPlayer = PlayerByEntityIndex(i);
        UTIL_ScreenFadeWrite(fade, pPlayer);
    }
}
