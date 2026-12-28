#pragma once
// src: RTTI (.?AVCNavObstructionManager@@, .?AVCNavObstacleBlockMgr@@ in server.dll); constructor server.dll:0xa19f90 (all sizes and
//      start values), destructor 0xa1a4e0 (which tables and lists are freed), reset functions 0xa1b380, 0xa1af50, 0xa1b0e0, 0xa1b460.
// guess: every class and member name without a string or RTTI source. The names of the split and generate-at-run-time classes come
//        from the console variables nav_obstacle_use_split2 and nav_obstacle_genrt that select them.

#include <stddef.h>
#include <stdint.h>

#include "interfaces/ithreadpool.h"
#include "server_entities.h"
#include "server_nav_obstacle_block_mgr.h"
#include "server_nav_obstacle_region.h"
#include "tier1/utlhashtable.h"
#include "tier1/utlrbtree.h"
#include "tier1/utlvector.h"

class CJob;
class CNavArea; // navlib_volumes.h
class ConVar;

extern ConVar nav_obstacle_genrt;      // src: str; server.dll:0x1294c40
extern ConVar nav_obstacle_use_split2; // src: str; server.dll:0x1294cd0

// 64-bit obstacle ID hash table passing uint64_t keys by value with public SDK HashInt64 (tier1/generichash.h).
// src: server.dll:0xa1b850 (UnregisterObstacle), 0x4158c0 (DoRemove); guess: type name.
template <class V>
struct NavObstacleIdMap_t : CUtlHashtable<uint64_t, V> {
    static uint32_t HashKey(uint64_t h) {
        h = (~h) + (h << 21);
        h = h ^ (h >> 24);
        h = (h + (h << 3)) + (h << 8);
        h = h ^ (h >> 14);
        h = (h + (h << 2)) + (h << 4);
        h = h ^ (h >> 28);
        h = h + (h << 31);
        return static_cast<uint32_t>(h);
    }

    int DoRemove(uint64_t nKey, uint32_t nHash); // src: server.dll:0x4158c0
    int Find(uint64_t nKey) const { return this->LookupKey(nKey, HashKey(nKey)); }
    void Remove(uint64_t nKey) { DoRemove(nKey, HashKey(nKey)); }
    void RemoveAt(int i) { DoRemove(this->m_table[i].m_KV.m_Key, this->m_table[i].m_nFlagsAndHash & 0x3FFFFFFFu); }
};

// Obstacles of type 1: only marks the cells they cover.
class CNavMeshCellTables {
public:
    CNavMeshCellTables() : m_nUnknown58(-1) {}
    ~CNavMeshCellTables(); // server.dll:0xa1b9d0 (317 B)

    void AddObstacle(INavObstacle* pObstacle); // server.dll:0xa1c390 (336 B)
    void RemoveObstacle(INavObstacle* pObstacle) {
        m_htObstacles.Remove(pObstacle->GetNavObstacleEntIndex());
        m_htWaitingObstacles.Remove(pObstacle->GetNavObstacleEntIndex());
    }
    void Refresh(); // server.dll:0xa1afd0 (269 B)
    void Clear();   // server.dll:0xa1b180 (510 B)
    void ClearCells() {
        m_vecCostAreas.RemoveAll();
        m_htObstacles.RemoveAll();
    }

    void RaiseAreaCost(CNavArea* pArea, float flCost); // server.dll:0xa1c050 (431 B)
    void RecomputeAreaCost(CNavArea* pArea);           // server.dll:0xa1c4e0; guess: name

    typedef NavObstacleIdMap_t<INavObstacle*> ObstacleTable_t;

    CUtlVector<CNavArea*> m_vecCostAreas; // +0x00: the areas whose avoidance height is not zero
    ObstacleTable_t m_htObstacles;        // +0x18
    ObstacleTable_t m_htWaitingObstacles; // +0x38: taken out by Clear until the next Refresh
    int m_nUnknown58;                     // +0x58
};
static_assert(sizeof(CNavMeshCellTables) == 0x60, "CNavMeshCellTables size");

// Lists and the worker thread of the run-time generator.
class CNavMeshNodeTables {
public:
    enum { WORKER_THREADS = 1, WORKER_STACK_SIZE = 0x80000 };

    CNavMeshNodeTables() : m_pThreadPool(nullptr), m_pJob(nullptr), m_pUnknown40(nullptr) {
        m_pThreadPool = CreateNewThreadPool();
        ThreadPoolStartParams_t startParams;
        startParams.nThreads = WORKER_THREADS;
        startParams.nStackSize = WORKER_STACK_SIZE;
        startParams.fDistribute = TRS_NONE;
        m_pThreadPool->Start(startParams);
    }
    ~CNavMeshNodeTables(); // server.dll:0xa04b10 (302 B)

    CUtlVector<uint64_t> m_vecNodes;                  // +0x00
    CUtlVector<uint64_t> m_vecLinks;                  // +0x18
    IThreadPool* m_pThreadPool;                       // +0x30
    CJob* m_pJob;                                     // +0x38: released by server.dll:0xa41040
    void* m_pUnknown40;                               // +0x40
    CUtlHashtable<uint64_t, uint64_t> m_htNodeLookup; // +0x48
};
static_assert(sizeof(CNavMeshNodeTables) == 0x68, "CNavMeshNodeTables size");

// Obstacles of type 3 when nav_obstacle_genrt is set.
class CNavObstacleGenRt {
public:
    struct Unknown30_t {
        int32_t m_nTileX;     // +0x00; guess: name
        int32_t m_nTileY;     // +0x04; guess: name
        float m_flZ;          // +0x08; guess: name
        bool m_bFlag0C;       // +0x0c; guess: name
        bool m_bFlag0D;       // +0x0d; guess: name
        int32_t m_nRefCount;  // +0x10; guess: name
        int32_t m_nUnknown14; // +0x14; guess: name
    };
    struct Unknown50_t {
        int32_t m_nCount;     // +0x00; guess: name
        uint64_t m_aTiles[4]; // +0x08; guess: name

        uint64_t* begin() { return m_aTiles; }
        uint64_t* end() { return m_aTiles + m_nCount; }
    };

    CNavObstacleGenRt() : m_nState(0), m_pTables(new CNavMeshNodeTables) {}
    ~CNavObstacleGenRt() { delete m_pTables; }

    void AddObstacle(INavObstacle* pObstacle);    // server.dll:0xa20450 (1,545 B)
    void RemoveObstacle(INavObstacle* pObstacle); // server.dll:0xa20bf0 (538 B)
    void DebugDraw();                             // server.dll:0xa20160; guess: name

    int m_nState;                                     // +0x00
    int m_nUnknown04[9];                              // +0x04: not written by the constructor
    CNavMeshNodeTables* m_pTables;                    // +0x28
    NavObstacleIdMap_t<Unknown30_t> m_htUnknown30;    // +0x30
    NavObstacleIdMap_t<Unknown50_t> m_htUnknown50;    // +0x50
};
static_assert(sizeof(CUtlHashtable<uint64_t, CNavObstacleGenRt::Unknown30_t>::Entry_t) == 0x24, "entry size, server.dll:0xa1a6a5");
static_assert(sizeof(CUtlHashtable<uint64_t, CNavObstacleGenRt::Unknown50_t>::Entry_t) == 0x34, "entry size, server.dll:0xa1a63f");
static_assert(sizeof(CNavObstacleGenRt) == 0x70, "CNavObstacleGenRt size");

struct NavObstructionLists_t {
    NavObstructionLists_t() {}
    ~NavObstructionLists_t(); // server.dll:0x3de7f0, shared with other equal destructors

    CUtlVector<uint64_t> m_vecUnknown00; // +0x00
    CUtlVector<uint64_t> m_vecUnknown18; // +0x18
};

// src: server.dll:0xa1c910, 0xa1ca70, 0xa1ccb0, 0xa1ed6f; guess: struct and member names.
struct NavRegionNode_t {
    int32_t m_nAreaIndex;                     // +0x00
    NavRegionNode_t* m_pParent;               // +0x08
    CNavObstacleRegion* m_pRegion;            // +0x10
    NavRegionNode_t* m_apChildren[10];        // +0x18..+0x68
    CNavObstacleRegion* m_apSharedRegions[2]; // +0x68..+0x78
};
static_assert(sizeof(NavRegionNode_t) == 0x78, "NavRegionNode_t size");

struct NavRegionRoot_t {
    NavRegionNode_t* m_pRoot; // +0x00
    bool m_bDirty;            // +0x08
};
static_assert(sizeof(NavRegionRoot_t) == 0x10, "NavRegionRoot_t size");

struct NavRegionTree_t {
    void CollectRegions(NavRegionNode_t* pNode, CUtlVector<CNavObstacleRegion*>* pOut); // server.dll:0xa1ccb0 (497 B); guess: name

    CUtlVector<NavRegionRoot_t> m_vecRoots; // +0x00 (CNavMeshRegionIndex+0x58)
    CUtlVector<uint64_t> m_vecUnknown18;    // +0x18 (CNavMeshRegionIndex+0x70)
    NavObstructionLists_t m_lists;          // +0x30 (CNavMeshRegionIndex+0x88)
};
static_assert(sizeof(NavRegionTree_t) == 0x60, "NavRegionTree_t size");

// Obstacles of type 4, and of type 3 without the two console variables.
class CNavMeshRegionIndex {
public:
    enum { OBSTACLE_REGION = 4 }; // CNavObstructionManager::ObstacleType_t

    CNavMeshRegionIndex() {}
    ~CNavMeshRegionIndex(); // server.dll:0xa1ceb0 (519 B)

    void AddObstacle(INavObstacle* pObstacle);                     // server.dll:0xa1da80 (380 B)
    void RemoveObstacle(INavObstacle* pObstacle, bool bForget);    // server.dll:0xa1d510 (520 B)
    void Clear();                                                  // server.dll:0xa1d0c0 (649 B)
    void AddAllObstacles() {
        for (INavObstacle* pObstacle : m_vecObstacles) {
            if (pObstacle)
                AddObstacle(pObstacle);
        }
    }

    // One region per hull of the mesh, except for obstacles that are a region of their own.
    static uint64_t HullRegionId(uint64_t nObstacleId, int nHull) { return nObstacleId | static_cast<int64_t>(nHull + 1) << 52; }
    CNavObstacleRegion** FindRegion(uint64_t nRegionId);
    void SetRegion(INavObstacle* pObstacle, uint64_t nRegionId, const NavObstacleBounds_t& bounds, int nHull, bool bEnabled); // server.dll:0xa1dc00 (610 B)
    void DetachRegion(CNavObstacleRegion* pRegion);                // server.dll:0xa1e870 (807 B)
    void DebugDraw();                                              // server.dll:0xa1fbf0; guess: name

    CUtlOrderedVector<INavObstacle*> m_vecObstacles;        // +0x00
    CUtlHashtable<uint64_t, CNavObstacleRegion*> m_regions; // +0x18
    CUtlHashtable<uint64_t, uint64_t> m_htUnknown38;        // +0x38
    NavRegionTree_t m_regionTree;                           // +0x58
};
static_assert(sizeof(CNavMeshRegionIndex) == 0xb8, "CNavMeshRegionIndex size");

// The same set of pairs, sorted by either half first.
struct NavIdPair_t {
    uint64_t m_nFirst;
    uint64_t m_nSecond;

    static bool LessByFirst(const NavIdPair_t& lhs, const NavIdPair_t& rhs);  // server.dll:0x9e38b0 (26 B)
    static bool LessBySecond(const NavIdPair_t& lhs, const NavIdPair_t& rhs); // server.dll:0x9e38d0 (26 B)
};

struct NavIdPairCost_t {
    uint64_t m_nFirst;
    uint64_t m_nSecond;
    float m_flCost;

    static bool LessByFirst(const NavIdPairCost_t& lhs, const NavIdPairCost_t& rhs);  // server.dll:0x9e3bd0 (41 B)
    static bool LessBySecond(const NavIdPairCost_t& lhs, const NavIdPairCost_t& rhs); // server.dll:0x9e3c00 (48 B)
};

class CNavIdPairIndex {
public:
    typedef bool (*LessFunc_t)(const NavIdPair_t&, const NavIdPair_t&);

    CNavIdPairIndex() {
        m_byFirst.SetLessFunc(NavIdPair_t::LessByFirst);
        m_bySecond.SetLessFunc(NavIdPair_t::LessBySecond);
    }
    void RemoveAll(); // server.dll:0x9e30d0 (253 B)

    CUtlRBTree<NavIdPair_t, unsigned int, LessFunc_t> m_byFirst;  // +0x00
    CUtlRBTree<NavIdPair_t, unsigned int, LessFunc_t> m_bySecond; // +0x30
};

class CNavIdPairCostIndex {
public:
    typedef bool (*LessFunc_t)(const NavIdPairCost_t&, const NavIdPairCost_t&);
    // The constructor writes no compare function for the third tree.
    struct IdLess_t {
        IdLess_t(int = 0) {}
        bool operator()(const uint64_t& lhs, const uint64_t& rhs) const { return lhs < rhs; }
    };

    CNavIdPairCostIndex() {
        m_byFirst.SetLessFunc(NavIdPairCost_t::LessByFirst);
        m_bySecond.SetLessFunc(NavIdPairCost_t::LessBySecond);
    }
    void RemoveAll(); // server.dll:0x9e3c30

    CUtlRBTree<NavIdPairCost_t, unsigned int, LessFunc_t> m_byFirst;  // +0x00
    CUtlRBTree<NavIdPairCost_t, unsigned int, LessFunc_t> m_bySecond; // +0x30
    CUtlRBTree<uint64_t, unsigned int, IdLess_t> m_ids;               // +0x60
};

struct NavObstacleLinks_t {
    void RemoveAll() {
        m_pairs.RemoveAll();
        m_pairCosts.RemoveAll();
    }
    void RemoveByObstacle(uint64_t nObstacleId, CUtlVectorFixedGrowable<uint64_t, 16>* pOutLinks); // server.dll:0x9e51d0; guess: name

    CNavIdPairIndex m_pairs;         // +0x00
    CNavIdPairCostIndex m_pairCosts; // +0x60
};

// Obstacles of type 2.
class CNavObstacleRegistry {
public:
    CNavObstacleRegistry() : m_nUnknown128(~0ull) {}
    ~CNavObstacleRegistry(); // server.dll:0xa21210 (276 B)

    void AddObstacle(INavObstacle* pObstacle);    // server.dll:0xa21330 (339 B)
    void RemoveObstacle(INavObstacle* pObstacle); // server.dll:0xa21490 (379 B)
    void RemoveIgnoredObstacle();                 // server.dll:0xa21610 (492 B); guess: name
    void RebuildActiveObstacles();                // server.dll:0xa22490 (365 B)
    void OnObstacleRemoved(uint64_t nObstacleId); // server.dll:0xa21800; guess: name
    void DebugDraw();                             // server.dll:0xa21cf0; guess: name
    void Reset() {
        m_links.RemoveAll();
        RebuildActiveObstacles();
    }

    CUtlHashtable<uint64_t, INavObstacle*> m_ObstacleMap; // +0x00
    CUtlVector<uint64_t> m_ActiveObstacles;          // +0x20
    NavObstacleLinks_t m_links;                      // +0x38
    uint64_t m_nUnknown128;                          // +0x128
};
static_assert(offsetof(CNavObstacleRegistry, m_links) == 0x38, "CNavObstacleRegistry::m_links");
static_assert(sizeof(CNavObstacleRegistry) == 0x130, "CNavObstacleRegistry size");

// Obstacles of type 3 when nav_obstacle_use_split2 is set.
// src: disasm server.dll:0xa22860 (~CNavObstacleSplit2), 0xa23b70 (Reset), 0xa2bd70 (ClearSplitState).
// guess: helper struct and member names.
struct NavSplit2HullInfo_t {
    float m_flMinRadius; // +0x00
    float m_flMaxRadius; // +0x04
    int32_t m_nCount;    // +0x08
};
static_assert(sizeof(NavSplit2HullInfo_t) == 0x0c, "NavSplit2HullInfo_t size");

struct NavSplit2TreeEntry_t {
    uint64_t m_nKey; // +0x00
    void* m_pValue;  // +0x08
};
static_assert(sizeof(UtlRBTreeNode_t<NavSplit2TreeEntry_t, unsigned int>) == 0x20, "NavSplit2TreeEntry_t node size");

struct NavSplit2AreaLists_t {
    ~NavSplit2AreaLists_t(); // server.dll:0x3de7f0
    void ApplyPending();     // server.dll:0x9e5850

    CUtlVector<void*> m_vecPendingAdd;    // +0x00
    CUtlVector<void*> m_vecPendingRemove; // +0x18
};
static_assert(sizeof(NavSplit2AreaLists_t) == 0x30, "NavSplit2AreaLists_t size");

struct NavSplit2PoolBase_t {
    CUtlVector<void*> m_vecFree;   // +0x00
    CUtlVector<void*> m_vecBlocks; // +0x18
};

struct NavSplit2EdgePool_t : public NavSplit2PoolBase_t {
    ~NavSplit2EdgePool_t(); // server.dll:0xa415f0
};

struct NavSplit2NodePool_t : public NavSplit2PoolBase_t {
    ~NavSplit2NodePool_t(); // server.dll:0xa41430
};

struct NavSplit2CellPool_t : public NavSplit2PoolBase_t {
    ~NavSplit2CellPool_t(); // server.dll:0xa41270
};

struct NavSplit2Obstacle_t {
    INavObstacle* m_pObstacle; // +0x00
};

struct NavSplit2Tree_t : public CUtlRBTree<NavSplit2TreeEntry_t, unsigned int> {
    void InsertKey(uint64_t nKey); // server.dll:0x9e56c0
};
static_assert(sizeof(NavSplit2Tree_t) == 0x30, "NavSplit2Tree_t size");

class CNavObstacleSplit2 {
public:
    CNavObstacleSplit2();  // server.dll:0xa22600
    ~CNavObstacleSplit2(); // server.dll:0xa22860 (921 B)

    void AddObstacle(INavObstacle* pObstacle);    // server.dll:0xa22c00 (770 B)
    void RemoveObstacle(INavObstacle* pObstacle); // server.dll:0xa22f10
    void Reset();                                 // server.dll:0xa23b70 (357 B)
    void RebuildAll();                            // server.dll:0xa257d0
    void RemoveIgnoredObstacle();                 // server.dll:0xa2b180 (495 B); guess: name
    void ClearSplitState();                       // server.dll:0xa2bd70 (1203 B)
    void DebugDraw();                             // server.dll:0xa23da0; guess: name

    CUtlHashtable<uint64_t, NavSplit2Obstacle_t*> m_htObstacles; // +0x000
    CUtlHashtable<uint64_t, uint64_t> m_htActivePolys;    // +0x020
    NavSplit2Tree_t m_treeDirtyObstacles;                 // +0x040
    NavSplit2Tree_t m_treePendingObstacles;               // +0x070
    CUtlVector<uint64_t> m_vecTrackedObstacles;           // +0x0a0
    CUtlVector<uint64_t> m_vecPendingAdds;                // +0x0b8
    CUtlVector<uint64_t> m_vecPendingRemovals;            // +0x0d0
    CUtlVector<uint64_t> m_vecDirtyRegions;               // +0x0e8
    uint64_t m_nNextGeneration;                           // +0x100
    NavSplit2AreaLists_t m_areaLists;                     // +0x108
    int32_t m_nHullCount;                                 // +0x138
    NavSplit2HullInfo_t m_aHullInfo[3];                   // +0x13c
    NavSplit2EdgePool_t m_edgePool;                       // +0x160
    NavSplit2NodePool_t m_nodePool;                       // +0x190
    NavSplit2CellPool_t m_cellPool;                       // +0x1c0
    NavSplit2Tree_t m_mapActiveNodes;                     // +0x1f0
    NavSplit2Tree_t m_mapSplitAreas;                      // +0x220
    CUtlHashtable<uint64_t, uint64_t> m_htAreaIndex;      // +0x250
};
static_assert(offsetof(CNavObstacleSplit2, m_areaLists) == 0x108, "CNavObstacleSplit2::m_areaLists");
static_assert(offsetof(CNavObstacleSplit2, m_nHullCount) == 0x138, "CNavObstacleSplit2::m_nHullCount");
static_assert(offsetof(CNavObstacleSplit2, m_edgePool) == 0x160, "CNavObstacleSplit2::m_edgePool");
static_assert(offsetof(CNavObstacleSplit2, m_mapActiveNodes) == 0x1f0, "CNavObstacleSplit2::m_mapActiveNodes");
static_assert(offsetof(CNavObstacleSplit2, m_mapSplitAreas) == 0x220, "CNavObstacleSplit2::m_mapSplitAreas");
static_assert(offsetof(CNavObstacleSplit2, m_htAreaIndex) == 0x250, "CNavObstacleSplit2::m_htAreaIndex");
static_assert(sizeof(CNavObstacleSplit2) == 0x270, "CNavObstacleSplit2 size");

class CNavObstructionManager {
public:
    enum ObstacleType_t { OBSTACLE_CELLS = 1, OBSTACLE_REGISTRY = 2, OBSTACLE_SPLIT = 3, OBSTACLE_REGION = CNavMeshRegionIndex::OBSTACLE_REGION };

    CNavObstructionManager();  // server.dll:0xa19f90 (1,358 B)
    ~CNavObstructionManager(); // server.dll:0xa1a4e0 (574 B)
    static CNavObstructionManager& Instance() {
        static CNavObstructionManager manager; // server.dll:0x13097f0
        return manager;
    }

    virtual void UpdateObstructions();    // slot 0: 0xa1a900 (839 B); guess: name
    virtual void ResetForNewMesh();       // slot 1: 0xa1b380 (209 B)
    virtual void ResetAndAddObstacles();  // slot 2: 0xa1af50 (127 B)
    virtual void ResetAndClear();         // slot 3: 0xa1b0e0 (150 B)
    virtual void ResetObstructionTimer(); // slot 4: 0xa1b4f0 (184 B)
    virtual void ResetLinksAndBlocks();   // slot 5: 0xa1b460 (133 B)
    virtual void OnMeshUpdated();         // slot 6: 0xa1a720 (453 B); guess: name
    virtual void OnMeshShutdown();        // slot 7: 0xa1a8f0; guess: name
    virtual void DebugDrawObstructions(); // slot 8: 0xa1ac50 (760 B); guess: name

    void UnregisterObstacle(INavObstacle* pObstacle); // server.dll:0xa1b850 (381 B)
    // Expanded in server.dll:0xa01dd0, 0xa01ef0 and 0xa01c60.
    void RegisterObstacle(INavObstacle* pObstacle) {
        switch (pObstacle->GetObstacleType()) {
        case OBSTACLE_CELLS: m_pCellTables->AddObstacle(pObstacle); break;
        case OBSTACLE_REGISTRY: m_pRegistry->AddObstacle(pObstacle); break;
        case OBSTACLE_SPLIT:
            if (nav_obstacle_genrt.GetBool())
                m_pGenRt->AddObstacle(pObstacle);
            else if (nav_obstacle_use_split2.GetBool())
                m_pSplit2->AddObstacle(pObstacle);
            else
                m_pRegionIndex->AddObstacle(pObstacle);
            break;
        case OBSTACLE_REGION: m_pRegionIndex->AddObstacle(pObstacle); break;
        }
    }

    CNavMeshCellTables* m_pCellTables;   // +0x08
    CNavObstacleBlockMgr* m_pBlockMgr;   // +0x10
    CNavObstacleGenRt* m_pGenRt;         // +0x18
    CNavMeshRegionIndex* m_pRegionIndex; // +0x20
    CNavObstacleRegistry* m_pRegistry;   // +0x28
    CNavObstacleSplit2* m_pSplit2;       // +0x30
    NavObstructionLists_t m_lists;       // +0x38
};
static_assert(sizeof(CNavObstructionManager) == 0x68, "CNavObstructionManager size");
