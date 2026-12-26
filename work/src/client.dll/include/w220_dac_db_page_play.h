#pragma once
// src: RTTI .?AVCDAC_DB_Page_Play@@ (vtable client.dll:0xd141e8, set in the constructor at 0x0d24b0
//      next to str "file://{resources}/layout/dac_db_page_play.xml")
// Dashboard "Play" page: the match-type / matchmaking-type selection handlers registered by the
// constructor (client.dll 0x0d24b0). Panel interface and SwitchClass slot from the frozen
// client_panorama_switchclass_handlers.h (read-only). Handler names are unknown (registered through
// panel event symbols): FUN_<rva>.
#include <stddef.h>
#include <stdint.h>

#include "../../../include/source2/client_panorama_switchclass_handlers.h"
#include "../../../include/source2/tier1/convar.h"

class CDAC_DB_Page_Play {
public:
    virtual ~CDAC_DB_Page_Play();

    IPanoramaSwitchClassStringPanel* m_pPanel; // +0x08 (CPanel2D::m_pPanel)

    void FUN_000d3750(); // src: client.dll:0x0d3750 (refreshes the mode panels: "DuosIsLocked", "AutoSaveExists")

    bool FUN_000d55c0(int nMatchType);       // src: str "TurboMatchType"
    bool FUN_000d5620(int nMatchmakingType); // src: str "TurboMatchmakingType"
    bool FUN_000d5690(int nMatchType);       // src: str "StandardMatchType"
    bool FUN_000d56f0(int nMatchmakingType); // src: str "StandardMatchmakingType"
    bool FUN_000d5a70(int nMatchType);       // src: str "TrainingMatchType"
};
static_assert(offsetof(CDAC_DB_Page_Play, m_pPanel) == 0x08, "CDAC_DB_Page_Play::m_pPanel offset");

// src: str "dac_recent_*" ConVars registered by the dynamic initializers at client.dll 0x007e60..0x0081e0
extern ConVar dac_recent_turbo_match_type;          // src: client.dll:0x11463a0
extern ConVar dac_recent_turbo_matchmaking_type;    // src: client.dll:0x1146430
extern ConVar dac_recent_standard_match_type;       // src: client.dll:0x11465e0
extern ConVar dac_recent_standard_matchmaking_type; // src: client.dll:0x1146670
extern ConVar dac_recent_training_match_type;       // src: client.dll:0x1146b80
