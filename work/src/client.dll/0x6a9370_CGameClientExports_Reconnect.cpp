// src: RTTI - CGameClientExports, IAppSystem::Reconnect.
#include "source2/client_game_client_exports.h"

void CGameClientExports::Reconnect(CreateInterfaceFn factory, const char* interfaceName) {
    ReconnectSchema(factory, interfaceName);
    ReconnectGameInterface(factory, interfaceName, 2);
}
