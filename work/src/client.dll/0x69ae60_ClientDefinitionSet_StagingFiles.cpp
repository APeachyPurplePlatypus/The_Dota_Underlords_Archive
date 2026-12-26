// src: str "dac_ignore_staging_files" (ConVar client.dll:0x115c2d0, initialiser 0x037720 passes 0x69ae60 as its change
//      callback); str "CDACGameRules" (callback table client.dll:0x10aee98, 0x69b310 is its third callback)
#include "source2/dac_game_manager.h"
#include "source2/tier1/convar.h"

extern ConVar dac_ignore_staging_files; // src: client.dll:0x115c2d0

// client.dll:0x69ae60; guess: name
void OnIgnoreStagingFilesChanged(IConVar* pConVar, const char* pszOldValue, float flOldValue) {
    int32_t nDefinitionSet = dac_ignore_staging_files.GetBool() ? 1 : 2;
    g_pDACGameManager->ClientActivateDefinitionSet(&nDefinitionSet);
}

// client.dll:0x69b310; guess: name
bool CDACGameRules_ClientInit() {
    int32_t nDefinitionSet = dac_ignore_staging_files.GetBool() ? 1 : 2;
    g_pDACGameManager->ClientActivateDefinitionSet(&nDefinitionSet);
    return true;
}
