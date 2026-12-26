// src: RTTI .?AVCDAC_DB_Page_Play@@ (client.dll vtable 0xd141e8; constructor 0x0d24b0 registers these handlers)
//      str "TurboMatchType", "TurboMatchmakingType", "StandardMatchType", "StandardMatchmakingType",
//          "TrainingMatchType" and their class values; ConVars "dac_recent_*_match_type" /
//          "dac_recent_*_matchmaking_type" (dynamic initializers client.dll 0x007e60..0x0081e0)
// Dashboard Play page: selecting a match type / matchmaking type switches the panel class, stores the
// choice in its dac_recent_* ConVar and refreshes the page. Handler names unknown: FUN_<rva>.
// Canonical recipe: area=game (14.29.30037, --profile valve, /d2OptimizeMagicStatics- /fp:fast).
#include "../../include/source2/client_panorama_play_recommended_handlers.h"
#include "../../include/source2/tier1/convar.h"

// src: str "dac_recent_*" ConVars registered by the dynamic initializers at client.dll 0x007e60..0x0081e0
extern ConVar dac_recent_turbo_match_type;          // src: client.dll:0x11463a0
extern ConVar dac_recent_turbo_matchmaking_type;    // src: client.dll:0x1146430
extern ConVar dac_recent_standard_match_type;       // src: client.dll:0x11465e0
extern ConVar dac_recent_standard_matchmaking_type; // src: client.dll:0x1146670
extern ConVar dac_recent_training_match_type;       // src: client.dll:0x1146b80

bool CDAC_DB_Page_Play::FUN_000d55c0(int nMatchType) {
    switch (nMatchType) {
    case 0:
        m_pPanel->SwitchClass("TurboMatchType", "TurboMatchTypeMultiplayer");
        break;
    case 3:
        m_pPanel->SwitchClass("TurboMatchType", "TurboMatchTypeBots");
        break;
    }
    dac_recent_turbo_match_type.SetValue(nMatchType);
    FUN_000d3750();
    return true;
}

bool CDAC_DB_Page_Play::FUN_000d5620(int nMatchmakingType) {
    switch (nMatchmakingType) {
    case 1:
        m_pPanel->SwitchClass("TurboMatchmakingType", "TurboMatchmakingTypeCasual");
        break;
    case 4:
        m_pPanel->SwitchClass("TurboMatchmakingType", "TurboMatchmakingTypeRanked");
        break;
    }
    dac_recent_turbo_matchmaking_type.SetValue(nMatchmakingType);
    FUN_000d3750();
    return true;
}

bool CDAC_DB_Page_Play::FUN_000d5690(int nMatchType) {
    switch (nMatchType) {
    case 0:
        m_pPanel->SwitchClass("StandardMatchType", "StandardMatchTypeMultiplayer");
        break;
    case 3:
        m_pPanel->SwitchClass("StandardMatchType", "StandardMatchTypeBots");
        break;
    }
    dac_recent_standard_match_type.SetValue(nMatchType);
    FUN_000d3750();
    return true;
}

bool CDAC_DB_Page_Play::FUN_000d56f0(int nMatchmakingType) {
    switch (nMatchmakingType) {
    case 1:
        m_pPanel->SwitchClass("StandardMatchmakingType", "StandardMatchmakingTypeCasual");
        break;
    case 4:
        m_pPanel->SwitchClass("StandardMatchmakingType", "StandardMatchmakingTypeRanked");
        break;
    }
    dac_recent_standard_matchmaking_type.SetValue(nMatchmakingType);
    FUN_000d3750();
    return true;
}

bool CDAC_DB_Page_Play::FUN_000d5a70(int nMatchType) {
    switch (nMatchType) {
    case 0:
        m_pPanel->SwitchClass("TrainingMatchType", "TrainingFreestyle");
        break;
    case 1:
        m_pPanel->SwitchClass("TrainingMatchType", "TrainingTutorial");
        break;
    }
    dac_recent_training_match_type.SetValue(nMatchType);
    FUN_000d3750();
    return true;
}
