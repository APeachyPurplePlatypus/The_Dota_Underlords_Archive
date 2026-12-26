// src: RTTI CSource2Server; str "::ExecGameTypeCfg", "map/mapname", "launchoptions", "changelevel", "changelevel2",
//      "reserved", "Members/numSlots".
// CSource2Server::ApplyGameSettings: for the "::ExecGameTypeCfg" settings block of a reserved (lobby) server, the
// session gets one member slot unless the map change came from changelevel/changelevel2.
// Recipe: game/engine area (server.dll < 0xb0fe80), 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.
#include <stddef.h>
#include <stdint.h>

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: imp tier0.dll!V_stricmp_fast

// src: Source SDK public/tier1/KeyValues.h (methods used here; bodies at server.dll 0xbe0b20, 0xbe0c60, 0xbe03b0,
//      0xbe0a50, 0xbe8010)
class KeyValues {
public:
    const char* GetName() const;
    const char* GetString(const char* keyName = NULL, const char* defaultValue = "", char* pszOut = NULL, size_t maxlen = 0);
    KeyValues* FindKey(const char* keyName, bool bCreate = false);
    int GetInt(const char* keyName = NULL, int defaultValue = 0);
    void SetInt(const char* keyName, int value);
};

class IVEngineServer2;
extern IVEngineServer2* engine; // src: server.dll:0x12b5fb8

class CSource2Server {
public:
    void ApplyGameSettings(KeyValues* pKV); // server.dll:0x7b6600 (241 B, 3 chunks)
};

void CSource2Server::ApplyGameSettings(KeyValues* pKV)
{
    if (!pKV)
        return;

    if (!V_stricmp_fast(pKV->GetName(), "::ExecGameTypeCfg")) {
        if (!engine)
            return;

        const char* szNewMap = pKV->GetString("map/mapname", "");
        if (!szNewMap || !*szNewMap)
            return;

        KeyValues* pLaunchOptions = pKV->FindKey("launchoptions");
        if (!pLaunchOptions)
            return;

        if (pLaunchOptions->GetInt("changelevel") || pLaunchOptions->GetInt("changelevel2"))
            return;

        if (pLaunchOptions->FindKey("reserved")) {
            pKV->SetInt("Members/numSlots", 1);
        }
    }
}
