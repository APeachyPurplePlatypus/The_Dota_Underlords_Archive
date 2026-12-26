// src: RTTI (.?AVCNavMesh@@ in server.dll:0xc78cc8) - CNavMesh::CNavMesh (server.dll:0xba6130, 680 B)
// Area: tier1 | Canonical recipe: 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include.

#include <stddef.h>
#include <stdint.h>
#include "source2/mathlib_types.h"
#include "source2/tier1/utlvector.h"
#include "source2/tier1/utlhashtable.h"
#include "source2/tier1/utlstring.h"

class CNavArea;
class CNavLadder;
class INavPlaceProvider;
class INavPhysicsWorld;
class ITraceFilter;

class INavGenerationState {
public:
    virtual ~INavGenerationState();
    virtual void OnAreaAdded();
    virtual void OnAreaRemoved();
    virtual void OnMeshReset();
    virtual void OnMeshUpdated();
    virtual void OnLaddersCleared(); // +0x28
};

class INavMeshListener {
public:
    virtual ~INavMeshListener();
    virtual void OnMeshReset(); // +0x08
};

class INavMeshAux {
public:
    virtual void Release();
    virtual void Destroy();
    virtual void Slot2();
    virtual void Slot3();
    virtual void OnMeshReset(); // +0x20
};

class CNavHullContainer {
public:
    CNavHullContainer(); // src: server.dll:0xbbe030
    void* m_pHulls;
    uint32_t m_nHullCount;
    uint32_t m_nHullFlags;
};
static_assert(sizeof(CNavHullContainer) == 0x10, "CNavHullContainer size");

extern Vector2D vec2_invalid; // src: server.dll:0x1134ba0 (FLT_MAX, FLT_MAX)

struct CNavSpatialGrid {
    CNavSpatialGrid()
        : m_flCellSize(300.0f)
        , m_nGridSizeX(0)
        , m_nGridSizeY(0)
        , m_flMinX(vec2_invalid.x)
        , m_flMinY(vec2_invalid.y) {}

    void ClearGrid(); // src: server.dll:0xbab3e0

    void Reset() {
        ClearGrid();
        m_nGridSizeX = 0;
        m_nGridSizeY = 0;
    }

    CUtlVector<CUtlVector<CNavArea*>> m_Grid; // +0x00
    float m_flCellSize;                       // +0x18
    int32_t m_nGridSizeX;                     // +0x1c
    int32_t m_nGridSizeY;                     // +0x20
    float m_flMinX;                           // +0x24
    float m_flMinY;                           // +0x28
};
static_assert(sizeof(CNavSpatialGrid) == 0x30, "CNavSpatialGrid size");

struct NavMeshGenerationParams_t {
    int32_t m_nField00;
    float m_flField04;
    float m_flField08;
    float m_flField0c;
    int32_t m_nField10;
    int32_t m_nField14;
    float m_flField18;
    float m_flField1c;
    int32_t m_nField20;
    float m_flField24;
    int32_t m_nField28;
    float m_flField2c;
    int32_t m_nField30;
    float m_flHullRadius[3];
    float m_flHullHeight[3];
    float m_flHullStepHeight[3];
    int32_t m_nHullMaxSlope[3];
    float m_flHullJumpHeight[3];
    float m_flHullDropHeight[3];
    uint32_t m_nReserved[4];
};
static_assert(sizeof(NavMeshGenerationParams_t) == 0x8c, "NavMeshGenerationParams_t size");

extern NavMeshGenerationParams_t g_DefaultNavGenerationParams; // src: server.dll:0x11360d0
extern int32_t g_nNavMeshCount;                                // src: server.dll:0x1259f60
extern bool g_bSuppressNavAreaUpdateBlocked;                   // src: server.dll:0x125a161
extern uint32_t g_nNavAreaNextID;                              // src: server.dll:0x113601c
extern uint32_t g_nNavLadderNextID;                            // src: server.dll:0x113615c

class CNavMesh {
public:
    CNavMesh(); // src: server.dll:0xba6130 (680 B)
    virtual ~CNavMesh();                             // +0x00
    virtual void Slot1();                            // +0x08
    virtual void Slot2();                            // +0x10
    virtual void Slot3();                            // +0x18
    virtual void DestroyArea(CNavArea* pArea);       // +0x20
    virtual void DestroyLadder(CNavLadder* pLadder); // +0x28

    void DestroyLadders() {
        if (m_pGenerationState) {
            m_pGenerationState->OnLaddersCleared();
        }
        while (m_Ladders.Count() != 0) {
            DestroyLadder(m_Ladders[0]);
        }
    }

    void Reset() {
        if (m_pGenerationState) {
            m_pGenerationState->OnLaddersCleared();
        }
        if (m_pMeshListener) {
            m_pMeshListener->OnMeshReset();
        }
        if (m_pMeshAux) {
            m_pMeshAux->OnMeshReset();
        }
        g_bSuppressNavAreaUpdateBlocked = true;
        DestroyLadders();
        while (m_Areas.Count() != 0) {
            DestroyArea(m_Areas[0]);
        }
        g_bSuppressNavAreaUpdateBlocked = false;
        m_SpatialGrid.Reset();
        m_AreaHashTable.RemoveAll();
        g_nNavAreaNextID = 1;
        g_nNavLadderNextID = 1;
        m_bIsOutOfDate = true;
        m_bIsAnalyzed = false;
        m_bIsLoaded = false;
    }

    CUtlVector<CNavArea*> m_Areas;                // +0x08
    uint32_t m_nGridOptions;                      // +0x20 (0x80040)
    uint32_t m_nAreaAllocSerial;                  // +0x24
    INavGenerationState* m_pGenerationState;      // +0x28
    INavMeshListener* m_pMeshListener;            // +0x30
    INavMeshAux* m_pMeshAux;                      // +0x38
    INavPlaceProvider* m_pPlaceProvider;          // +0x40
    INavPhysicsWorld* m_pPhysicsWorld;            // +0x48
    void* m_pNavSubSystem50;                      // +0x50
    CUtlString m_sMapName;                        // +0x58
    void* m_pNavSubSystem60;                      // +0x60
    CUtlVector<void*> m_CustomDataVec;            // +0x68
    CNavHullContainer m_HullContainer;            // +0x80
    ITraceFilter* m_pGroundTraceFilter;           // +0x90
    void* m_pNavSubSystem98;                      // +0x98
    CNavSpatialGrid m_SpatialGrid;                // +0xa0
    CUtlHashtable<uint32_t, CNavArea*> m_AreaHashTable; // +0xd0
    bool m_bIsLoaded;                             // +0xf0
    bool m_bIsOutOfDate;                          // +0xf1
    bool m_bIsAnalyzed;                           // +0xf2
    uint32_t m_nLadderSerial;                     // +0xf4
    CUtlVector<CNavLadder*> m_Ladders;            // +0xf8
    CUtlVector<void*> m_AuxEntries;               // +0x110
    NavMeshGenerationParams_t m_GenerationParams; // +0x128
};
static_assert(offsetof(CNavMesh, m_HullContainer) == 0x80, "CNavMesh::m_HullContainer");
static_assert(offsetof(CNavMesh, m_SpatialGrid) == 0xa0, "CNavMesh::m_SpatialGrid");
static_assert(offsetof(CNavMesh, m_AreaHashTable) == 0xd0, "CNavMesh::m_AreaHashTable");
static_assert(offsetof(CNavMesh, m_bIsLoaded) == 0xf0, "CNavMesh::m_bIsLoaded");
static_assert(offsetof(CNavMesh, m_Ladders) == 0xf8, "CNavMesh::m_Ladders");
static_assert(offsetof(CNavMesh, m_GenerationParams) == 0x128, "CNavMesh::m_GenerationParams");
static_assert(sizeof(CNavMesh) == 0x1b8, "CNavMesh size");

// server.dll:0xba6130 (680 B)
CNavMesh::CNavMesh()
    : m_nGridOptions(0x80040)
    , m_nAreaAllocSerial(0)
    , m_pGenerationState(nullptr)
    , m_pMeshListener(nullptr)
    , m_pMeshAux(nullptr)
    , m_pPlaceProvider(nullptr)
    , m_pPhysicsWorld(nullptr)
    , m_pNavSubSystem50(nullptr)
    , m_pNavSubSystem60(nullptr)
    , m_pGroundTraceFilter(nullptr)
    , m_pNavSubSystem98(nullptr)
    , m_bIsOutOfDate(true)
    , m_bIsAnalyzed(false)
    , m_nLadderSerial(0)
    , m_GenerationParams(g_DefaultNavGenerationParams) {
    ++g_nNavMeshCount;
    Reset();
}
