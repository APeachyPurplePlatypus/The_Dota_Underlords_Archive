// src: str "%s:  %s CEntity2SaveRestore::DispatchAsyncSave\n", "CEntity2SaveRestore::FinishAsyncSave"; RTTI of the functor
//      CMemberFunctor0<CEntity2SaveRestore*, void (CEntity2SaveRestore::*)(), ...> (vtable server.dll:0xeee870).
#include "../../include/source2/entity2saverestore.h"
#include "../../include/source2/tier1/functors.h"

extern "C" __declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int channelID, int severity);
extern "C" __declspec(dllimport) int LoggingSystem_Log(int channelID, int severity, const char* pMessageFormat, ...);
extern int g_nEntity2SaveRestoreChannel; // src: server.dll:0x127ac48; guess: name

// server.dll:0x728c80
void CEntity2SaveRestore::DispatchAsyncSave() {
    m_bAsyncSavePending = true;
    LoggingSystem_IsChannelEnabled(g_nEntity2SaveRestoreChannel, 0) &&
        LoggingSystem_Log(g_nEntity2SaveRestoreChannel, 0, "%s:  %s CEntity2SaveRestore::DispatchAsyncSave\n", "SV", GetSaveName().Get());
    IThreadPool* pThreadPool = m_pActiveThreadPool;
    if (pThreadPool && m_bUseThreadPool)
        pThreadPool->AddFunctorInternal(CreateFunctor(this, &CEntity2SaveRestore::FinishAsyncSave), nullptr,
                                        "CEntity2SaveRestore::FinishAsyncSave", 8);
    else
        FinishAsyncSave();
}
