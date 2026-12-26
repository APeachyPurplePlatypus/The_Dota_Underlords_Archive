// server.dll:0x1dd6a0: CGameConfiguration, vtable slot 1 (RTTI .?AVCGameConfiguration@@, .?AVCGameConfigurationDAC@@)
#include "source2/game_configuration.h"

void CGameConfiguration::Disconnect() {
    Tier2_DisconnectExtra(m_vecSchemaEntries.begin(), m_vecSchemaEntries.Count());
    while (m_nSchemaConnectCount > 0) {
        Tier2_DisconnectLibraries();
        --m_nSchemaConnectCount;
    }
    Tier1_DisconnectLibraries();
}
