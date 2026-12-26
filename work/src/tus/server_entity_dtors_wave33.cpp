// src: server.dll Multi-Container Destructors Wave 33 (canonical 14.29.30148):
//      0x286f50 CDACItemDefinition::~CDACItemDefinition (501 B)
//      0x72ef70 CSceneFileResourceData::~CSceneFileResourceData (616 B)
//      0x40f660 CWorldGameSystem::Clear (566 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"

void operator delete(void* ptr, size_t size) noexcept; // src: server.dll:0xb7f090

// ============================================================================
// Common CUtlString wrapper matching Source 2 server.dll:0xbdd1b0
// ============================================================================
class CWave33UtlString {
public:
    void Purge(); // src: server.dll:0xbdd1b0
    ~CWave33UtlString() {
        if (m_pString) {
            Purge();
        }
    }

    char* m_pString;
};
static_assert(sizeof(CWave33UtlString) == 8, "CWave33UtlString");

// ============================================================================
// 1. server.dll:0x286f50 (501 B) — CDACItemDefinition::~CDACItemDefinition
// ============================================================================
class CItemDefKeyValues {
public:
    ~CItemDefKeyValues();              // src: server.dll:0xbdfac0
    static void operator delete(void* ptr); // src: server.dll:0xbdfb80
};

class CEconItemDefinition {
public:
    virtual ~CEconItemDefinition(); // src: server.dll:0x9a5840
    uint64_t m_aBaseFields[(0x1a8 - 8) / 8];
};
static_assert(sizeof(CEconItemDefinition) == 0x1a8, "CEconItemDefinition");

class CDACItemDefinition : public CEconItemDefinition {
public:
    virtual ~CDACItemDefinition();

    CUtlVector<CWave33UtlString> m_vecTags;     // +0x1a8..+0x1bf
    uint64_t m_aItemMid1[3];                    // +0x1c0..+0x1d7
    CWave33UtlString m_strModelPath;            // +0x1d8
    CWave33UtlString m_strIconPath;             // +0x1e0
    uint64_t m_aItemMid2[2];                    // +0x1e8..+0x1f7
    CWave33UtlString m_strParticlePath;         // +0x1f8
    CWave33UtlString m_strSoundName;            // +0x200
    CWave33UtlString m_strTooltip;              // +0x208
    CItemDefKeyValues* m_pKeyValues;            // +0x210
    uint64_t m_aItemMid3[2];                    // +0x218..+0x227
    CUtlVector<CWave33UtlString> m_vecAliases;  // +0x228..+0x23f

    uint8_t m_aUnnamedTail[0x250 - 0x240]; // +0x240; src: size passed to operator delete at client.dll:0x6a7760
};
static_assert(offsetof(CDACItemDefinition, m_vecTags) == 0x1a8, "m_vecTags");
static_assert(offsetof(CDACItemDefinition, m_strModelPath) == 0x1d8, "m_strModelPath");
static_assert(offsetof(CDACItemDefinition, m_strParticlePath) == 0x1f8, "m_strParticlePath");
static_assert(offsetof(CDACItemDefinition, m_pKeyValues) == 0x210, "m_pKeyValues");
static_assert(offsetof(CDACItemDefinition, m_vecAliases) == 0x228, "m_vecAliases");

CDACItemDefinition::~CDACItemDefinition() {
    delete m_pKeyValues;
}

// ============================================================================
// 2. server.dll:0x72ef70 (616 B) — CSceneFileResourceData::~CSceneFileResourceData
// ============================================================================
class ISceneQueueCallback {
public:
    virtual void Slot0();
    virtual void Release(); // +0x08
};

struct SceneQueueNode_t {
    uint64_t m_ullLink;
    ISceneQueueCallback* m_pCallback; // +0x08
};

class CSceneQueuePool {
public:
    void FreeNode(SceneQueueNode_t* pNode); // src: server.dll:0x781b30
    uint64_t m_aPoolFields[3];
};
static_assert(sizeof(CSceneQueuePool) == 0x18, "CSceneQueuePool");

class CSceneCallbackQueue {
public:
    void BeginDrain(void* const& pOut); // src: server.dll:0x76b690
    SceneQueueNode_t* PopNext();        // src: server.dll:0x76b830
    void EndDrain();                    // src: server.dll:0x76b420

    ISceneQueueCallback* PopCallback() {
        SceneQueueNode_t* pNode = PopNext();
        if (!pNode) {
            return nullptr;
        }
        ISceneQueueCallback* pCb = pNode->m_pCallback;
        m_Pool.FreeNode(pNode);
        return pCb;
    }

    ~CSceneCallbackQueue() {
        BeginDrain(static_cast<void*>(nullptr));
        while (ISceneQueueCallback* pCb = PopCallback()) {
            pCb->Release();
        }
        m_bDraining = false;
        EndDrain();
    }

    uint64_t m_aQueuePrefix[6];  // +0x00..+0x2f
    CSceneQueuePool m_Pool;      // +0x30..+0x47
    uint8_t m_aQueueFlags[3];    // +0x48..+0x4a
    bool m_bDraining;            // +0x4b (+0xeb in owner)
    uint32_t m_nQueueTail;       // +0x4c..+0x4f
    uint64_t m_aQueuePost[3];    // +0x50..+0x67
};
static_assert(sizeof(CSceneCallbackQueue) == 0x68, "CSceneCallbackQueue");
static_assert(offsetof(CSceneCallbackQueue, m_Pool) == 0x30, "m_Pool");
static_assert(offsetof(CSceneCallbackQueue, m_bDraining) == 0x4b, "m_bDraining");

class CSceneSubObj58 {
public:
    ~CSceneSubObj58(); // src: server.dll:0xbf8740
    uint64_t m_aObjFields[11];
};
static_assert(sizeof(CSceneSubObj58) == 0x58, "CSceneSubObj58");

class CSceneSubHolder88 {
public:
    ~CSceneSubHolder88() {
        if (m_pObj) {
            delete m_pObj;
        }
        m_pObj = nullptr;
        m_nCount = 0;
    }

    CSceneSubObj58* m_pObj;
    int32_t m_nCount;
    uint32_t m_nFlags;
    uint64_t m_nReserved;
};
static_assert(sizeof(CSceneSubHolder88) == 0x18, "CSceneSubHolder88");

struct SceneEntry50_t {
    CWave33UtlString m_strName;
    uint64_t m_aEntryData[9];
};
static_assert(sizeof(SceneEntry50_t) == 0x50, "SceneEntry50_t");

class CSceneSub138 {
public:
    ~CSceneSub138(); // src: server.dll:0xbed1b0
    uint64_t m_aSubFields[2];
};
static_assert(sizeof(CSceneSub138) == 0x10, "CSceneSub138");

class CSceneFileResourceData {
public:
    uint64_t m_nHeaderId;                       // +0x000
    CUtlVector<uint64_t> m_vecIds;              // +0x008..+0x01f
    uint64_t m_nSlot20;                         // +0x020
    CWave33UtlString m_strKey0;                 // +0x028
    CWave33UtlString m_strKey1;                 // +0x030
    CWave33UtlString m_strKey2;                 // +0x038
    CWave33UtlString m_strKey3;                 // +0x040
    CWave33UtlString m_strKey4;                 // +0x048
    CWave33UtlString m_strKey5;                 // +0x050
    uint64_t m_nSlot58;                         // +0x058
    CWave33UtlString m_strKey6;                 // +0x060
    uint64_t m_nSlot68;                         // +0x068
    CWave33UtlString m_strKey7;                 // +0x070
    uint64_t m_aMid78[2];                       // +0x078..+0x087
    CSceneSubHolder88 m_Holder88;               // +0x088..+0x09f
    CSceneCallbackQueue m_Queue;                // +0x0a0..+0x107
    CWave33UtlString m_strContext;              // +0x108
    CUtlVector<SceneEntry50_t> m_vecEntries;    // +0x110..+0x127
    uint64_t m_aMid128[2];                      // +0x128..+0x137
    CSceneSub138 m_Sub138;                      // +0x138..+0x147
    CWave33UtlString m_strFinalTag;             // +0x148

    ~CSceneFileResourceData();
};
static_assert(offsetof(CSceneFileResourceData, m_vecIds) == 0x008, "m_vecIds");
static_assert(offsetof(CSceneFileResourceData, m_strKey0) == 0x028, "m_strKey0");
static_assert(offsetof(CSceneFileResourceData, m_strKey7) == 0x070, "m_strKey7");
static_assert(offsetof(CSceneFileResourceData, m_Holder88) == 0x088, "m_Holder88");
static_assert(offsetof(CSceneFileResourceData, m_Queue) == 0x0a0, "m_Queue");
static_assert(offsetof(CSceneFileResourceData, m_strContext) == 0x108, "m_strContext");
static_assert(offsetof(CSceneFileResourceData, m_vecEntries) == 0x110, "m_vecEntries");
static_assert(offsetof(CSceneFileResourceData, m_Sub138) == 0x138, "m_Sub138");
static_assert(offsetof(CSceneFileResourceData, m_strFinalTag) == 0x148, "m_strFinalTag");

CSceneFileResourceData::~CSceneFileResourceData() {}

// ============================================================================
// 3. server.dll:0x40f660 (566 B) — CWorldGameSystem::Clear
// ============================================================================
struct WorldObj2C_t {
    ~WorldObj2C_t() {}
    uint32_t m_aFields[6];
    int32_t m_nRefCount; // +0x18
    uint32_t m_aWorldBounds[4];
};
static_assert(sizeof(WorldObj2C_t) == 0x2c, "WorldObj2C_t");
static_assert(offsetof(WorldObj2C_t, m_nRefCount) == 0x18, "m_nRefCount");

struct WorldObj24_t {
    ~WorldObj24_t() {}
    uint32_t m_aFields[9];
};
static_assert(sizeof(WorldObj24_t) == 0x24, "WorldObj24_t");

#pragma pack(push, 4)
template <typename ValT>
struct WorldHashEntry20_t {
    int32_t m_nHash;  // +0x00
    uint64_t m_nKey;  // +0x04
    ValT m_pValue;    // +0x0c
};
#pragma pack(pop)
static_assert(sizeof(WorldHashEntry20_t<WorldObj2C_t*>) == 0x14, "WorldHashEntry20_t");

template <typename ValT>
class CWorldHashtable20 {
public:
    typedef uint32_t UtlHashHandle_t;
    static const UtlHashHandle_t InvalidHandle() { return ~0u; }

    UtlHashHandle_t FirstHandle() const {
        return NextHandle(InvalidHandle());
    }

    UtlHashHandle_t NextHandle(UtlHashHandle_t h) const {
        int nAlloc = m_Memory.NumAllocated();
        const WorldHashEntry20_t<ValT>* pEntries = m_Memory.Base();
        for (int i = static_cast<int>(h) + 1; i < nAlloc; ++i) {
            if (pEntries[i].m_nHash >= 0) {
                return static_cast<UtlHashHandle_t>(i);
            }
        }
        return InvalidHandle();
    }

    ValT& Element(UtlHashHandle_t h) {
        return m_Memory.Base()[static_cast<int32_t>(h)].m_pValue;
    }

    void RemoveAll() {
        if (m_nElements != 0) {
            int nRemaining = m_nElements;
            WorldHashEntry20_t<ValT>* pEntries = m_Memory.Base();
            for (int i = m_Memory.NumAllocated() - 1; i >= 0; --i) {
                if (pEntries[i].m_nHash >= 0) {
                    pEntries[i].m_nHash = static_cast<int32_t>(0x80000000);
                    if (--nRemaining == 0) {
                        break;
                    }
                }
            }
            m_nElements = 0;
        }
    }

    void Purge() {
        RemoveAll();
        m_Memory.Purge();
    }

    CUtlMemory<WorldHashEntry20_t<ValT>> m_Memory; // +0x00..+0x0f
    int32_t m_nElements;                           // +0x10
    uint32_t m_nMinSize;                           // +0x14
    uint64_t m_bSizeLocked;                        // +0x18
};
static_assert(sizeof(CWorldHashtable20<WorldObj2C_t*>) == 0x20, "CWorldHashtable20");

class CWorldGameSystem {
public:
    void Clear();

    uint64_t m_aWorldContext[3];                    // +0x00..+0x17
    CWorldHashtable20<WorldObj2C_t*> m_htWorlds;    // +0x18..+0x37
    CWorldHashtable20<WorldObj24_t*> m_htInstances; // +0x38..+0x57
};
static_assert(offsetof(CWorldGameSystem, m_htWorlds) == 0x18, "m_htWorlds");
static_assert(offsetof(CWorldGameSystem, m_htInstances) == 0x38, "m_htInstances");

void CWorldGameSystem::Clear() {
    for (uint32_t h = m_htWorlds.FirstHandle(); h != m_htWorlds.InvalidHandle(); h = m_htWorlds.NextHandle(h)) {
        if (--m_htWorlds.Element(h)->m_nRefCount <= 0) {
            delete m_htWorlds.Element(h);
        }
    }
    m_htWorlds.Purge();
    for (uint32_t h = m_htInstances.FirstHandle(); h != m_htInstances.InvalidHandle(); h = m_htInstances.NextHandle(h)) {
        delete m_htInstances.Element(h);
    }
    m_htInstances.Purge();
}
