#pragma once

#include "server_dac_talent.h"

// src: RTTI - server.dll:0xde5b38, direct base CDAC_Talent.
// src: guess - slot 12 (0x34d8b0) returns one for a zero argument and zero otherwise.
class CCheapSmugglerTalent : public CDAC_Talent {
public:
    int32_t Tt12(int32_t) override;
};
static_assert(sizeof(CCheapSmugglerTalent) == 0x68, "Cheap Smuggler talent size");
