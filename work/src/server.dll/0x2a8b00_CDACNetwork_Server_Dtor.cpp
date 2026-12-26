// src: guess - ~CDACNetwork_Server (server.dll:0x2a8b00, 600 B);
//      calls PurgeConnections (0x2ad0b0), deletes CDACReplayFileWriter at +0x160,
//      then destroys all members from +0x130 down to +0x00.
#include <stddef.h>
#include <stdint.h>
#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlvector.h"
#include "source2/tier1/utlhashtable.h"
#include "dac_gcmessages_server.pb.h"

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

class CDACNetworkConnection;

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

    // src: guess - 8-byte 4-aligned value giving 28-byte RBTree node at 0x2d8d20
    struct ChannelRoute_t {
        uint32_t m_unRouteId;
        uint32_t m_unFlags;
    };

    ~CDACNetwork_Server();
    void PurgeConnections(); // src: guess - server.dll:0x2ad0b0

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
static_assert(offsetof(CDACNetwork_Server, m_msgDisconnections) == 0xa0, "m_msgDisconnections offset");
static_assert(offsetof(CDACNetwork_Server, m_pReplayWriter) == 0x160, "m_pReplayWriter offset");

template <>
CUtlRBTree<
    CUtlMap<EDACGameMessages, CDACNetwork_Server::MsgStats_t, int>::Node_t,
    int,
    CUtlMap<EDACGameMessages, CDACNetwork_Server::MsgStats_t, int>::CKeyLess>::~CUtlRBTree();

template <>
CUtlRBTree<
    CUtlMap<uint32_t, uint64_t, int>::Node_t,
    int,
    CUtlMap<uint32_t, uint64_t, int>::CKeyLess>::~CUtlRBTree();

template <>
CUtlRBTree<
    CUtlMap<uint32_t, CDACNetwork_Server::ChannelRoute_t, int>::Node_t,
    int,
    CUtlMap<uint32_t, CDACNetwork_Server::ChannelRoute_t, int>::CKeyLess>::~CUtlRBTree();

CDACNetwork_Server::~CDACNetwork_Server()
{
    PurgeConnections();

    delete m_pReplayWriter;
    m_pReplayWriter = nullptr;
}
