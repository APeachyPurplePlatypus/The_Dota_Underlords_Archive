#pragma once
// src: public Source 2 appframework/IAppSystem.h (AppSystemInfo_t: module name + interface name pair);
//      server.dll:0x849da0 CSource2Server::GetDependencies builds a function-local static table of these behind a
//      thread-safe-static guard (so the element type has a user-provided constructor), terminated by { NULL, NULL }.
// Owner: i9b (2026-11-28). Other headers forward-declare `struct AppSystemInfo_t;` (server_gamemodes.h).

struct AppSystemInfo_t {
    AppSystemInfo_t(const char* pModuleName, const char* pInterfaceName)
        : m_pModuleName(pModuleName), m_pInterfaceName(pInterfaceName) {}

    const char* m_pModuleName;    // +0x00
    const char* m_pInterfaceName; // +0x08
};
static_assert(sizeof(AppSystemInfo_t) == 0x10, "AppSystemInfo_t size");
