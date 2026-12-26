#pragma once
// src: build 552 libengine2.dylib CHostStateMgr (22 slots, RTTI verified) + public Source 2 SDK
//      public/engine/hoststate.h ("HostStateMgr001").
//      String anchors verified 1:1 in libengine2.dylib:
//        slot 11 (+0x58): "Quitting" (RequestHS_Quit)
//        slot 12 (+0x60): "addons" / "Idle (%s)" (RequestHS_Idle)
//        slot 16 (+0x80): "levelload" / "Restoring Save (%s)" (RequestHS_LoadSaveGame)

#include "iapp_system.h"

class KeyValues;

class IHostStateMgr : public IAppSystem {
public:
    virtual void RequestHS_Quit() = 0;                                                                              // slot 11 (+0x58)
    virtual void RequestHS_Idle(KeyValues* pKV) = 0;                                                                // slot 12 (+0x60)
    virtual void RequestHS_Connect(const char* pszAddress, KeyValues* pKV) = 0;                                     // slot 13 (+0x68)
    virtual void RequestHS_ChangelevelReconnect(const char* pszMap, KeyValues* pKV) = 0;                            // slot 14 (+0x70)
    virtual void RequestHS_LoadSpawnGroup(const char* pszMap, const char* pszAddon, bool bUnk, KeyValues* pKV) = 0; // slot 15 (+0x78)
    virtual void RequestHS_LoadSaveGame(const char* pszSave, const char* pszAddon, KeyValues* pKV) = 0;             // slot 16 (+0x80)
    virtual void RequestHS_PlayDemo(const char* pszDemo, const char* pszAddon, bool bTimeDemo, KeyValues* pKV) = 0; // slot 17 (+0x88)
    virtual void RequestHS_PlayBroadcast(const char* pszUrl, KeyValues* pKV) = 0;                                   // slot 18 (+0x90)
    virtual void RequestHS_DownloadAddons(KeyValues* pKV) = 0;                                                      // slot 19 (+0x98)
    virtual void RequestHS_SourceTVRelay(const char* pszAddr, KeyValues* pKV) = 0;                                  // slot 20 (+0xa0)
    virtual void RequestHS_ReloadLastSaveGame() = 0;                                                                // slot 21 (+0xa8)
};

extern IHostStateMgr* g_pHostStateMgr; // src: server.dll:0x12545e0, client.dll:0x111bee0
