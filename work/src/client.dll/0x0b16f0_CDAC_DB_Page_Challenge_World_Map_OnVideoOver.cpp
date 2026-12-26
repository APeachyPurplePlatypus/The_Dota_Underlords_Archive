// src: RTTI .?AVCDAC_DB_Page_Challenge_World_Map@@ (handler registered by the constructor client.dll:0xa5870)
#include "source2/client_dac_db_page_world_map.h"
#include "source2/client_panorama_citycrawl_event_parsers.h"
#include "source2/tier1/convar.h"

extern ConVar challenge_map_intro_post_movie_hold_time; // src: client.dll:0x1145b60 (registrar client.dll:0x5565)

// client.dll:0x0b16f0
bool CDAC_DB_Page_Challenge_World_Map::OnChallengeMapVideoOver() {
    m_nIntroState = 2;
    SetCameraIntroStep(0);
    panorama::UIEngine()->DispatchEventAsync(challenge_map_intro_post_movie_hold_time.GetFloat(),
                                             CreateUIEvent_DACChallengeMapZoomToIntroNodes(this));
    return true;
}
