// server.dll 0x213990 (48 B)
// src: str "CDAC_GM_Puzzle::OnSaveGameLoaded"; RTTI .?AVCDAC_GM_Puzzle@@ (CDACGameMode slot 30). This mode cannot be restored from a
// save game: the override only raises the assertion.
#include "../../include/source2/server_gamemodes.h"

void CDAC_GM_Puzzle::OnSaveGameLoaded()
{
    DAC_GM_ASSERT(false, "CDAC_GM_Puzzle::OnSaveGameLoaded");
}
