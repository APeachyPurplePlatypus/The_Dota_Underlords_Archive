#pragma once
// src: imp (tier0.dll!?LoggingSystem_Log@@YA?AW4LoggingResponse_t@@HW4LoggingSeverity_t@@PEBULoggingMetaData_t@@VColor@@PEBDZZ,
//      tier0.dll!LoggingSystem_Log, tier0.dll!LoggingSystem_IsChannelEnabled, tier0.dll!g_pMemAlloc);
//      disasm server.dll:0x3a9169..0x3a9442, client.dll:0x25ec09..0x25eee2 ("CmdLinkA" metadata construction & teardown).
// Canonical Source 2 logging metadata node and command-link metadata helper.

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/color.h"
#include "source2/tier1/utlmemory.h"

struct LoggingMetaData_t {
    const LoggingMetaData_t* m_pNext; // +0x00 // src: server.dll:0x3a9187, 0x3a9399
    uint64_t m_nMetaDataID;           // +0x08 // src: server.dll:0x3a918c ("CmdLinkA" = 0x416b6e694c646d43)
    void* m_pData;                    // +0x10 // src: server.dll:0x3a9191, 0x3a91be, 0x3a9210
    size_t m_nDataSize;               // +0x18 // src: server.dll:0x3a9196, 0x3a93c8
    uint8_t m_nFlags;                 // +0x20 // src: server.dll:0x3a91c8 (1 = CmdLinkA), 0x3edeb2 (3 = MetaTxtA) guess: name
};
static_assert(offsetof(LoggingMetaData_t, m_nMetaDataID) == 0x08, "LoggingMetaData_t::m_nMetaDataID offset");
static_assert(offsetof(LoggingMetaData_t, m_pData) == 0x10, "LoggingMetaData_t::m_pData offset");
static_assert(offsetof(LoggingMetaData_t, m_nDataSize) == 0x18, "LoggingMetaData_t::m_nDataSize offset");
static_assert(offsetof(LoggingMetaData_t, m_nFlags) == 0x20, "LoggingMetaData_t::m_nFlags offset");

// Command-link logging metadata ("CmdLinkA"): heap-allocates a 4-byte slot header + NUL-terminated command string.
// guess: name (inlined at server.dll:0x3a917b..0x3a921b, 0x3a938f..0x3a9442; client.dll:0x25ec1b..0x25ecbb, 0x25ee2f..0x25eee2)
class CLoggingCommandLinkMetaData : public LoggingMetaData_t {
public:
    CLoggingCommandLinkMetaData(const char* pszCommand, int32_t nSplitScreenSlot = 0) {
        m_pNext = nullptr;
        m_nMetaDataID = 0x416b6e694c646d43ull; // "CmdLinkA"
        m_pData = nullptr;
        int nLen = static_cast<int>(strlen(pszCommand));
        m_nDataSize = static_cast<size_t>(nLen) + 5;
        m_pData = g_pMemAlloc->Alloc(m_nDataSize);
        m_nFlags = 1;
        *static_cast<int32_t*>(m_pData) = nSplitScreenSlot;
        memcpy(static_cast<char*>(m_pData) + sizeof(int32_t), pszCommand, static_cast<size_t>(nLen) + 1);
    }

    ~CLoggingCommandLinkMetaData() {
        g_pMemAlloc->Free(m_pData);
    }
};

extern "C" {
__declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity,
                                            const char* pMessageFormat, ...);
}

__declspec(dllimport) LoggingResponse_t LoggingSystem_Log(int channelID, LoggingSeverity_t severity,
                                                          const LoggingMetaData_t* pMetaData, Color color,
                                                          const char* pMessageFormat, ...);
