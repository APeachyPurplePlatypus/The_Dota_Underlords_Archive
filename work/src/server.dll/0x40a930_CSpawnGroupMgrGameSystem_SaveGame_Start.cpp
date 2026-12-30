// src: RTTI .?AVCSpawnGroupMgrGameSystem@@ (IGameSpawnGroupMgr slot 11, server.dll:0x40a930, 995 B, 4 chunks);
//      str "SOURCE2 SAVE COMMENT", "%u:%02u:%02u", "ET:  SaveGame_Start at %u %s : '%s'\nET:  '%s'\n".
#include "source2/server_spawngroup_mgr.h"
#include "source2/server_entities.h"
#include "source2/ientity2_save_restore.h"
#include "source2/entity2saverestore.h"

static int g_nElapsedTimeLogChannel = 0; // src: server.dll:0x127ac4c; guess: name

static inline IEntity2SaveRestore* GetSaveRestore() {
    return static_cast<IEntity2SaveRestore*>(g_pGameEntitySystem->m_pListenerAux);
}

static CUtlString FormatElapsedTime(uint32_t nTotal) {
    uint32_t nHours = nTotal / 3600u;
    uint32_t nRem = nTotal - nHours * 3600u;
    uint32_t nMinutes = nRem / 60u;
    uint32_t nSecs = nRem - nMinutes * 60u;

    CUtlString sFormatted;
    sFormatted.Format("%u:%02u:%02u", nHours, nMinutes, nSecs);
    return sFormatted;
}

static inline void MoveCommentFromOwned(CUtlString& dst, CUtlStringOwned&& src) {
    char* pMoved = const_cast<char*>(src.m_pString);
    if (dst.m_pString)
        dst.FreeMemoryBlock();
    dst.m_pString = pMoved;
    src.m_pString = nullptr;
}

// server.dll:0x40a930 (995 B, 4 chunks)
SaveRestoreDataHandle_t* CSpawnGroupMgrGameSystem::SaveGame_Start(const SaveGameParams_t& params) {
    SaveGameParams_t localParams(params);

    GetSaveRestore()->AccumulateElapsedTime();
    const CSaveElapsedTime& elapsedTime = GetSaveRestore()->GetMostRecentElapsedTime();

    CUtlString strComment("SOURCE2 SAVE COMMENT");
    if (g_pGameRules) {
        MoveCommentFromOwned(strComment, g_pGameRules->GetSaveComment());
    }

    strComment += CUtlString(" ") + FormatElapsedTime(elapsedTime.m_nElapsedSeconds);

    CUtlString strLocalized = GetSaveRestore()->LocalizeTokens(strComment);

    LoggingSystem_IsChannelEnabled(g_nElapsedTimeLogChannel, static_cast<LoggingSeverity_t>(1)) &&
        LoggingSystem_Log(g_nElapsedTimeLogChannel, static_cast<LoggingSeverity_t>(1),
                          "ET:  SaveGame_Start at %u %s : '%s'\nET:  '%s'\n",
                          elapsedTime.m_nElapsedSeconds,
                          FormatElapsedTime(elapsedTime.m_nElapsedSeconds).Get(),
                          strComment.Get(),
                          strLocalized.Get());

    localParams.m_sComment = strComment.Get();
    return GetSaveRestore()->SaveGame_Start(localParams);
}
