// server.dll 0x21f840 (48 B)
// src: str "CDAC_GM_Tutorial::OnSaveGameLoaded"; RTTI .?AVCDAC_GM_Tutorial@@ (CDACGameMode slot 30). This mode cannot be restored from a
// save game: the override only raises the assertion.
#include "../../include/source2/server_gamemodes.h"

void CDAC_GM_Tutorial::OnSaveGameLoaded()
{
    DAC_GM_ASSERT(false, "CDAC_GM_Tutorial::OnSaveGameLoaded");
}
