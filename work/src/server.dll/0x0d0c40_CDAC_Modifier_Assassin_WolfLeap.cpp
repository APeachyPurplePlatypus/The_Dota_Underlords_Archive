// src: RTTI (.?AVCDAC_Modifier_Assassin_WolfLeap@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Modifier 0x840);
//      reads dac_modifier.h read-only.
// Reconstructed Source 2 server CDAC_Modifier_Assassin_WolfLeap::UpdateMotion (CDAC_Modifier vtable slot 21)
// (server.dll:0x0d0c40, 63 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_dac_modifier_assassin_wolfleap.h"

// server.dll:0x0d0c40 (63 B)
bool CDAC_Modifier_Assassin_WolfLeap::UpdateMotion(float flDt) {
    if (!m_bMarkedForDeletion) {
        StepHorizontalMotion(flDt, m_bClampToBoard);
        ApplyHorizontalMotion(flDt);
    }
    return false;
}
