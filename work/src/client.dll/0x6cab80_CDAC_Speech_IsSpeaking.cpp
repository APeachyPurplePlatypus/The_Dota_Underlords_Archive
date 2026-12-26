// src: object client.dll:0x10af378 (RTTI .?AVCDAC_Speech@@); RTTI .?AVCDAC_UI_Hud@@, .?AVCDAC_UI_UnderlordStatus@@, .?AVC_SceneEntity@@
#include "dac_gamemessages.pb.h"
#include "include/dac_underlord_portrait_lookup.h"
#include "source2/client_dac_db_page_world_map.h"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/client_scene_entity.h"
#include "source2/dac_client_simulation.h"
#include "source2/dac_speech.h"
#include "source2/interfaces/isoundopsystem.h"

// guess: name
inline bool IsPlayingScene(const C_DAC_Underlord* pUnderlord) {
    C_SceneEntity* pScene = static_cast<C_SceneEntity*>(EntityFromHandle(pUnderlord->m_hScene));
    return pScene && pScene->m_pScene && !pScene->m_pScene->SimulationFinished();
}

// client.dll:0x6cab80
bool CDAC_Speech::IsSpeaking() {
    C_DAC_Underlord* pUnderlord = nullptr;
    switch (m_nUnk604) {
    case 1: {
        if (!m_nUnk600)
            return false;
        uint32_t nStatus = g_pSoundOpSystem->GetSoundEventStatus(m_nUnk600);
        return nStatus == 1 || nStatus == 2;
    }
    case 2:
        if (!g_pDACUIHud)
            pUnderlord = GetCurrentUnderlord();
        break;
    case 3:
        if (g_pDACUIHud)
            pUnderlord = g_pDACUIHud->m_pPlayerProfile->GetUnderlord();
        break;
    case 4:
        if (g_pDACUIHud && g_DACClientSimulation.m_pMatchState && g_DACClientSimulation.m_pMatchState->round_state() == ERoundState_Combat)
            pUnderlord = g_pDACUIHud->m_pOpponentPlayerProfile->GetUnderlord();
        break;
    default:
        return false;
    }
    return pUnderlord && IsPlayingScene(pUnderlord);
}
