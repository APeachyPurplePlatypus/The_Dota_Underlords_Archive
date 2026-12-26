// src: RTTI (.?AVCDAC_Ability_Venomancer_VenomousGale@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Ability_Venomancer_VenomousGale 0x630 [1 field]);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CDAC_Ability_Venomancer_VenomousGale::OnVenomousGaleTick (server.dll:0x11cba0, 103 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_dac_ability_venomancer_venomous_gale.h"

// server.dll:0x11cba0 (103 B)
void CDAC_Ability_Venomancer_VenomousGale::OnVenomousGaleTick() {
    float flCurTime = (!gpGlobals) ? 0.0f : gpGlobals->GetCurTime();
    if (flCurTime > m_flLastBuffTime + 0.25f) {
        m_flLastBuffTime = flCurTime;
    }
}
