#pragma once

#include "server_dac_talent.h"

// src: RTTI - CSmugglerTalent, server.dll:0xde5958, slot 12 is 0xa1640.
class CSmugglerTalent : public CDAC_Talent {
public:
    int32_t Tt12(int32_t) override;
};
static_assert(sizeof(CSmugglerTalent) == 0x68, "Smuggler talent size");
