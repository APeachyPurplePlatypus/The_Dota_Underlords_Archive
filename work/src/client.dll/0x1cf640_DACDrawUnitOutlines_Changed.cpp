// src: str "dac_draw_unit_outlines", "Toggle drawing unit outlines." (registered with this change callback by
//      the dynamic initializer client.dll 0x018eb0); str "r_dac_portrait_outlines", "r_dota_glow_outline_size", "0.03"
// Change callback of the dac_draw_unit_outlines ConVar: turns the portrait outline render ConVars on or off.
// guess: name. The first parameter (the changed ConVar) is not used; its type is not known.
// Canonical recipe: area=game (14.29.30037, --profile valve, /d2OptimizeMagicStatics- /fp:fast).
#include "../../include/source2/tier1/convar.h"

void OnDrawUnitOutlinesChanged(void* pConVar, const bool* pbNewValue) {
    ConVarRef r_dac_portrait_outlines("r_dac_portrait_outlines");
    ConVarRef r_dota_glow_outline_size("r_dota_glow_outline_size");
    if (*pbNewValue) {
        r_dac_portrait_outlines.SetValue("1");
        r_dota_glow_outline_size.SetValue("0.03");
    } else {
        r_dac_portrait_outlines.SetValue("0");
        r_dota_glow_outline_size.SetValue("0");
    }
}
