// src: RTTI (.?AVCBaseGameStats_Driver@@ in server.dll); str "appid";
//      public Source SDK game/shared/gamestats.cpp CBaseGameStats_Driver::Shutdown
//      (with CollectData(STATSEND_APPSHUTDOWN) inlined at /Ob3).
// Recipe: game/engine area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_gamestats.h"
#include "source2/server_base_gamestats_driver.h"
#include "source2/engine_server_gc.h"
#include "source2/filesystem.h"

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);

#define MAX_PATH 260

static FileHandle_t s_LogFileHandle = FILESYSTEM_INVALID_HANDLE; // src: server.dll:0x12b6090

static void CollectData(CBaseGameStats_Driver* pDriver, StatSendType_t sendType) {
    CGamestatsData* pGamestatsData = g_pEngineServerGC->GetGamestatsData();
    if (pGamestatsData && pDriver->m_pGamestatsData) {
        delete pDriver->m_pGamestatsData;
        pDriver->m_pGamestatsData = nullptr;
    } else if (!pGamestatsData) {
        pGamestatsData = pDriver->m_pGamestatsData;
    }
    KeyValues* pKV = pGamestatsData->m_pKVData;

    int iAppID = g_pEngineServerGC->GetAppIDInt();
    pKV->SetInt("appid", iAppID);

    switch (sendType) {
    case STATSEND_LEVELSHUTDOWN: {
        char szMap[MAX_PATH + 1] = "";
        _V_strncpy(szMap, gpGlobals->m_pszMapName, sizeof(szMap));
        if (!szMap[0])
            return;
        KeyValues* pKVMap = new KeyValues("map");
        pKV->AddSubKey(pKVMap);
        pKVMap->SetString("mapname", szMap);
        pKV = pKVMap;
    } break;
    case STATSEND_APPSHUTDOWN:
        break;
    default:
        break;
    }

    pGamestatsData->m_bHaveData |= gamestats->AddDataForSend(pKV, sendType);
}

void CBaseGameStats_Driver::Shutdown() {
    m_bShuttingDown = true;

    gamestats->Event_Shutdown();

    if (gamestats->UseOldFormat()) {
        if (gamestats->AutoSave_OnShutdown())
            gamestats->SaveToFileNOW();

        if (gamestats->AutoUpload_OnShutdown())
            gamestats->UploadStatsFileNOW();
    } else {
        if (gamestats->StatTrackingEnabledForMod()) {
            ::CollectData(this, STATSEND_APPSHUTDOWN);
            SendData();
        }
    }

    if (s_LogFileHandle != FILESYSTEM_INVALID_HANDLE) {
        filesystem->Close(s_LogFileHandle);
        s_LogFileHandle = FILESYSTEM_INVALID_HANDLE;
    }

    if (m_pGamestatsData) {
        delete m_pGamestatsData;
        m_pGamestatsData = nullptr;
    }
}
