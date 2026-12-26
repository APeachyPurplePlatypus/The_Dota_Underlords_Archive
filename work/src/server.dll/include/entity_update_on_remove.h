#pragma once
// src: server.dll:0x7d5ab0 (CBaseEntity::UpdateOnRemove, engine class CInfoSpawnGroupLoadUnload tag)
// Own header: the shared entity headers do not declare the non-virtual base call.
#include "../../../include/source2/server_entities.h"

// Non-virtual call to the base implementation shared by every UpdateOnRemove override.
void BaseEntity_UpdateOnRemove(CBaseEntity* pEntity); // src: server.dll:0x7d5ab0
