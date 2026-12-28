#include <stdlib.h>
#include "source2/gameevent_analysis.h"

// src: str "gameevents_analyze", "compare game events across all mods" at server.dll:0x063470.
// src: guess - command callback name at server.dll:0x74ef90.
void CC_GameEvents_Analyze() {
    GameEventDict_t events;
    events.m_Elements.SetLessFunc(CaseInsensitiveStringLessFunc);

    const char* mods[] = {
        "citadel", "csgo", "dac", "dcg", "dota", "hlvr", "steamtours"
    };
    for (int mod = 0; mod < _countof(mods); ++mod) {
        AnalyzeGameEventsForMod(events, mods[mod]);
    }
    ReportGameEventsAnalysis(events);
}
