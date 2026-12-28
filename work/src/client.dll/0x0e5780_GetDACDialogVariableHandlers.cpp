// src: RTTI .?AVCDACDialogVariableHandlers@@ (vtables client.dll:0xd12d38, 0xd12d08); str "player_info_individual_updated"
#include "source2/client_dac_dialog_variable_handlers.h"

// src: client.dll:0xe58d4..0xe58e9: the event registration of public SDK CGameEventListener::ListenForGameEvent, but its result is
// kept in m_nGameEventListenerID
inline CDACDialogVariableHandlers::CDACDialogVariableHandlers()
    : m_PersonaStateChange(this, &CDACDialogVariableHandlers::OnPersonaStateChange) {
    m_bRegisteredForEvents = true;
    m_nGameEventListenerID = g_pGameEventManager2->AddListener(this, "player_info_individual_updated", false);
}

// client.dll:0xe5780
CDACDialogVariableHandlers& GetDACDialogVariableHandlers() {
    static CDACDialogVariableHandlers s_Handlers;
    return s_Handlers;
}
