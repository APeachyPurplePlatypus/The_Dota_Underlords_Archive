// src: RTTI (.?AVCDAC_DB_Page_PostGame@@, .?AVCDAC_DB_Page@@, .?AVCUI_Page@@,
//            .?AVCPanel2D@panorama@@ in client.dll)
//      str "SpinIn" @ 0xd19728, "UL_UI.PostGame_PaperSpin" @ 0xd19748
// Reconstructed Source 2 CDAC_DB_Page_PostGame methods (client.dll, 2 RVAs / +430 B):
//   ~CDAC_DB_Page_PostGame scalar deleting dtor (0x0d67f0, 211 B),
//   OnShow (0x0da0a0, 219 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_dac_postgame.h"
#include "../../include/source2/dac_speech.h"

// client.dll:0x0d67f0 (211 B, scalar deleting destructor)
CDAC_DB_Page_PostGame::~CDAC_DB_Page_PostGame() {}

// client.dll:0x0da0a0 (219 B)
void CDAC_DB_Page_PostGame::OnShow() {
    static_cast<IDacPostGamePanelOps*>(static_cast<void*>(m_pPanel))->AddClassAfterDelay("SpinIn", 0.1f);
    g_pDacPostGameUIEngine->GetSoundManager()->PlaySound("UL_UI.PostGame_PaperSpin", 2, 1.0f, 0.5f, 1.0f);
    g_DACSpeech.SetCurrentPanel(m_pUnderlordPanel);
    // m_MatchRecord is the message; the page header keeps it opaque.
    g_DACSpeech.SpeakMatchOver(*static_cast<const CMsgIndividualPostMatchStats*>(static_cast<const void*>(&m_MatchRecord)));
    IDacPostGameUIEngine* pUI = g_pDacPostGameUIEngine;
    float flDelay = g_pDacPostGameDelayCVar->m_flValue;
    pUI->DispatchEventAsync(flDelay, CreateNextStepEvent());
}
