#pragma once
// The save and restore interface of the entity system: CGameEntitySystem::m_pListenerAux points to it in both modules.
// src: str "SV:  can't save, no IEntity2SaveRestore\n"; client.dll:0x118d6b0 and server.dll:0x12b3880, member +0x20b8.
//      The class behind it is CEntity2SaveRestore (entity2saverestore.h).

#include "tier1/utlstring.h"

struct CCommand;
class CLoadingSpawnGroup;
class CSaveRestoreBlockSet;
struct CSaveElapsedTime;
struct CSrFsUtlString; // saverestore_filesystem.h
struct SaveRestoreDataHandle_t;

enum ESaveType : uint8_t { // src: guess - save type enum from string dispatch (server.dll:0x782930)
    SAVE_NORMAL = 0,
    SAVE_QUICK = 1,
    SAVE_AUTOSAVE = 2,
    SAVE_AUTOSAVEDANGEROUS = 3,
};

struct SaveGameParams_t { // src: guess - save command parameters (sizeof 0x40, server.dll:0x782930, 0x40a930)
    ESaveType m_eSaveType;    // +0x00
    CUtlString m_sSaveName;   // +0x08
    CUtlString m_sComment;    // +0x10
    CUtlString m_sStr2;       // +0x18
    CUtlString m_sStr3;       // +0x20
    CUtlString m_sStr4;       // +0x28
    CUtlString m_sStr5;       // +0x30
    bool m_bWait;             // +0x38
    bool m_bMostRecent;       // +0x39
};
static_assert(sizeof(SaveGameParams_t) == 0x40, "SaveGameParams_t size");

class IEntity2SaveRestore {
public:
    virtual void Sr00(); virtual void Sr01(); virtual void Sr02();
    virtual bool IsRestoring();                                                        // slot 3 (+0x18)
    // slot 4 (+0x20): server.dll:0x742cf5. guess: every name
    virtual void RestoreSpawnGroupEntities(CSaveRestoreBlockSet* pBlockSet, void* pSource, CLoadingSpawnGroup* pGroup, int nArg, void* pInfo, void* pContext, void* pResult);
    virtual void Sr05(); virtual void Sr06(); virtual void Sr07();
    virtual void Sr08(); virtual void Sr09(); virtual void Sr10();
    virtual void ClearSaveDir();                                                       // slot 11 (+0x58): server.dll:0x72f2a0; str "SAVE/"; name guess (Source SDK CLogicAutosave::InputSave calls engine->ClearSaveDir() here)
    virtual void Sr12(); virtual void Sr13(); virtual void Sr14(); virtual void Sr15();
    virtual void Sr16(); virtual void Sr17(); virtual void Sr18(); virtual void Sr19();
    virtual SaveRestoreDataHandle_t* SaveGame_Start(const SaveGameParams_t& params);   // slot 20 (+0xa0): server.dll:0x72c530; str "ET:  SaveGame_Start"
    virtual void Sr21(); virtual void Sr22(); virtual void Sr23();
    virtual void Sr24(); virtual void Sr25(); virtual void Sr26();
    virtual void SaveGame(bool bDangerous, const char* pszName, const CCommand& args); // slot 27 (+0xd8)
    virtual void MarkAutosaveSafe();                                                   // slot 28 (+0xe0)
    virtual const CSaveElapsedTime& GetMostRecentElapsedTime() const;                  // slot 29 (+0xe8): server.dll:0x7312f0; guess: name (pairs with SetMostRecentElapsedTime at slot 30)
    virtual void Sr30();
    virtual void AccumulateElapsedTime();                                              // slot 31 (+0xf8): server.dll:0x731420; str "ET:  AccumulateElapsedTime"
    virtual void Sr32();
    virtual CUtlString LocalizeTokens(const CUtlString& strInput);                     // slot 33 (+0x108): server.dll:0x731680; guess: name
    virtual void Sr34(); virtual void Sr35();
    virtual CSrFsUtlString GetSaveName();                                             // slot 36 (+0x120) guess: name, as in CEntity2SaveRestore (client.dll:0x6ed3e0 prints the result)
    virtual void SetSaveDirectory(const char* pszDir);                                 // slot 37 (+0x128)
    virtual const char* GetSaveDirectory();                                            // slot 38 (+0x130)

    void FinishAsyncSave(); // src: server.dll:0x728a70
};
