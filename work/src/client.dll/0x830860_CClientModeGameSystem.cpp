#include "source2/client_mode_game_system.h"

// src: RTTI CClientModeGameSystem, slot 11 at 0xe82250.
// src: guess - slot name follows IGameSystem in entity_common.h.
void CClientModeGameSystem::GameDeactivate(const EventGameDeactivate_t& msg)
{
    IVModeManager* modeManager = &g_DACModeManager;
    modeManager->v002();
    g_pClientMode->v030();
    g_pClientMode->v007();
}
