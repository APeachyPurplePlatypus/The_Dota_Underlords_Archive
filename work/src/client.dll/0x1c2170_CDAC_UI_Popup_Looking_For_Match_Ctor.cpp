// src: RTTI (.?AVCDAC_UI_Popup_Looking_For_Match@@ in client.dll, vtable 0xd3b5f8),
//      str "PopupLookingForMatch" / "#DAC_Party_MatchMaking" / "#DAC_MatchTypeStandard" /
//      "file://{resources}/layout/popups/popup_looking_for_match.xml" / "DACCancelLookingForMatch";
//      disasm client.dll:0x1c2170 (532 B).
#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_ui_popup.h"

extern panorama::CPanoramaSymbol g_Event_DACCancelLookingForMatch; // src: client.dll:0x10a9158 ("DACCancelLookingForMatch")
extern void CPanel2D_SetOnCancel(panorama::CPanel2D* pPanel, panorama::IUIEvent* pEvent); // src: client.dll:0xafeae0

static inline CUIEventType EventTypeFromSymbol(panorama::CPanoramaSymbol symEvent) {
    CUIEventType eventType;
    eventType.m_nValue = symEvent.m_nId;
    return eventType;
}

class DACCancelLookingForMatch {
public:
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget) {
        return new panorama::CUIEvent0(
            EventTypeFromSymbol(g_Event_DACCancelLookingForMatch),
            pTarget ? pTarget->UIPanel() : nullptr);
    }
};

// src: RTTI .?AVCDAC_UI_Popup_Looking_For_Match@@ (client.dll vtable 0xd3b5f8)
class CDAC_UI_Popup_Looking_For_Match : public CUI_Popup {
public:
    CDAC_UI_Popup_Looking_For_Match(
        panorama::CPanel2D* pParent,
        const char* pchPanelID,
        int eMatchmakingMode,
        int eMatchType,
        panorama::CPanel2D* pInvokingPanel); // src: client.dll:0x1c2170
    virtual ~CDAC_UI_Popup_Looking_For_Match();

    bool OnCancelLookingForMatch(); // src: client.dll:0x1c23d0
};

// client.dll:0x1c2170 (532 B)
CDAC_UI_Popup_Looking_For_Match::CDAC_UI_Popup_Looking_For_Match(
    panorama::CPanel2D* pParent,
    const char* pchPanelID,
    int eMatchmakingMode,
    int eMatchType,
    panorama::CPanel2D* pInvokingPanel)
    : CUI_Popup(pParent, "PopupLookingForMatch", pInvokingPanel) {
    (void)pchPanelID;
    bool bLoading = false;
    const char* pszGameMode = "";
    const char* pszMatchMode = "";

    switch (eMatchmakingMode) {
    case 0:
    default:
        pszMatchMode = "";
        break;
    case 1:
        pszMatchMode = "#DAC_Party_MatchMaking";
        break;
    case 2:
        pszMatchMode = "#DAC_Party_PrivateMatch";
        break;
    case 3:
        pszMatchMode = "#DAC_BotDifficulty_Title";
        bLoading = true;
        break;
    case 4:
        pszMatchMode = "#DAC_Party_MatchMakingRanked";
        break;
    }

    switch (eMatchType) {
    case 0:
        pszGameMode = "";
        break;
    case 1:
        pszGameMode = "#DAC_MatchTypeStandard";
        break;
    case 11:
        pszGameMode = "#DAC_MatchTypeClassic";
        break;
    case 3:
        pszGameMode = "#DAC_MatchTypeNameDuos";
        break;
    case 6:
    case 8:
        pszGameMode = "#dac_launch_puzzle";
        bLoading = true;
        break;
    case 5:
        pszGameMode = "#DAC_MatchTypeName5";
        bLoading = true;
        break;
    case 2:
        pszGameMode = "#dac_intro_knockout_text";
        break;
    case 7:
        pszGameMode = "#DAC_MatchTypeName7";
        bLoading = true;
        break;
    default:
        pszGameMode = "";
        break;
    }

    m_pPanel->SetHasClass("Loading", bLoading);
    SetDialogVariableLocString("match_mode", pszMatchMode);
    SetDialogVariableLocString("game_mode", pszGameMode);
    m_pPanel->LoadLayout("file://{resources}/layout/popups/popup_looking_for_match.xml", false, false);

    if (g_pUIEngine) {
        g_pUIEngine->RegisterForUnhandledEvent(
            g_Event_DACCancelLookingForMatch,
            panorama::UtlMakeDelegate(this, &CDAC_UI_Popup_Looking_For_Match::OnCancelLookingForMatch));
    }

    CPanel2D_SetOnCancel(this, DACCancelLookingForMatch::MakeEvent(nullptr));
}
