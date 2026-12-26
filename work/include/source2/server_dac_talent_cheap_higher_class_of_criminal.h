#pragma once

#include "server_dac_talent.h"

// src: RTTI - server.dll:0xde5c78, slot 11 is 0x34d8b0.
class CCheapHigherClassOfCriminalTalent : public CDAC_Talent {
public:
    int32_t Tt11(int32_t) override;
};
static_assert(sizeof(CCheapHigherClassOfCriminalTalent) == 0x68, "Cheap Higher Class of Criminal talent size");
