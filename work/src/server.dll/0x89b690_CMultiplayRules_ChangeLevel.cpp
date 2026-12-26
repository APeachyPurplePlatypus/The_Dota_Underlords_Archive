// src: RTTI .?AVCMultiplayRules@@ slot 164; Source SDK game/shared/multiplay_gamerules.cpp ChangeLevel, IncrementMapCycleIndex.
#include "source2/server_entities.h"
#include "source2/interfaces/ivengineserver2.h"

extern "C" {
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int nMaxLen);
__declspec(dllimport) void Msg(const char* pMsg, ...);
}

extern ConVar nextlevel;                      // src: server.dll:0x12877d0
extern CUtlVector<char*> g_vecMapCycleList;   // src: server.dll:0x12821f8 (its count); Source SDK m_MapList
extern int g_nMapCycleIndex;                  // src: server.dll:0x12b850c; Source SDK m_nMapCycleindex
extern bool g_fGameOver;                      // src: server.dll:0x125e64d

enum { MAX_MAP_NAME = 32 }; // public Source SDK const.h

inline void IncrementMapCycleIndex() {
    // Reset index if we've passed the end of the map list
    if (++g_nMapCycleIndex >= g_vecMapCycleList.Count())
        g_nMapCycleIndex = 0;
}

// server.dll:0x89b690 (275 B)
void CMultiplayRules::ChangeLevel() {
    char szNextMap[MAX_MAP_NAME];

    if (nextlevel.GetString() && *nextlevel.GetString() && engine->IsMapValid(nextlevel.GetString())) {
        _V_strncpy(szNextMap, nextlevel.GetString(), sizeof(szNextMap));
    } else {
        GetNextLevelName(szNextMap, sizeof(szNextMap), false);
        IncrementMapCycleIndex();
    }

    g_fGameOver = true;
    Msg("CHANGE LEVEL: %s\n", szNextMap);
    engine->ChangeLevel(szNextMap, nullptr);
}
