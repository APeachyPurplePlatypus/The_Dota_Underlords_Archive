// src: RTTI (??_7CEntity2SaveRestore@@6B@), str "CEntity2SaveRestore::StreamEntitiesToFile on %s failed\n";
//      client.dll:0x6f04a0 (514 B, 3 chunks), server.dll:0x72cab0 (514 B, 3 chunks).
// Canonical recipe: engine (`14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`, plus `/DCLIENT_DLL` for client.dll).

#include "source2/entity2saverestore.h"
#include "source2/game_vector_element_types.h"
#include "source2/tier1/utlvector.h"

extern "C" __declspec(dllimport) LoggingResponse_t LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...);

extern int LOG_SAVE_RESTORE; // src: client.dll:0x11617e8, server.dll:0x1289198

// src: guess - saved spawn group entry appended to SaveRestoreDataHandle_t::m_vecSpawnGroups (sizeof == 0x50)
struct SaveSpawnGroupEntry_t {
    CUtlString m_sName;          // +0x00
    matrix3x4a_t m_mWorldOffset; // +0x10
    bool m_bIsClient;            // +0x40

    SaveSpawnGroupEntry_t() : m_bIsClient(false) {}
};
static_assert(offsetof(SaveSpawnGroupEntry_t, m_mWorldOffset) == 0x10, "SaveSpawnGroupEntry_t::m_mWorldOffset");
static_assert(offsetof(SaveSpawnGroupEntry_t, m_bIsClient) == 0x40, "SaveSpawnGroupEntry_t::m_bIsClient");
static_assert(sizeof(SaveSpawnGroupEntry_t) == 0x50, "SaveSpawnGroupEntry_t size");

// src: macOS RTTI SaveRestoreDataHandle_t__ (server.dll:0x72ca42 alloc 0x70 B, 0x40ad20 copy first 0x40 B)
struct SaveRestoreDataHandle_t {
    uint8_t m_eSaveType;                                // +0x00
    CUtlString m_sSaveName;                             // +0x08
    CUtlString m_sComment;                              // +0x10
    CUtlString m_sMapName;                              // +0x18
    CUtlString m_sLandmarkName;                         // +0x20
    CUtlString m_sTransitionName;                       // +0x28
    CUtlString m_sNextMapName;                          // +0x30
    bool m_bWait;                                       // +0x38
    bool m_bMostRecent;                                 // +0x39
    CUtlVector<SaveSpawnGroupEntry_t> m_vecSpawnGroups; // +0x40
    CCallQueue* m_pFunctorQueue;                        // +0x58
    IThreadPool* m_pActiveThreadPool;                   // +0x60
    bool m_bUseThreadPool;                              // +0x68
};
static_assert(offsetof(SaveRestoreDataHandle_t, m_vecSpawnGroups) == 0x40, "SaveRestoreDataHandle_t::m_vecSpawnGroups");
static_assert(sizeof(SaveRestoreDataHandle_t) == 0x70, "SaveRestoreDataHandle_t size");

// src: guess - spawn group stream parameters passed to slot 22 and StreamEntitiesToFile (client.dll:0x6ed810, 0x6f04a0)
struct SaveSpawnGroupParams_t {
    float m_flCurTime;           // +0x00
    int m_nTick;                 // +0x04
    matrix3x4a_t m_mWorldOffset; // +0x10
    CUtlString m_sName;          // +0x40
};
static_assert(offsetof(SaveSpawnGroupParams_t, m_mWorldOffset) == 0x10, "SaveSpawnGroupParams_t::m_mWorldOffset");
static_assert(offsetof(SaveSpawnGroupParams_t, m_sName) == 0x40, "SaveSpawnGroupParams_t::m_sName");

// src: guess - CEntity2SaveRestore slot 22 (client.dll:0x6f04a0, server.dll:0x72cab0, 514 B)
bool CEntity2SaveRestore::SaveGame_StreamSpawnGroup(SaveRestoreDataHandle_t* pSaveHandle,
                                                    const SaveSpawnGroupParams_t* pParams) {
    if (!pSaveHandle) {
        return false;
    }

    SaveSpawnGroupEntry_t entry;
    entry.m_sName = pParams->m_sName;
    entry.m_mWorldOffset = pParams->m_mWorldOffset;
#ifdef CLIENT_DLL
    entry.m_bIsClient = true;
#else
    entry.m_bIsClient = false;
#endif

    if (!StreamEntitiesToFile(pSaveHandle, pParams)) {
        if (LoggingSystem_IsChannelEnabled(LOG_SAVE_RESTORE, static_cast<LoggingSeverity_t>(2))) {
            LoggingSystem_Log(LOG_SAVE_RESTORE, static_cast<LoggingSeverity_t>(2),
                              "CEntity2SaveRestore::StreamEntitiesToFile on %s failed\n",
                              pParams->m_sName.Get());
        }
        return false;
    }

    pSaveHandle->m_vecSpawnGroups.AddToTail(entry);
    return true;
}
