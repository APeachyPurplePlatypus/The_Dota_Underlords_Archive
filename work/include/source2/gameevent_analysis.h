#pragma once

#include "source2/tier1/utldict.h"
#include "source2/tier1/tier1_string_less.h"

// src: guess - server.dll:0x74e980 and 0x74ec70 share a dictionary with pointer-sized values.
struct GameEventModEntry_t;
using GameEventDict_t = CUtlDict<GameEventModEntry_t*, int>;

// src: server.dll:0x1f2750 - out-of-line dictionary destructor.
template <> CUtlDict<GameEventModEntry_t*, int>::~CUtlDict();

// src: guess - server.dll:0x74e980 collects one mod's events, 0x74ec70 reports the comparison.
void AnalyzeGameEventsForMod(GameEventDict_t& events, const char* modName);
void ReportGameEventsAnalysis(GameEventDict_t& events);
