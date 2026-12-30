// src: RTTI (.?AVCBaseGameStats@@ in server.dll, vtable 0xf2b138 slot 40);
//      str ("MOD", "Loading stats from '%s'\n", "gamestats.log", "Userid changed, clearing stats file\n");
//      imp:tier0.dll!V_stricmp_fast, imp:tier0.dll!Warning, imp:tier0.dll!V_strtoi64, imp:tier0.dll!g_pMemAlloc;
//      public Source SDK game/shared/gamestats.cpp CBaseGameStats::LoadFromFile.
// Recipe: game/engine area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.

#include "source2/tier1/utlbuffer.h"
#include "source2/filesystem.h"
#include "source2/server_gamestats.h"

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: imp:tier0.dll!V_stricmp_fast
__declspec(dllimport) void Warning(const char* pMsg, ...);                // src: imp:tier0.dll!Warning
}

#define GAMESTATS_FILE_VERSION 6
#define GAMESTATS_FILE_VERSION_OLD5 5
#define GAMESTATS_STANDARD_NOT_SAVED 0xFEEDBEEF

// server.dll:0x860b40 (1,002 B, chained 0x860b40..0x860f2a)
bool CBaseGameStats::LoadFromFile() {
    if (filesystem->FileExists(gamestats->GetStatSaveFileName(), "MOD")) {
        char fullpath[512];
        filesystem->RelativePathToFullPath(gamestats->GetStatSaveFileName(), "MOD", fullpath, sizeof(fullpath));
        StatsLog("Loading stats from '%s'\n", fullpath);
    }

    CUtlBuffer buf;
    if (filesystem->ReadFile(gamestats->GetStatSaveFileName(), "MOD", buf)) {
        bool bRetVal = true;

        int version = buf.GetShort();
        if (version > GAMESTATS_FILE_VERSION) {
            return false; // file is beyond our comprehension
        }

        // Get global stats version
        g_iStatsLoadedVersion = version;

        // Now get the userid
        buf.Get(g_szStatsLoadedUserID, 16);
        g_szStatsLoadedUserID[16] = 0;

        // Check for user id mismatch
        if (g_szStatsPseudoUniqueID[0] != 0) {
            if (V_stricmp_fast(g_szStatsLoadedUserID, g_szStatsPseudoUniqueID) != 0) {
                // Userid changed, clear the stats file
                filesystem->RemoveFile(gamestats->GetStatSaveFileName(), "MOD");
                filesystem->RemoveFile("gamestats.log", "MOD");
                Warning("Userid changed, clearing stats file\n");
                g_szStatsLoadedUserID[0] = 0;
                g_iStatsLoadedVersion = -1;
                gamestats->m_BasicStats.Clear();
                gamestats->LoadingEvent_PlayerIDDifferentThanLoadedStats();
                bRetVal = false;
            }

            if (version <= GAMESTATS_FILE_VERSION_OLD5) {
                gamestats->m_BasicStats.Clear();
                bRetVal = false;
            } else {
                bool bHasStandardStats = (*(int*)buf.PeekGet() != GAMESTATS_STANDARD_NOT_SAVED);
                if (bHasStandardStats) {
                    if (!gamestats->m_BasicStats.ParseFromBuffer(buf, version)) {
                        m_BasicStats.Clear();
                    }
                } else {
                    int nMarker;
                    buf.GetType(nMarker);
                }

                if (buf.TellPut() - buf.TellGet() != 0) {
                    gamestats->LoadCustomDataFromBuffer(buf);
                }
            }
        }

        return bRetVal;
    } else {
        filesystem->RemoveFile("gamestats.log", "MOD");
    }

    return false;
}
