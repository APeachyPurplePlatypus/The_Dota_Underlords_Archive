#pragma once

#include "server_dac_talent.h"

// src: RTTI - server.dll:0xde5a98, slot 11 returns 1 (0xa1640).
class CHigherClassOfCriminalTalent : public CDAC_Talent {
public:
    int32_t Tt11(int32_t) override;
};
static_assert(sizeof(CHigherClassOfCriminalTalent) == 0x68, "Higher Class of Criminal talent size");
