// src: str "CDACNetwork_Server::StartReplayRecording" (0xdae628),
//      "Failed to open replay file %s for writing\n" (0xdae5f8),
//      "Successfully opened replay file %s for writing\n" (0xdae678),
//      "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\dac\\dac_network_server.cpp" (0xdae6b0);
//      server.dll:0x2ad350 (796 B, 3 chunks).
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include "source2/filesystem.h"
#include "source2/tier1/convar.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlvector.h"
#include "source2/tier1/utlhashtable.h"
#include "dac_gcmessages_server.pb.h"

extern "C" {
__declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...);
}

extern int LOG_DAC_NETWORK;       // src: server.dll:0x1273e38
extern int LOG_DAC_NETWORK_ERROR; // src: server.dll:0x1273e3c
extern IFileSystem* g_pFullFileSystem; // src: server.dll:0x1254320
extern ConVar dac_record_replays; // src: server.dll:0x12745d0 (m_pParent at 0x1274608)

// src: guess - 0x20-byte replay file writer owned by CDACNetwork_Server at +0x160
class CDACReplayFileWriter {
public:
    CDACReplayFileWriter()
        : m_hFile(FILESYSTEM_INVALID_HANDLE)
        , m_sFileName()
        , m_nBytesWritten(0)
        , m_nReserved(0)
    {
    }

    ~CDACReplayFileWriter()
    {
        Close();
    }

    void Close()
    {
        if (m_hFile != FILESYSTEM_INVALID_HANDLE) {
            g_pFullFileSystem->Close(m_hFile);
            m_hFile = FILESYSTEM_INVALID_HANDLE;
            m_sFileName.Purge();
        }
    }

    bool OpenForWriting(const char* pszFilename)
    {
        Close();
        CUtlString sDir = pszFilename;
        sDir = sDir.DirName();
        g_pFullFileSystem->CreateDirHierarchy(sDir.Get(), "GAME");
        m_hFile = g_pFullFileSystem->Open(pszFilename, "wb", "GAME");
        if (m_hFile == FILESYSTEM_INVALID_HANDLE) {
            return false;
        }
        m_sFileName = pszFilename;
        return true;
    }

    void Write(const void* pData, int nBytes)
    {
        if (m_hFile != FILESYSTEM_INVALID_HANDLE) {
            g_pFullFileSystem->Write(pData, nBytes, m_hFile);
            m_nBytesWritten += nBytes;
        }
    }

    template <typename T>
    void Write(T value)
    {
        Write(&value, sizeof(T));
    }

    FileHandle_t m_hFile;      // +0x00
    CUtlString m_sFileName;    // +0x08
    uint32_t m_nBytesWritten;  // +0x10
    uint64_t m_nReserved;      // +0x18
};
static_assert(sizeof(CDACReplayFileWriter) == 0x20, "CDACReplayFileWriter size");

enum EDACGameMessages : int32_t {
    k_EDACGameMessages_None = 0
};

class CDACNetworkConnection;

class CDACNetwork_Server {
public:
    struct MsgStats_t {
        uint32_t m_unTotalCount;
        uint32_t m_unRoundCount;
        uint32_t m_unMaxBytes;
        uint32_t m_unTotalBytes;
        uint32_t m_unRoundBytes;
    };

    struct ChannelRoute_t {
        uint32_t m_unRouteId;
        uint32_t m_unFlags;
    };

    void StartReplayRecording(const char* pszFilename); // src: str - server.dll:0x2ad350

    CUtlMap<uint32_t, uint32_t, int> m_mapClients;                 // +0x00 (0x30 B)
    CUtlVector<void*> m_vecPendingMessages;                        // +0x30 (0x18 B)
    CUtlMap<uint32_t, ChannelRoute_t, int> m_mapChannelRoutes;     // +0x48 (0x30 B)
    uint64_t m_nLastSessionId;                                     // +0x78 (0x08 B)
    CUtlHashtable<uint64_t, CDACNetworkConnection*> m_mapPending;  // +0x80 (0x20 B)
    CMsgMatchSignoutData_Disconnections m_msgDisconnections;       // +0xa0 (0x30 B)
    CUtlMap<uint32_t, uint64_t, int> m_mapDisconnectTimes;         // +0xd0 (0x30 B)
    CUtlMap<EDACGameMessages, MsgStats_t, int> m_mapSentMsgStats;  // +0x100 (0x30 B)
    CUtlMap<EDACGameMessages, MsgStats_t, int> m_mapRecvMsgStats;  // +0x130 (0x30 B)
    CDACReplayFileWriter* m_pReplayWriter;                         // +0x160 (0x08 B)
};
static_assert(offsetof(CDACNetwork_Server, m_pReplayWriter) == 0x160, "m_pReplayWriter offset");

void CDACNetwork_Server::StartReplayRecording(const char* pszFilename)
{
    if (m_pReplayWriter) {
        delete m_pReplayWriter;
        m_pReplayWriter = nullptr;
    }

    if (!dac_record_replays.GetBool()) {
        return;
    }

    m_pReplayWriter = new CDACReplayFileWriter();
    if (!m_pReplayWriter->OpenForWriting(pszFilename)) {
        if (LoggingSystem_IsChannelEnabled(LOG_DAC_NETWORK_ERROR, LS_HIGHEST_SEVERITY)) {
            LoggingSystem_Log(
                LOG_DAC_NETWORK_ERROR,
                LS_HIGHEST_SEVERITY,
                LeafCodeInfo_t("C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\dac\\dac_network_server.cpp", 0x45d, "CDACNetwork_Server::StartReplayRecording"),
                "Failed to open replay file %s for writing\n",
                pszFilename);
        }
        delete m_pReplayWriter;
        m_pReplayWriter = nullptr;
        return;
    }

    if (LoggingSystem_IsChannelEnabled(LOG_DAC_NETWORK, LS_WARNING)) {
        LoggingSystem_Log(LOG_DAC_NETWORK, LS_WARNING, "Successfully opened replay file %s for writing\n", pszFilename);
    }

    m_pReplayWriter->Write<uint32_t>(1);
}
