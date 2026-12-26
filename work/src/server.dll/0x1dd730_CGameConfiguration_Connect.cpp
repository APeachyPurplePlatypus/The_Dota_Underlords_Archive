#include "source2/game_configuration.h"

// src: RTTI CGameConfiguration, IAppSystem::Connect (slot 0).
bool CGameConfiguration::Connect(CreateInterfaceFn factory) {
    if (!CTier4AppSystem<IGameConfiguration, 0>::Connect(factory))
        return false;

    ConnectSchemaModuleBase(&factory, 1);
    ++m_nSchemaConnectCount;
    return true;
}
