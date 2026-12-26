#pragma once
// src: server.dll:0x2a5700, the dispatcher of the modifier events. guess: name; the second argument is the block of
//      CModifierParams its callers build (server.dll:0x0ca3b0, 0x2bfd50).
#include "dac_modifier_events.h"

void FireModifierEvent(int nEvent, const CModifierParams& params);
