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

// Obstacles of type 1: only marks the cells they cover.
class CNavMeshCellTables {
public:
    CNavMeshCellTables() : m_nUnknown58(-1) {}
    ~CNavMeshCellTables(); // server.dll:0xa1b9d0 (317 B)

    void AddObstacle(INavObstacle* pObstacle); // server.dll:0xa1c390 (336 B)
    void RemoveObstacle(INavObstacle* pObstacle) {
        RemoveKey(m_htObstacles, pObstacle->GetNavObstacleEntIndex());
        RemoveKey(m_htWaitingObstacles, pObstacle->GetNavObstacleEntIndex());
    }
    void Refresh(); // server.dll:0xa1afd0 (269 B)
    void Clear();   // server.dll:0xa1b180 (510 B)
    void ClearCells() {
        m_vecCostAreas.RemoveAll();
        m_htObstacles.RemoveAll();
    }

    void RaiseAreaCost(CNavArea* pArea, float flCost); // server.dll:0xa1c050 (431 B)
    void RecomputeAreaCost(CNavArea* pArea);           // server.dll:0xa1c4e0; guess: name

    typedef CUtlHashtable<uint64_t, INavObstacle*> ObstacleTable_t;

    CUtlVector<CNavArea*> m_vecCostAreas; // +0x00: the areas whose avoidance height is not zero
    ObstacleTable_t m_htObstacles;        // +0x18
    ObstacleTable_t m_htWaitingObstacles; // +0x38: taken out by Clear until the next Refresh
    int m_nUnknown58;                     // +0x58

private:
    static void RemoveKey(ObstacleTable_t& table, uint64_t nKey) { table.DoRemove(nKey, table.m_hash(nKey)); }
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
        uint64_t m_nUnknown[3];
    };
    struct Unknown50_t {
        uint64_t m_nUnknown[5];
    };

    CNavObstacleGenRt() : m_nState(0), m_pTables(new CNavMeshNodeTables) {}
    ~CNavObstacleGenRt() { delete m_pTables; }

    void AddObstacle(INavObstacle* pObstacle);    // server.dll:0xa20450 (1,545 B)
    void RemoveObstacle(INavObstacle* pObstacle); // server.dll:0xa20bf0 (538 B)

    int m_nState;                                     // +0x00
    int m_nUnknown04[9];                              // +0x04: not written by the constructor
    CNavMeshNodeTables* m_pTables;                    // +0x28
    CUtlHashtable<uint64_t, Unknown30_t> m_htUnknown30; // +0x30
    CUtlHashtable<uint64_t, Unknown50_t> m_htUnknown50; // +0x50
};
static_assert(sizeof(CUtlHashtable<uint64_t, CNavObstacleGenRt::Unknown30_t>::Entry_t) == 0x24, "entry size, server.dll:0xa1a6a5");
static_assert(sizeof(CUtlHashtable<uint64_t, CNavObstacleGenRt::Unknown50_t>::Entry_t) == 0x34, "entry size, server.dll:0xa1a63f");
static_assert(sizeof(CNavObstacleGenRt) == 0x70, "CNavObstacleGenRt size");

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

    CUtlOrderedVector<INavObstacle*> m_vecObstacles;     // +0x00
    CUtlHashtable<uint64_t, CNavObstacleRegion*> m_regions; // +0x18
    CUtlHashtable<uint64_t, uint64_t> m_htUnknown38;     // +0x38
    CUtlVector<uint64_t> m_vecUnknown58;                 // +0x58
    CUtlVector<uint64_t> m_vecUnknown70;                 // +0x70
    CUtlVector<uint64_t> m_vecUnknown88;                 // +0x88
    CUtlVector<uint64_t> m_vecUnknownA0;                 // +0xa0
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
    void RebuildActiveObstacles();                // server.dll:0xa22490 (365 B)
    void OnObstacleRemoved(uint64_t nObstacleId); // server.dll:0xa21800; guess: name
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
class CNavObstacleSplit2 {
public:
    CNavObstacleSplit2();  // server.dll:0xa22600
    ~CNavObstacleSplit2(); // server.dll:0xa22860 (921 B)

    void AddObstacle(INavObstacle* pObstacle);    // server.dll:0xa22c00 (770 B)
    void RemoveObstacle(INavObstacle* pObstacle); // server.dll:0xa22f10
    void Reset();                                 // server.dll:0xa23b70

    uint64_t m_nUnknown[0x270 / sizeof(uint64_t)]; // RULE-EXCEPTION: filler-member, the members are not worked out yet
};
static_assert(sizeof(CNavObstacleSplit2) == 0x270, "CNavObstacleSplit2 size");

struct NavObstructionLists_t {
    NavObstructionLists_t() {}
    ~NavObstructionLists_t(); // server.dll:0x3de7f0, shared with other equal destructors

    CUtlVector<uint64_t> m_vecUnknown00; // +0x00
    CUtlVector<uint64_t> m_vecUnknown18; // +0x18
};

class CNavObstructionManager {
public:
    enum ObstacleType_t { OBSTACLE_CELLS = 1, OBSTACLE_REGISTRY = 2, OBSTACLE_SPLIT = 3, OBSTACLE_REGION = CNavMeshRegionIndex::OBSTACLE_REGION };

    CNavObstructionManager();  // server.dll:0xa19f90 (1,358 B)
    ~CNavObstructionManager(); // server.dll:0xa1a4e0 (574 B)
    static CNavObstructionManager& Instance() {
        static CNavObstructionManager manager; // server.dll:0x13097f0
        return manager;
    }

    virtual void Unk_0();                 // slot 0: 0xa1a900 (839 B)
    virtual void ResetForNewMesh();       // slot 1: 0xa1b380 (209 B)
    virtual void ResetAndAddObstacles();  // slot 2: 0xa1af50 (127 B)
    virtual void ResetAndClear();         // slot 3: 0xa1b0e0 (150 B)
    virtual void ResetObstructionTimer(); // slot 4: 0xa1b4f0 (184 B)
    virtual void ResetLinksAndBlocks();   // slot 5: 0xa1b460 (133 B)
    virtual void Unk_6();                 // slot 6: 0xa1a720 (453 B)
    virtual void Unk_7();                 // slot 7: 0xa1a8f0
    virtual void Unk_8();                 // slot 8: 0xa1ac50 (760 B)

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
