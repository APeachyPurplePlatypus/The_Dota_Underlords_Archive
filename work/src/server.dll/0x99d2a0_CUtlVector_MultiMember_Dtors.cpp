// src: RTTI|schema — Source 2 server.dll / client.dll multi-member CUtlVector/CUtlHashtable scalar deleting dtors
//      `CEconTool_SocketChisel` (server:0x99d2a0, client:0x8deb30, 244 B),
//      `CCommentarySystem` (server:0x80ccf0, 244 B),
//      `CSceneManager` (server:0x9636d0, 244 B),
//      `CWorldGameSystem` (server:0x40e950, client:0x2cdd70, 278 B)
// Compiled with: `./work/toolchain/compile.sh --profile valve --toolset 14.29.30037 --out <obj> <src> -- /Ob3 /d2inlS400`

#include <stddef.h>
#include <stdint.h>
#include <new>

class IMemAlloc {
public:
    virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void* Realloc_Debug(void* pMem, size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void Free_Debug(void* pMem, const char* pFileName, int nLine) = 0;
    virtual void Free(void* pMem) = 0;
};

extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;

class Vector {
public:
    float x;
    float y;
    float z;
};

template <typename T, typename I = int32_t>
class CUtlMemory {
public:
    T* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;

    void Purge() {
        if ((m_nGrowSize & 0xC0000000u) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CUtlMemory() {
        Purge();
    }
};
static_assert(sizeof(CUtlMemory<int32_t>) == 0x10, "CUtlMemory size");

template <typename T, typename A = CUtlMemory<T>>
class CUtlVector {
public:
    int32_t m_Size;
    A m_Memory;

    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }

    ~CUtlVector() {
        Purge();
    }
};
static_assert(sizeof(CUtlVector<int32_t>) == 0x18, "CUtlVector size");

template <typename EntryT>
class CUtlHashtable {
public:
    CUtlMemory<EntryT> m_table;
    int32_t m_nUsed;
    int32_t m_nMinSize;

    void RemoveAll() {
        int nUsed = m_nUsed;
        if (nUsed != 0) {
            EntryT* pMem = m_table.m_pMemory;
            for (int i = m_table.m_nAllocationCount - 1; i >= 0; --i) {
                if (pMem[i].m_iFlags >= 0) {
                    pMem[i].m_iFlags = static_cast<int32_t>(0x80000000u);
                    if (--nUsed == 0) break;
                }
            }
            m_nUsed = 0;
        }
    }

    ~CUtlHashtable() {
        RemoveAll();
    }
};

struct UtlHashEntry20 {
    int32_t m_iFlags;
    uint32_t m_nKey;
    uint32_t m_nValA;
    uint32_t m_nValB;
    uint32_t m_nValC;
};
static_assert(sizeof(UtlHashEntry20) == 0x14, "UtlHashEntry20");

class IEconTool {
public:
    virtual ~IEconTool() {}
    const char* m_pszTypeName;
    const char* m_pszUseString;
    const char* m_pszUsageRestriction;
    uint64_t m_unCapabilities;
    CUtlVector<int32_t> m_vecUsageRestrictions;
    uint64_t m_nToolFlags;
};
static_assert(offsetof(IEconTool, m_vecUsageRestrictions) == 0x28, "IEconTool::m_vecUsageRestrictions");
static_assert(sizeof(IEconTool) == 0x48, "IEconTool");

class IGameSystem {
public:
    virtual ~IGameSystem() {}
};

// Reconstructed from CBaseGameSystem in work/include/source2/entity_common.h (+0x08..+0x18)
class CBaseGameSystem : public IGameSystem {
public:
    void* m_pOwner;
    void* m_pState;
};
static_assert(sizeof(CBaseGameSystem) == 0x18, "CBaseGameSystem");

// 244 B CEconTool_SocketChisel (server.dll:0x99d2a0, client.dll:0x8deb30)
class CEconTool_SocketChisel : public IEconTool {
public:
    CUtlVector<int32_t> m_vecAllowedSockets;
};
static_assert(offsetof(CEconTool_SocketChisel, m_vecAllowedSockets) == 0x48, "CEconTool_SocketChisel");
static_assert(sizeof(CEconTool_SocketChisel) == 0x60, "CEconTool_SocketChisel");

// 244 B CCommentarySystem (server.dll:0x80ccf0, schema-verified)
class CCommentarySystem : public IGameSystem {
public:
    uint64_t m_pSystemOwner;
    uint32_t m_nSystemFlags;
    uint32_t m_afPlayersLastButtons;
    int32_t m_iCommentaryNodeCount;
    uint32_t m_bCommentaryConvarsChanging;
    int32_t m_iClearPressedButtons;
    uint32_t m_bCommentaryEnabledMidGame;
    float m_flNextTeleportTime;
    int32_t m_iTeleportStage;
    bool m_bCheatState;
    bool m_bIsFirstSpawnGroupToLoad;
    uint16_t m_nLoadStateFlags;
    uint32_t m_nModStateFlags;
    void* m_pkvSavedModifications;
    CUtlVector<uint64_t> m_vecSavedModEntries;
    CUtlVector<uint32_t> m_hSpawnedEntities;
    uint32_t m_hCurrentNode;
    uint32_t m_hActiveCommentaryNode;
    uint64_t m_hLastCommentaryNode;
};
static_assert(offsetof(CCommentarySystem, m_vecSavedModEntries) == 0x40, "CCommentarySystem::m_vecSavedModEntries");
static_assert(offsetof(CCommentarySystem, m_hSpawnedEntities) == 0x58, "CCommentarySystem::m_hSpawnedEntities");
static_assert(sizeof(CCommentarySystem) == 0x80, "CCommentarySystem");

// 244 B CSceneManager (server.dll:0x9636d0)
class CSceneManager : public CBaseGameSystem {
public:
    CUtlVector<uint64_t> m_vecPendingScenes;
    CUtlVector<uint64_t> m_vecActiveScenes;
};
static_assert(offsetof(CSceneManager, m_vecPendingScenes) == 0x18, "CSceneManager::m_vecPendingScenes");
static_assert(offsetof(CSceneManager, m_vecActiveScenes) == 0x30, "CSceneManager::m_vecActiveScenes");
static_assert(sizeof(CSceneManager) == 0x48, "CSceneManager");

// 278 B CWorldGameSystem (server.dll:0x40e950, client.dll:0x2cdd70)
// Tail fields verified from CWorldGameSystem factory ctor (server.dll:0x40f940)
class CWorldGameSystem : public CBaseGameSystem {
public:
    CUtlHashtable<UtlHashEntry20> m_WorldTableA;
    bool m_bTableAInitialized;
    CUtlHashtable<UtlHashEntry20> m_WorldTableB;
    bool m_bTableBInitialized;
    uint32_t m_nWorldGroupToken;
    Vector m_vecWorldMins;
    Vector m_vecWorldMaxs;
    float m_flWorldExtent;
    uint32_t m_nWorldGroupCount;
    uint32_t m_nWorldFlags;
    uint32_t m_nWorldState;
    bool m_bWorldLoaded;
    bool m_bWorldDirty;
};
static_assert(offsetof(CWorldGameSystem, m_WorldTableA) == 0x18, "CWorldGameSystem::m_WorldTableA");
static_assert(offsetof(CWorldGameSystem, m_WorldTableB) == 0x38, "CWorldGameSystem::m_WorldTableB");
static_assert(offsetof(CWorldGameSystem, m_vecWorldMins) == 0x58, "CWorldGameSystem::m_vecWorldMins");
static_assert(offsetof(CWorldGameSystem, m_vecWorldMaxs) == 0x64, "CWorldGameSystem::m_vecWorldMaxs");
static_assert(sizeof(CWorldGameSystem) == 0x88, "CWorldGameSystem");

void* InstantiateMultiMemberObject(int nSelect, void* pBuf) {
    switch (nSelect) {
        case 0: return ::new (pBuf) CEconTool_SocketChisel;
        case 1: return ::new (pBuf) CCommentarySystem;
        case 2: return ::new (pBuf) CSceneManager;
        case 3: return ::new (pBuf) CWorldGameSystem;
    }
    return nullptr;
}
