// src: str "dac_show_gamemode_intro_popup" (console command registered with this callback)
#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_ui_popup.h"
#include "source2/client_ui_popup_gamemode_intro.h"
#include "source2/client_ui_active_popup_manager.h"
#include "source2/client_command_args.h"

extern "C" __declspec(dllimport) void Msg(const char* pszFormat, ...); // src: imp:tier0.dll!Msg
extern "C" __declspec(dllimport) int V_atoi(const char* pszText);      // src: imp:tier0.dll!V_atoi

// src: the usage text of the command. guess: name
enum EGameModeWithIntro { k_eGameMode_Puzzle = 6, k_eGameMode_Streetfight = 8 };

// client.dll:0x1b9f00
void ConCmd_dac_show_gamemode_intro_popup(const CCommandContext&, const CCommand& args) {
    if (args.ArgC() < 2 || args.ArgC() > 2) {
        Msg("usage: dac_show_gamemode_intro_popup <EDACGameMode>.  Puzzle = 6, Streetfight = 8\n");
        return;
    }
    int nGameMode = V_atoi(args[1]);
    if (CUI_PopupManager* pManager = GetActivePopupManager()) {
        CDAC_UI_Popup_GameMode_Intro* pPopup = new CDAC_UI_Popup_GameMode_Intro(pManager, "GameModeIntro");
        switch (nGameMode) {
        case k_eGameMode_Puzzle:
            pPopup->m_pPanel->AddClass("GameMode_Puzzle");
            break;
        case k_eGameMode_Streetfight:
            pPopup->m_pPanel->AddClass("GameMode_Streetfight");
            break;
        default:
            pPopup->m_pPanel->AddClass("GameMode_Invalid");
            break;
        }
        pManager->AddPopup(pPopup);
    }
}
