// src: RTTI .?AVCDACDialogVariableHandlers@@ (Steam callback PersonaStateChange_t, client.dll:0x0e69c0)
#include "source2/client_dac_dialog_variable_handlers.h"

static const int k_EPersonaChangeName = 0x0001; // public Steamworks SDK steam/isteamfriends.h

void RemovePersonaPanels(CUtlHashMapLarge<uint32_t, DialogVariablePanelVector_t*>* pMap, const uint64_t& ulSteamID); // src: client.dll:0x0ea160; guess: name

// client.dll:0x0e69c0
void CDACDialogVariableHandlers::OnPersonaStateChange(PersonaStateChange_t* pParam) {
    uint64_t ulSteamID = pParam->m_ulSteamID;
    if (pParam->m_nChangeFlags & k_EPersonaChangeName)
        RemovePersonaPanels(&m_mapPersonaPanels, ulSteamID);
}
