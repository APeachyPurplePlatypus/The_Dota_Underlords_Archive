#include "source2/game_config_dac.h"
#include "source2/gameentitysystem.h"

// src: RTTI CGameConfigurationDAC, slot 22
// src: guess - reset the server Steam interfaces, query cache and entity call state.
void CGameConfigurationDAC::ResetServerState() {
    g_bServerSteamInitialized = false;
    g_ServerSteamContext = {};
    ResetQueryCache();
    m_bAllowPrecache = false;
}
