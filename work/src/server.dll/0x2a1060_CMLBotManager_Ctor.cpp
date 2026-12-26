// src: RTTI (`.?AVCMLBotManager@@`, vtable server.dll:0xdbaa00), str ("StartTensorflowServer: Failed to load model '%s', aborting startup",
//      "autorun_bot_game_ml_model", "autorun_bot_game_ml_model_previous"), sibling dtor 0x2a13a0_CMLBotManager_Dtor.cpp.
// Reconstructed constructor CMLBotManager::CMLBotManager (server.dll:0x2a1060, 761 B).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/server_entities.h"
#include "source2/tier1/utlhashmaplarge.h"
#include "source2/tier1/utlvector.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...);

// src: str "autorun_bot_game_ml_model" / "autorun_bot_game_ml_model_previous" (server.dll:0x1274090 / 0x1274120)
extern ConVar autorun_bot_game_ml_model;
extern ConVar autorun_bot_game_ml_model_previous;

// src: guess - server.dll:0xa6d1a0, loads a Tensorflow model from path
class CTensorflowSession;
CTensorflowSession* LoadTensorflowModel(const char* pszModelPath);

// src: guess - CBitVec layout matching server.dll:0x2a10b5..0x2a10cc (m_pInt at +0x08, unconditional ClearAll memset)
class CMLHashMapBitVec {
public:
    void ClearAll() {
        memset(m_pInt, 0, static_cast<size_t>(m_numInts) * sizeof(uint32_t));
    }
    CMLHashMapBitVec() {
        memset(this, 0, sizeof(*this));
        ClearAll();
    }
    int32_t m_numBits;
    int32_t m_numInts;
    uint32_t* m_pInt;
    uint64_t m_nStorage;
};
static_assert(sizeof(CMLHashMapBitVec) == 0x18, "CMLHashMapBitVec size");

// src: guess - CUtlHashMapLarge-compatible layout matching server.dll:0x2a1060 and 0x2a13a0
template <typename K, typename T>
class CMLHashMap {
public:
    typedef int IndexType_t;
    enum { kInvalidIndex = -1 };
    struct HashBucket_t { IndexType_t m_iNode; };
    struct Node_t { K m_key; T m_elem; IndexType_t m_iNextNode; };

    CMLHashMap() {
        m_cElements = 0;
        m_nMaxElement = 0;
        m_nMinRehashedBucket = kInvalidIndex;
        m_nMaxRehashedBucket = kInvalidIndex;
        m_iNodeFreeListHead = kInvalidIndex;
    }

    CUtlVector<HashBucket_t> m_vecHashBuckets;
    CMLHashMapBitVec m_bitsMigratedBuckets;
    CUtlMemory<Node_t> m_memNodes;
    IndexType_t m_iNodeFreeListHead;
    IndexType_t m_cElements;
    IndexType_t m_nMaxElement;
    IndexType_t m_nMinRehashedBucket;
    IndexType_t m_nMaxRehashedBucket;
};
static_assert(sizeof(CMLHashMap<int32_t, int32_t>) == 0x58, "CMLHashMap size");

class CMLBotManager {
public:
    CMLBotManager();
    virtual ~CMLBotManager();

    bool m_bStarted;                           // +0x08
    CUtlVector<uint64_t> m_vecGames;           // +0x10
    CUtlVector<uint64_t> m_vecPendingRequests; // +0x28
    CUtlVector<uint64_t> m_vecActiveSessions;  // +0x40
    CMLHashMap<int32_t, int32_t> m_mapSessions;// +0x58
    CUtlVector<uint64_t> m_vecResults;         // +0xb0
    void* m_pLogFile;                          // +0xc8
    CTensorflowSession* m_pModel;              // +0xd0
    CTensorflowSession* m_pPrevModel;          // +0xd8
    uint64_t m_ullRequestCounter;              // +0xe0
    uint64_t m_ullResponseCounter;             // +0xe8
    int32_t m_nActiveCount;                    // +0xf0
    CMLHashMap<int32_t, int32_t> m_mapPending; // +0xf8
    CMLHashMap<int32_t, int32_t> m_mapHistory; // +0x150
};
static_assert(sizeof(CMLBotManager) == 0x1a8, "CMLBotManager size");
static_assert(offsetof(CMLBotManager, m_pLogFile) == 0xc8, "m_pLogFile offset");
static_assert(offsetof(CMLBotManager, m_mapPending) == 0xf8, "m_mapPending offset");
static_assert(offsetof(CMLBotManager, m_mapHistory) == 0x150, "m_mapHistory offset");

CMLBotManager::CMLBotManager()
    : m_bStarted(false),
      m_pLogFile(nullptr),
      m_pModel(nullptr),
      m_pPrevModel(nullptr),
      m_ullRequestCounter(0),
      m_ullResponseCounter(0),
      m_nActiveCount(0) {

    if (static_cast<int>(strlen(autorun_bot_game_ml_model.GetString())) > 0) {
        m_pModel = LoadTensorflowModel(autorun_bot_game_ml_model.GetString());
        if (!m_pModel) {
            Msg("StartTensorflowServer: Failed to load model '%s', aborting startup",
                autorun_bot_game_ml_model.GetString());
        }
    }

    if (static_cast<int>(strlen(autorun_bot_game_ml_model_previous.GetString())) > 0) {
        m_pPrevModel = LoadTensorflowModel(autorun_bot_game_ml_model_previous.GetString());
        if (!m_pPrevModel) {
            Msg("StartTensorflowServer: Failed to load previous model '%s', aborting startup",
                autorun_bot_game_ml_model_previous.GetString());
        }
    }

    m_bStarted = false;
}
