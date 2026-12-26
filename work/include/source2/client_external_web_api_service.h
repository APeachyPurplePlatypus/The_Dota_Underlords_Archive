#pragma once
// src: RTTI .?AVCExternalWebApiService@@ (vtable client.dll:0xe52690), .?AVIGameIntegrationDataService@@;
//      str "Loading Game State Integration: %s\n", "cfg/gamestate_integration/gamestate_integration_*.cfg"
#include <stddef.h>

#include "tier1/utlvector.h"

class KeyValues;

class IGameIntegrationDataService;

// The services that the game state integration files describe. guess: names of the class and of its members
class CGameIntegrationServices {
public:
    void LoadConfigFiles();
    void LoadConfigFile(const char* pszFileName); // src: client.dll:0x6e7220

    CUtlVector<IGameIntegrationDataService*> m_vecServices; // +0x00
    bool m_bLoadConfigFiles;                                // +0x18 cleared when the files were read
};
static_assert(offsetof(CGameIntegrationServices, m_bLoadConfigFiles) == 0x18, "CGameIntegrationServices::m_bLoadConfigFiles");

extern CGameIntegrationServices g_GameIntegrationServices; // src: client.dll:0x10b2e10; guess: name
