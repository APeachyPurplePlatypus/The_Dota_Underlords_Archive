// src: event "DACPlayerCombatResult" (0x10a8c80), registered by the constructor of CDAC_UI_Hud (client.dll:0x14ff36)
#define CLIENT_DLL
#include "source2/dac_client_player_states.h"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/interfaces/ilocalize.h"
#include "source2/interfaces/isoundopsystem.h"
#include "source2/panorama_dialogvars_p22.h"

extern uint32_t g_nClientSimDirtyFlags; // src: client.dll:0x115a938; guess: name

// src: client_entities.h declares the same type; that header is not needed here
struct SoundEventGuid_t {
    uint32_t m_nGuid;
};

// client.dll:0x15cbf0 (257 B)
// forms compiled: 2 (the first compared the two slots in the other order)
bool CDAC_UI_Hud::OnPlayerCombatResult(PlayerSlot_t playerSlot, const CMsgPlayerCombatResult& result) {
    g_nClientSimDirtyFlags |= 1u;
    g_DACClientSimulation.m_flUnk9a0 = 0.0f;
    if (playerSlot == g_DACClientSimulation.GetLocalPlayerSlot()) {
        panorama::CPanel2DDialogVarOps* pDialogVars = static_cast<panorama::CPanel2DDialogVarOps*>(static_cast<panorama::CPanel2D*>(this));
        pDialogVars->SetDialogVariable("gameStateRoundPhase", g_pLocalize->Find("#GAME_FLOW_STEP_POST_COMBAT"));
        if (m_hIntroSound.m_nGuid != 0) {
            g_pSoundOpSystem->StopSoundGuid(SoundEventGuid_t{m_hIntroSound.m_nGuid});
            m_hIntroSound.m_nGuid = 0;
        }
    }
    return true;
}
