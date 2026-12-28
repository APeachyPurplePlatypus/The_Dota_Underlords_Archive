// src: RTTI .?AVCEnvPlayerSurfaceTrigger@@; public Source SDK game/server/env_player_surface_trigger.cpp.
#include "source2/server_env_player_surface_trigger.h"
#include "source2/server_entity_handle_list.h"

// server.dll:0x8238a0 (486 B)
CEnvPlayerSurfaceTrigger::~CEnvPlayerSurfaceTrigger() {
    g_PlayerSurfaceTriggers.FindAndRemove(CHandle<CEnvPlayerSurfaceTrigger>(HandleFromEntity(this)));
}
