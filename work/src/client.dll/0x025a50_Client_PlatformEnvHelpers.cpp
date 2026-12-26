// src: str ("-curtimeasserts", "UPDATE_STRING_TOKEN_DATABASE", "SteamUtils010", "open", "SteamClient020")
//      imp:tier0.dll!CommandLine, imp:tier0.dll!Plat_GetEnv, imp:tier0.dll!ThreadShellExecuteEx,
//      imp:steam_api64.dll!SteamInternal_CreateInterface, imp:steam_api64.dll!SteamInternal_FindOrCreateUserInterface
//      client.dll:0x025a50, 0x0734b0, 0x0f5dc0, 0x17eb70, 0x665be0
// Reconstructed client platform, environment, and SteamAPI initialization helpers.

#include "../../include/source2/client_platform_env_helpers.h"

void InitCurTimeAssertsFromCommandLine() {
    g_bClientCurTimeAsserts = (CommandLine()->CheckParm("-curtimeasserts", nullptr) != 0);
}

void InitUpdateStringTokenDatabaseFromEnv() {
    g_bUpdateStringTokenDatabase = (Plat_GetEnv("UPDATE_STRING_TOKEN_DATABASE") != nullptr);
}

void CSteamUtilsInterfaceSlot::InitSteamUtils() {
    m_pSteamUtils = SteamInternal_FindOrCreateUserInterface(0, "SteamUtils010");
}

bool OpenExternalUrlInShell(void* pUnused, const char* pszUrl) {
    (void)pUnused;
    ThreadShellExecuteEx("open", pszUrl, nullptr, nullptr);
    return true;
}

void CSteamClientInterfaceSlot::InitSteamClient() {
    m_pSteamClient = SteamInternal_CreateInterface("SteamClient020");
}
