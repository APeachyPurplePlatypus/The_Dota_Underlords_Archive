// src: RTTI C_GameRules vtable slot 57 (client.dll:0xe8bea8), type descriptors C_BaseEntity and C_BasePlayer of the cast
#include "source2/client_game_rules.h"

// client.dll:0x861ea0
C_BasePlayer* C_GameRules::PlayerFromEntity(C_BaseEntity* pEntity) {
    return dynamic_cast<C_BasePlayer*>(pEntity);
}
