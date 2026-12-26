// game/shared/game_saverestore.cpp: CEntity2SaveRestore::FinishAsyncSave
// src: str "%s:  %s CEntity2SaveRestore::FinishAsyncSave\n"; file name and line of the lock at client.dll:0x6ed269; public SDK CSaveRestore.
//      server.dll:0x728a70 (513 B), client.dll:0x6ed1d0 (513 B) with /DCLIENT_DLL
#include "source2/entity2saverestore.h"
#include "source2/tier1/callqueue.h"

#ifdef CLIENT_DLL
#define DLL_NAME "CL"
#else
#define DLL_NAME "SV"
#endif

extern "C" __declspec(dllimport) LoggingResponse_t LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...);
extern int g_nEntity2SaveRestoreChannel; // src: server.dll:0x127ac48, client.dll:0x1153a7c; guess: name

void CEntity2SaveRestore::FinishAsyncSave() {
    static CThreadFastMutex s_Mutex; // src: server.dll:0x12d9228, client.dll:0x119a330; guess: name
    // volatile: the locking methods of CThreadFastMutex are volatile (tier0_fastmutex.h)
    CAutoLockT<volatile CThreadFastMutex> lock(s_Mutex, "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\game_saverestore.cpp", 0x2d2);
    LoggingSystem_IsChannelEnabled(g_nEntity2SaveRestoreChannel, LS_MESSAGE) &&
        LoggingSystem_Log(g_nEntity2SaveRestoreChannel, LS_MESSAGE, "%s:  %s CEntity2SaveRestore::FinishAsyncSave\n", DLL_NAME, GetSaveName().Get());
    if (m_pFunctorQueue && m_pFunctorQueue->Count()) {
        m_pFunctorQueue->CallQueued();
        g_pFullFileSystem->AsyncFinishAllWrites();
    }
    m_bAsyncSavePending = false;
}
