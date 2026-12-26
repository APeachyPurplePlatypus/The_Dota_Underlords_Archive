// src: str ("dac_start_fake_game_outro" @ 0xd31e78, "DAC_Music.WinMatch" @ 0xd2d888)
//      disasm client.dll:0x184d80 (195 B), ConCommand dyninit client.dll:0x0147e0

#include <stdint.h>

#include "source2/client_dac_db_page_world_map.h"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuisoundsystem.h"

extern void StartFakeGameOutro(panorama::CPanel2D* pMatchIntro); // src: client.dll:0x185180; guess: name

static void PlayMatchOutroMusic(CDAC_UI_Hud* pHud) {
    if (pHud->m_hIntroSound.m_nGuid != 0) {
        g_pWorldMapSoundSystem->StopSoundEvent(pHud->m_hIntroSound, 4.0f);
        pHud->m_hIntroSound.m_nGuid = 0;
    }

    bool& bOutroMusicPlayed = reinterpret_cast<bool&>(pHud->m_Opaque1b8[0x09]);
    if (!bOutroMusicPlayed) {
        g_pUIEngine->UISoundSystem()->PlaySound("DAC_Music.WinMatch", 2, 1.0f, 0.5f, 1.0f);
        bOutroMusicPlayed = true;
    }
}

// src: str - ConCommand "dac_start_fake_game_outro" callback (client.dll:0x184d80); guess: name
void ConCmd_dac_start_fake_game_outro() {
    CDAC_UI_Hud* pHud = g_pDACUIHud;
    if (!pHud)
        return;

    reinterpret_cast<bool&>(pHud->m_Opaque1b8[0x09]) = false;
    reinterpret_cast<bool&>(pHud->m_Opaque228[0x01]) = false;
    if (pHud->m_pMatchIntro) {
        StartFakeGameOutro(pHud->m_pMatchIntro);
        pHud = g_pDACUIHud;
    }

    PlayMatchOutroMusic(pHud);
}
