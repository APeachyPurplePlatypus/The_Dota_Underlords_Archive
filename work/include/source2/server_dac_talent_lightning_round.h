#pragma once
// src: RTTI (.?AVCLightningRoundTalent@@ in server.dll, COL off=0x0);
//      imp (vstdlib.dll!RandomInt);
//      reads server_dac_talent.h read-only.
// Standalone Source 2 server CLightningRoundTalent header.

#include <stddef.h>
#include <stdint.h>

#include "server_dac_talent.h"

extern "C" {
__declspec(dllimport) int32_t RandomInt(int32_t iLow, int32_t iHigh);
}

// ---- CLightningRoundTalent (base CDAC_Talent 0x68) ----
class CLightningRoundTalent : public CDAC_Talent {
public:
    void OnRoundStart(); // server.dll:0x351c30 (32 B, exact-refs)

    int32_t m_nSynergyLevel; // +0x68
};
static_assert(offsetof(CLightningRoundTalent, m_nSynergyLevel) == 0x68, "m_nSynergyLevel");
static_assert(sizeof(CLightningRoundTalent) == 0x70, "CLightningRoundTalent size");
