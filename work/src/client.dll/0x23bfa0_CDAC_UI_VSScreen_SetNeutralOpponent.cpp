// src: RTTI CDAC_UI_VSScreen, str "NeutralOpponent" at client.dll:0x23b812
#define PANORAMA_GAME_INLINE_NEW
#include "dac_gamemessages.pb.h"
#include "source2/client_ui_vs_screen.h"
#include "source2/dac_client_simulation.h"
#include "source2/dac_definitions.h"
#include "source2/panorama/iuipanelstyle.h"
#include <float.h>

extern CUIEventType g_DACHudPlaySoundEffect; // src: str "DACHudPlaySoundEffect" at client.dll:0x0100b0

// src: guess - style names from CBackgroundImageLayer::GetValueAsString and the repeat table at 0xcc30f0
static constexpr int kImageUrl = 2;
static constexpr uint8_t kExplicitSize = 2;
static constexpr uint8_t kNoRepeat = 4;
static constexpr uint32_t kPixelUnits = 1;

// src: str "DACHudPlaySoundEffect", event factory at client.dll:0x139dc0
static panorama::IUIEvent* MakeIntroSoundEvent(const char* sound) {
    return new panorama::CUIEvent1<const char*>(g_DACHudPlaySoundEffect, nullptr, sound);
}

// src: guess - client.dll:0x23bfa0
void CDAC_UI_VSScreen::SetNeutralOpponent() {
    m_nOpponentSlot = PlayerSlot_t();
    const CMsgMatchState* state = g_DACClientSimulation.m_pMatchState;
    int roundNumber = 0;
    if (state)
        roundNumber = state->round_number();
    const DAC_WaveData_t* wave = g_pDACGameManager->FindWaveDefinition(roundNumber);
    if (!wave)
        return;

    SetDialogVariable("neutral_wave_name", wave->m_strDisplayName.Get());
    if (wave->m_strIntroSoundEvent.Length() > 0) {
        panorama::UIEngine()->DispatchEventAsync(0.0f, MakeIntroSoundEvent(wave->m_strIntroSoundEvent.Get()));
    }

    if (!m_pNeutralRoundImage)
        return;

    CUtlVector<panorama::CBackgroundImageLayer*> layers;
    auto* layer = new panorama::CBackgroundImageLayer;
    layers.AddToTail(layer);
    const char* url = wave->m_strVsImageName.Get();
    layer->m_nLoadState = kImageUrl;
    layer->m_strUrl.Set(url);
    layer->m_bSizeCoverOrContain = kExplicitSize;
    layer->m_Width.m_flValue = FLT_MAX;
    layer->m_Width.m_eUnits = kPixelUnits;
    layer->m_Height.m_flValue = FLT_MAX;
    layer->m_Height.m_eUnits = kPixelUnits;
    layer->m_Repeat = {kNoRepeat, kNoRepeat};
    m_pNeutralRoundImage->m_pPanel->AccessIUIStyle()->SetBackgroundImageLayers(layers);
}
