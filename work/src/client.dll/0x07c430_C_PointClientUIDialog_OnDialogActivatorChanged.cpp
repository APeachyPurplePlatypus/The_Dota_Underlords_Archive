// src: str "OnDialogActivatorChanged" of "CPointClientUIDialog" (registered at client.dll:0x07c650); schema C_PointClientUIDialog
#include "source2/client_point_client_ui_hud.h"
#include "source2/client_entity_handle_lookup.h"
#include "source2/client_game_rules.h"
#include "source2/client_ui_dialog_panel.h"

extern C_BasePlayer* g_pLocalPlayer; // src: client.dll:0x11622d8

// client.dll:0x07c430
void C_PointClientUIDialog::OnDialogActivatorChanged() {
    C_BasePlayer* pLocalPlayer = g_pLocalPlayer;
    C_GameRules* pGameRules = g_pGameRules;
    C_BasePlayer* pActivator = pGameRules->PlayerFromEntity(ClientEntityFromHandle(m_hActivator));
    if (pLocalPlayer && pActivator == pLocalPlayer) {
        IClientUIDialogModalManager* pModalManager = &g_ClientUIDialogModalMgr;
        CreatePanel(pModalManager->GetDialogParent());
    }
}
