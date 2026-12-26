#pragma once
// src: RTTI .?AUDAC_BotPersonality_t@@ (host.dll); canonical layout in source2/dac_bot_personality.h.
#include "source2/dac_bot_personality.h"

// guess: names of the functions, from what they compute
int ScoreBotPersonality(const DAC_BotPersonality_t* pPersonality, const CUtlVector<const DACUnitDef*>& vecUnits, uint8_t unUnderlord); // server.dll:0x2dfaf0
int GetAveragePoolCopiesTimesTen(const DAC_BotPersonality_t* pPersonality, int nDraftTier); // server.dll:0x2dfd00
