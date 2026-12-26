#pragma once

#include "server_dac_talent.h"

// src: RTTI - CMartyrsBoonTalent, server.dll:0xde56d8, slot 4 is 0x34e0a0.
class CMartyrsBoonTalent : public CDAC_Talent {
public:
    void OnRoundStart(int32_t nTeam) override;
};
static_assert(sizeof(CMartyrsBoonTalent) == 0x68, "Martyr's Boon talent size");
