// src: RTTI .?AVCDAC_UI_Popup_JullIntro@@ (registered by its constructor chain at client.dll 0x1c4380);
//      str "open", "FCVAR_NEVER_AS_STRING"; ConVar "dac_popup_patch_intro_url" (dynamic initializer 0x017b50)
// Patch-intro popup button: open the patch notes URL from dac_popup_patch_intro_url in the browser.
// Real name unknown: FUN_<rva>.
// Canonical recipe: area=game (14.29.30037, --profile valve, /d2OptimizeMagicStatics- /fp:fast).
#include "include/w220_dac_ui_popup_jullintro.h"

bool CDAC_UI_Popup_JullIntro::FUN_001c1e80() {
    ThreadShellExecuteEx("open", dac_popup_patch_intro_url.GetString(), NULL, NULL);
    return true;
}
