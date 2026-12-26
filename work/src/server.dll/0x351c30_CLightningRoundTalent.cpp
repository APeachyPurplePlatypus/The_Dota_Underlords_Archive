// src: RTTI (.?AVCLightningRoundTalent@@ in server.dll, COL off=0x0);
//      imp (vstdlib.dll!RandomInt);
//      reads server_dac_talent.h read-only.
// Reconstructed Source 2 server CLightningRoundTalent method (1 RVA / 32 B):
//   OnRoundStart (0x351c30, 32 B, exact-refs).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_talent_lightning_round.h"

// server.dll:0x351c30 (32 B, exact-refs)
void CLightningRoundTalent::OnRoundStart() {
    m_nSynergyLevel = RandomInt(1, 5);
}
