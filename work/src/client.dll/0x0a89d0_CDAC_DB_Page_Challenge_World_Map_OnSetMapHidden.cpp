// src: RTTI .?AVCDAC_DB_Page_Challenge_World_Map@@ (handler registered by ctor client.dll:0x0a5870 at 0x0a5f58);
//      str "ui/citycrawl/bp1_city_crawl_map"
#include "source2/client_dac_db_page_world_map.h"

void CDAC_UI_ScenePanel_SetMap(CDAC_UI_ScenePanel* pPanel, const char* pszMapName); // src: client.dll:0x1ee0a0; guess: name

// src: guess - CDAC_DB_Page_Challenge_World_Map::OnSetMapHidden (client.dll:0x0a89d0)
bool CDAC_DB_Page_Challenge_World_Map_OnSetMapHidden(CDAC_DB_Page_Challenge_World_Map* pPage, bool bHidden) {
    CDAC_UI_ScenePanel_SetMap(pPage->m_pScenePanel, !bHidden ? "ui/citycrawl/bp1_city_crawl_map" : "");
    pPage->m_bUnk234 = false;
    return true;
}
