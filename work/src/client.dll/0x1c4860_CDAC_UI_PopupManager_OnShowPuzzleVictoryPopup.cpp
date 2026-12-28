// The functions that show the popups with a small constructor.
#define PANORAMA_GAME_INLINE_NEW
#include "include/client_dac_ui_popups_simple.h"
#include "source2/client_ui_active_popup_manager.h"
#include "include/p9_dac_ui_popupmanager.h"

class PlaySoundEffect {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104c2d4

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* pszSound) {
        return new panorama::CUIEvent1<const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, pszSound);
    }
};

const float k_flVictorySoundDelay = 0.1f; // guess: name

bool IsActivePopupManager_1c35b0(CUI_PopupManager* pManager); // src: client.dll:0x1c35b0 (batch41_popups.cpp)

// client.dll:0x1c4860
bool CDAC_UI_PopupManager::OnShowPuzzleVictoryPopup() {
    if (IsActivePopupManager_1c35b0(this)) {
        CUI_Popup* pPopup = new CDAC_UI_Popup_PuzzleVictory(GetActivePopupManager(), "PopupGameModePicker");
        AddPopup(pPopup);
        panorama::UIEngine()->DispatchEventAsync(k_flVictorySoundDelay, PlaySoundEffect::MakeEvent(nullptr, "DAC_UI.EndofRound_IconLv3"));
    }
    return true;
}
