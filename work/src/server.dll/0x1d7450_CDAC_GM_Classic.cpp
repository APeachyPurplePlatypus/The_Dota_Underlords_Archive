// src: RTTI (.?AVCDAC_GM_Classic@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_gm_classic.h);
//      disasm server.dll:0x1d7450 (255 B).
// Reconstructed Source 2 server CDAC_GM_Classic method (1 RVA / 255 B):
//   GetShopTierOdds (0x1d7450, 255 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_dac_gm_classic.h"

// server.dll:0x1d7450 (255 B)
CDACShopOddsVector CDAC_GM_Classic::GetShopTierOdds() const {
    return CDACShopOddsVector({
        1.00f, 0.00f, 0.00f, 0.00f, 0.00f,
        0.80f, 0.20f, 0.00f, 0.00f, 0.00f,
        0.65f, 0.35f, 0.00f, 0.00f, 0.00f,
        0.50f, 0.40f, 0.10f, 0.00f, 0.00f,
        0.35f, 0.40f, 0.25f, 0.00f, 0.00f,
        0.25f, 0.35f, 0.35f, 0.05f, 0.00f,
        0.20f, 0.30f, 0.40f, 0.10f, 0.00f,
        0.18f, 0.24f, 0.35f, 0.20f, 0.03f,
        0.15f, 0.21f, 0.30f, 0.28f, 0.06f,
        0.12f, 0.18f, 0.28f, 0.32f, 0.10f,
        0.10f, 0.15f, 0.30f, 0.35f, 0.10f,
    });
}
