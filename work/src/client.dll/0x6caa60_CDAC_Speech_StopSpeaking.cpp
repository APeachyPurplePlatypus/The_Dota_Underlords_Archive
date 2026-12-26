// src: object client.dll:0x10af378 (RTTI .?AVCDAC_Speech@@); RTTI .?AVCDAC_UI_Hud@@, .?AVCDAC_UI_UnderlordStatus@@, .?AVC_SceneEntity@@
#include "include/dac_underlord_portrait_lookup.h"
#include "source2/client_dac_db_page_world_map.h"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/dac_speech.h"
#include "source2/interfaces/isoundopsystem.h"

// client.dll:0x6caa60
void CDAC_Speech::StopSpeaking() {
    C_DAC_Underlord* pUnderlord = nullptr;
    switch (m_nUnk604) {
    case 1:
        if (m_nUnk600) {
            uint32_t nStatus = g_pSoundOpSystem->GetSoundEventStatus(m_nUnk600);
            if (nStatus == 1 || nStatus == 2)
                g_pWorldMapSoundSystem->StopSoundEvent(CWorldMapSoundGuid{static_cast<uint32_t>(m_nUnk600)}, 0.25f);
        }
        break;
    case 2:
        pUnderlord = GetCurrentUnderlord();
        break;
    case 4:
        if (g_pDACUIHud)
            pUnderlord = g_pDACUIHud->m_pOpponentPlayerProfile->GetUnderlord();
        break;
    case 3:
        if (g_pDACUIHud)
            pUnderlord = g_pDACUIHud->m_pPlayerProfile->GetUnderlord();
        break;
    }
    if (pUnderlord)
        pUnderlord->StopScene();
    m_nCurrentPriority = INT_MIN;
    m_nUnk600 = 0;
    m_nUnk604 = 0;
}
