// src: RTTI - CGameClientExports, IAppSystem::Connect slot 0.
#include "source2/client_game_client_exports.h"

bool CGameClientExports::Connect(CreateInterfaceFn factory) {
    if (!ConnectSchema(factory))
        return false;
    ConnectGameInterfaces(&factory, 1, 2);
    return true;
}
