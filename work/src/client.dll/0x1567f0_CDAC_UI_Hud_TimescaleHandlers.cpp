// src: RTTI .?AVCDAC_UI_Hud@@ (constructor client.dll 0x14e700 registers both handlers); str "host_timescale"
// HUD game-speed controls: scale host_timescale by a factor, or reset it to 1.0, then refresh the
// on-screen speed readout. Real names unknown: FUN_<rva>.
// Canonical recipe: area=game (14.29.30037, --profile valve, /d2OptimizeMagicStatics- /fp:fast).
#include "../../include/source2/client_panorama_social_hud_handlers.h"
#include "../../include/source2/tier1/convar.h"

bool CDAC_UI_Hud::FUN_001567f0(float flFactor) {
    ConVarRef host_timescale("host_timescale");
    host_timescale.SetValue(flFactor * host_timescale.GetFloat());
    UpdateTimescaleButtons();
    return true;
}

bool CDAC_UI_Hud::FUN_00156850() {
    ConVarRef host_timescale("host_timescale");
    host_timescale.SetValue(1.0f);
    UpdateTimescaleButtons();
    return true;
}
