#pragma once
// src: Steamworks SDK isteamremotestorage.h / isteamclient.h (vtable order), steam_api_internal.h; str
//      "STEAMREMOTESTORAGE_INTERFACE_VERSION016" @ client.dll:0xda6bb8

#include <stdint.h>

#include "client_steam_api_context.h"

typedef int32_t HSteamPipe;
typedef int32_t HSteamUser;

extern "C" __declspec(dllimport) void* SteamInternal_ContextInit(void* pContextInitData);
extern "C" __declspec(dllimport) HSteamPipe SteamAPI_GetHSteamPipe();

#define STEAMREMOTESTORAGE_INTERFACE_VERSION "STEAMREMOTESTORAGE_INTERFACE_VERSION016"

class ISteamRemoteStorage {
public:
    virtual bool FileWrite(const char* pchFile, const void* pvData, int32_t cubData) = 0;                 // slot 0
    virtual int32_t FileRead(const char* pchFile, void* pvData, int32_t cubDataToRead) = 0;               // slot 1
    virtual uint64_t FileWriteAsync(const char* pchFile, const void* pvData, uint32_t cubData) = 0;       // slot 2
    virtual uint64_t FileReadAsync(const char* pchFile, uint32_t nOffset, uint32_t cubToRead) = 0;        // slot 3
    virtual bool FileReadAsyncComplete(uint64_t hReadCall, void* pvBuffer, uint32_t cubToRead) = 0;       // slot 4
    virtual bool FileForget(const char* pchFile) = 0;                                                     // slot 5
    virtual bool FileDelete(const char* pchFile) = 0;                                                     // slot 6
    virtual uint64_t FileShare(const char* pchFile) = 0;                                                  // slot 7
    virtual bool SetSyncPlatforms(const char* pchFile, int32_t eRemoteStoragePlatform) = 0;               // slot 8
    virtual uint64_t FileWriteStreamOpen(const char* pchFile) = 0;                                        // slot 9
    virtual bool FileWriteStreamWriteChunk(uint64_t writeHandle, const void* pvData, int32_t cubData) = 0; // slot 10
    virtual bool FileWriteStreamClose(uint64_t writeHandle) = 0;                                          // slot 11
    virtual bool FileWriteStreamCancel(uint64_t writeHandle) = 0;                                         // slot 12
    virtual bool FileExists(const char* pchFile) = 0;                                                     // slot 13
    virtual bool FilePersisted(const char* pchFile) = 0;                                                  // slot 14
    virtual int32_t GetFileSize(const char* pchFile) = 0;                                                 // slot 15
};

class ISteamClient {
public:
    virtual HSteamPipe CreateSteamPipe() = 0;                                                             // slot 0
    virtual bool BReleaseSteamPipe(HSteamPipe hSteamPipe) = 0;                                            // slot 1
    virtual HSteamUser ConnectToGlobalUser(HSteamPipe hSteamPipe) = 0;                                    // slot 2
    virtual HSteamUser CreateLocalUser(HSteamPipe* phSteamPipe, int32_t eAccountType) = 0;                // slot 3
    virtual void ReleaseUser(HSteamPipe hSteamPipe, HSteamUser hUser) = 0;                                // slot 4
    virtual void* GetISteamUser(HSteamUser hSteamUser, HSteamPipe hSteamPipe, const char* pchVersion) = 0; // slot 5
    virtual void* GetISteamGameServer(HSteamUser hSteamUser, HSteamPipe hSteamPipe, const char* pchVersion) = 0; // slot 6
    virtual void SetLocalIPBinding(const void* unIP, uint16_t usPort) = 0;                                // slot 7
    virtual void* GetISteamFriends(HSteamUser hSteamUser, HSteamPipe hSteamPipe, const char* pchVersion) = 0; // slot 8
    virtual void* GetISteamUtils(HSteamPipe hSteamPipe, const char* pchVersion) = 0;                      // slot 9
    virtual void* GetISteamMatchmaking(HSteamUser hSteamUser, HSteamPipe hSteamPipe, const char* pchVersion) = 0; // slot 10
    virtual void* GetISteamMatchmakingServers(HSteamUser hSteamUser, HSteamPipe hSteamPipe, const char* pchVersion) = 0; // slot 11
    virtual void* GetISteamGenericInterface(HSteamUser hSteamUser, HSteamPipe hSteamPipe, const char* pchVersion) = 0; // slot 12
};

extern void* g_SteamClientContextInit; // src: client.dll:0x107f3e8 (init callback 0x665be0)

inline ISteamClient* SteamClient() {
    return *static_cast<ISteamClient**>(SteamInternal_ContextInit(&g_SteamClientContextInit));
}

// src: Steamworks SDK STEAM_DEFINE_USER_INTERFACE_ACCESSOR (init callback client.dll:0x3145b0)
inline ISteamRemoteStorage* SteamRemoteStorage() {
    static void* s_CallbackCounterAndContext[3] = { (void*)&SteamAPI_Init_ISteamRemoteStorage, 0, 0 };
    return *static_cast<ISteamRemoteStorage**>(SteamInternal_ContextInit(s_CallbackCounterAndContext));
}
