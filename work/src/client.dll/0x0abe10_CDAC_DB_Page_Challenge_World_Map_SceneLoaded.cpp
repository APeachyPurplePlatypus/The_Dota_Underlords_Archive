// src: events "DACScenePanelSpawnGroupLoaded" and "DACChallengeMapZoomToIntroNodes" registered by the constructor client.dll:0xa5700;
//      str "FadedOut", "MovieDoneFadeIn", "InOverview"
#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_dac_db_page_world_map.h"
#include "source2/client_panorama_citycrawl_event_parsers.h"
#include "source2/panorama_event.h"
#include "source2/tier1/convar.h"

extern ConVar challenge_map_intro_post_movie_pre_popup_time; // src: client.dll:0x1145bf0

const int k_nIntroStateZoomToNodes = 3; // guess: name
const int k_nIntroNode = 5000;          // guess: name

// client.dll:0xabe10
bool CDAC_DB_Page_Challenge_World_Map::OnScenePanelSpawnGroupLoaded(uint32_t nSpawnGroup) {
    if (nSpawnGroup == static_cast<uint32_t>(m_pScenePanel->m_nField38) && !m_pScenePanel->m_sMapName.IsEmpty()) {
        m_bUnk94 = false;
        m_bUnk234 = true;
        m_bCurrencyChanged = true;
        m_bUnk314 = true;
        if (!m_pCamera) {
            m_pCamera = new CChallengeMapCamera;
            m_pCamera->SetScene(m_pScenePanel);
        }
        m_pPanel->RemoveClass("FadedOut");
    }
    return true;
}

// client.dll:0xb1760
bool CDAC_DB_Page_Challenge_World_Map::OnZoomToIntroNodes() {
    m_nIntroState = k_nIntroStateZoomToNodes;
    m_pPanel->RemoveClass("MovieDoneFadeIn");
    C_BaseEntity* pNode = FindNodeEntity(k_nIntroNode);
    if (pNode && m_pScenePanel->GetCameraEntity()) {
        CChallengeMapCamera* pCamera = m_pCamera;
        Vector vTarget = pNode->m_pGameSceneNode->GetAbsOrigin();
        vTarget.z = 0.0f;
        pCamera->MoveTo(vTarget, 1.0f, 1.0f, 2.0f, nullptr, -1.0f);
        m_pScenePanel->OnCameraMoved();
        m_bUnk60 = false;
        m_pPanel->SetHasClass("InOverview", false);
    }
    panorama::UIEngine()->DispatchEventAsync(challenge_map_intro_post_movie_pre_popup_time.GetFloat(), CreateUIEvent_DACShowCityCrawlIntro(this));
    return true;
}
