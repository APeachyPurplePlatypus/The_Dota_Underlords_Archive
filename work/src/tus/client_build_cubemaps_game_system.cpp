// src: client.dll, the static CBuildCubemapsGameSystem object (client.dll:0x10a9c00). Area game.
#include "source2/client_build_cubemaps_game_system.h"

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen); // src: imp:tier0.dll!_V_strncpy

inline CBuildCubemapsGameSystem::CBuildCubemapsGameSystem() {
    _V_strncpy(m_szCubemapMapName, "", sizeof(m_szCubemapMapName));
    m_bBuildRequested = false;
}

static CBuildCubemapsGameSystem g_BuildCubemapsGameSystem; // client.dll:0x22350; guess: name
