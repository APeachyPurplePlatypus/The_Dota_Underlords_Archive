#pragma once
// src: str ("-curtimeasserts" @ 0xd6de38, "UPDATE_STRING_TOKEN_DATABASE" @ 0xcf03d8,
//           "SteamUtils010" @ 0xd1fb90, "open" @ 0xd147c0, "SteamClient020" @ 0xe2f290)
//      imp:tier0.dll!CommandLine, imp:tier0.dll!Plat_GetEnv, imp:tier0.dll!ThreadShellExecuteEx,
//      imp:steam_api64.dll!SteamInternal_CreateInterface, imp:steam_api64.dll!SteamInternal_FindOrCreateUserInterface
//      client.dll:0x025a50, 0x0734b0, 0x0f5dc0, 0x17eb70, 0x665be0
// Canonical client platform, environment, and SteamAPI initialization helpers.

#include <stddef.h>
#include <stdint.h>

class IClientEnvCommandLine {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual int CheckParm(const char* pszParm, const char** ppszValues = nullptr) const = 0; // slot 8 (+0x40)
};

extern "C" {
__declspec(dllimport) IClientEnvCommandLine* CommandLine();                                                        // src: tier0.dll!CommandLine
__declspec(dllimport) const char* Plat_GetEnv(const char* pszVar);                                                 // src: tier0.dll!Plat_GetEnv
__declspec(dllimport) void ThreadShellExecuteEx(const char* pszOp, const char* pszFile, const char* pszParams, const char* pszDir); // src: tier0.dll!ThreadShellExecuteEx
__declspec(dllimport) void* SteamInternal_CreateInterface(const char* pszVersion);                                 // src: steam_api64.dll!SteamInternal_CreateInterface
__declspec(dllimport) void* SteamInternal_FindOrCreateUserInterface(int32_t hSteamUser, const char* pszVersion);   // src: steam_api64.dll!SteamInternal_FindOrCreateUserInterface
}

extern bool g_bClientCurTimeAsserts;       // src: client.dll:0x10aac41
extern bool g_bUpdateStringTokenDatabase;  // src: client.dll:0x112d9a8

struct CSteamClientInterfaceSlot {
    void* m_pSteamClient;

    void InitSteamClient(); // src: client.dll:0x665be0
};

struct CSteamUtilsInterfaceSlot {
    void* m_pSteamUtils;

    void InitSteamUtils(); // src: client.dll:0x0f5dc0
};

void InitCurTimeAssertsFromCommandLine();             // src: client.dll:0x025a50
void InitUpdateStringTokenDatabaseFromEnv();          // src: client.dll:0x0734b0
bool OpenExternalUrlInShell(void* pUnused, const char* pszUrl); // src: client.dll:0x17eb70
