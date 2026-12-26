// src: str "CDACNetwork_Server::Reset()\n" (0xdae8c8), "CDACNetwork_Server::Reset" (0xdae8e8);
//      server.dll:0x2adfa0 (344 B, 3 chunks); inlines CMsgMatchSignoutData_Disconnections::Clear()
//      via LTCG and closes/deletes the 0x20-byte replay file recorder at +0x160.
#include <stddef.h>
#include <stdint.h>
#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlvector.h"
#include "source2/tier1/utlhashtable.h"
#include "dac_gcmessages_server.pb.h"

extern "C" {
__declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...);
}

extern int LOG_DAC_NETWORK; // src: server.dll:0x1273e38

class IBaseFileSystemNet {
public:
    virtual void Read() = 0;
    virtual void Write() = 0;
    virtual void Open() = 0;
    virtual void Close(void* hFile) = 0; // slot 3 (+0x18)
};

class IPrimaryFileSystemNet {
public:
    virtual void PrimarySlot0() = 0;
};

class IFileSystemNet : public IPrimaryFileSystemNet, public IBaseFileSystemNet {};

extern IFileSystemNet* g_pFullFileSystem; // src: server.dll:0x1254320

struct CUtlStringNet {
    char* m_pString;

    void Clear();           // src: server.dll:0xbdce80
    void FreeMemoryBlock(); // src: server.dll:0xbdd1b0

    ~CUtlStringNet()
    {
        if (m_pString) {
            FreeMemoryBlock();
        }
    }
};
static_assert(sizeof(CUtlStringNet) == 0x08, "CUtlStringNet size");

// src: guess - 0x20-byte file recorder closed in CDACNetwork_Server::Reset (0x2ae093)
//      and created in server.dll:0x2ad3d4.
class CDACReplayFileWriter {
public:
    void Close()
    {
        if (m_hFile) {
            g_pFullFileSystem->Close(m_hFile);
            m_hFile = nullptr;
            m_sFileName.Clear();
        }
    }

    ~CDACReplayFileWriter()
    {
        Close();
    }

    void* m_hFile;             // +0x00
    CUtlStringNet m_sFileName; // +0x08
    int32_t m_nWriteMode;      // +0x10
    uint64_t m_nBytesWritten;  // +0x18
};
static_assert(sizeof(CDACReplayFileWriter) == 0x20, "CDACReplayFileWriter size");

enum EDACGameMessages : int32_t {
    k_EDACGameMessages_None = 0
};

class CDACNetwork_Server {
public:
    // src: guess - 20-byte per-message stats updated at server.dll:0x2ac3a7..0x2ac3ce
    struct MsgStats_t {
        uint32_t m_unTotalCount;
        uint32_t m_unRoundCount;
        uint32_t m_unMaxBytes;
        uint32_t m_unTotalBytes;
        uint32_t m_unRoundBytes;
    };

    void Reset();                                                  // src: str - server.dll:0x2adfa0
    void DisconnectClients(int nReason, const char* pszContext);   // src: guess - server.dll:0x2add30

    CUtlMap<uint64_t, void*, int> m_mapClients;                    // +0x00 (0x30 B)
    CUtlVector<void*> m_vecPendingMessages;                        // +0x30 (0x18 B)
    CUtlMap<uint8_t, void*, int> m_mapChannelRoutes;               // +0x48 (0x30 B)
    uint64_t m_nLastSessionId;                                     // +0x78 (0x08 B)
    CUtlHashtable<uint64_t, uint64_t> m_mapPendingAcks;            // +0x80 (0x20 B)
    CMsgMatchSignoutData_Disconnections m_msgDisconnections;       // +0xa0 (0x30 B)
    CUtlMap<uint32_t, uint64_t, int> m_mapDisconnectTimes;         // +0xd0 (0x30 B)
    CUtlMap<EDACGameMessages, MsgStats_t, int> m_mapSentMsgStats;  // +0x100 (0x30 B)
    CUtlMap<EDACGameMessages, MsgStats_t, int> m_mapRecvMsgStats;  // +0x130 (0x30 B)
    CDACReplayFileWriter* m_pReplayWriter;                         // +0x160 (0x08 B)
};
static_assert(offsetof(CDACNetwork_Server, m_msgDisconnections) == 0xa0, "m_msgDisconnections offset");
static_assert(offsetof(CDACNetwork_Server, m_pReplayWriter) == 0x160, "m_pReplayWriter offset");

void CDACNetwork_Server::Reset()
{
    if (LoggingSystem_IsChannelEnabled(LOG_DAC_NETWORK, LS_WARNING)) {
        LoggingSystem_Log(LOG_DAC_NETWORK, LS_WARNING, "CDACNetwork_Server::Reset()\n");
    }

    DisconnectClients(2000, "CDACNetwork_Server::Reset");

    m_msgDisconnections.Clear();

    delete m_pReplayWriter;
    m_pReplayWriter = nullptr;
}
