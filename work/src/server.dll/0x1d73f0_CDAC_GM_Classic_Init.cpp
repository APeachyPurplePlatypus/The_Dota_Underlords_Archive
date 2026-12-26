// server.dll:0x1d73f0: CDAC_GM_Classic, vtable slot 84 (RTTI .?AVCDAC_GM_Classic@@): experience needed for each player level
#include "source2/server_dac_gm_classic.h"

CDACExperienceVector CDAC_GM_Classic::GetXPTable() {
    return {0, 1, 2, 4, 8, 16, 32, 56, 88, 128};
}
