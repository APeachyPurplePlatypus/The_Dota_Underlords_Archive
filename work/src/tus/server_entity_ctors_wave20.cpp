// src: server.dll Entity Constructors Wave 20 (9 canonical 14.29.30148 funcs = 2,581 B):
//      0x915340 CPostProcessController::CPostProcessController (387 B)
//      0x442050 CPhysBox::CPhysBox (375 B)
//      0x3bfa90 CTonemapController2::CTonemapController2 (310 B)
//      0x09ca60 CBaseClientUIEntity::CBaseClientUIEntity (306 B)
//      0x947c20 CSceneListManager::CSceneListManager (255 B)
//      0x87deb0 CLogicAuto::CLogicAuto (249 B)
//      0x889f90 CMultiSource::CMultiSource (245 B)
//      0x88ae20 CLogicBranchList::CLogicBranchList (234 B)
//      0xa6b950 CInfoSpawnGroupLoadUnload::CInfoSpawnGroupLoadUnload (220 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/entity_io.h"
#include "source2/networkvar.h"
#include "source2/tier1/utlvector.h"

struct CUtlSymbolLargeInit20 {
    const char* m_pString;
    CUtlSymbolLargeInit20() : m_pString(nullptr) {}
};

struct CHandleInit20 {
    int32_t m_Index;
    CHandleInit20() : m_Index(-1) {}
};

struct CUtlVectorInit20 {
    int32_t m_Size;
    void* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;
    CUtlVectorInit20() : m_Size(0), m_pMemory(nullptr), m_nAllocationCount(0), m_nGrowSize(0) {}
};
static_assert(sizeof(CUtlVectorInit20) == 0x18, "CUtlVectorInit20 size");

// ============================================================================
// Primary entity bases
// ============================================================================
class CBaseEntity {
public:
    CBaseEntity(); // src: server.dll:0x7cfa00
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    virtual ~CBaseEntity() {}                                 // slot 1
    virtual void EntSlot2() {}
    virtual void EntSlot3() {}
    virtual void EntSlot4() {}
    virtual void EntSlot5() {}
    virtual void EntSlot6() {}
    virtual void EntSlot7() {}
    virtual void EntSlot8() {}
    virtual void EntSlot9() {}
    virtual void EntSlot10() {}
    virtual void EntSlot11() {}
    virtual void EntSlot12() {}
    virtual void EntSlot13() {}
    virtual void EntSlot14() {}
    virtual void EntSlot15() {}
    virtual void EntSlot16() {}
    virtual void EntSlot17() {}
    virtual void EntSlot18() {}
    virtual void EntSlot19() {}
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nIdx, ChangeAccessorFieldPathIndex_t path); // slot 20 (+0xa0)

    uint64_t m_aBaseFields[(0x440 - 8) / 8];
};
static_assert(sizeof(CBaseEntity) == 0x440, "CBaseEntity size");

class CServerOnlyEntity : public CBaseEntity {};
class CLogicalEntity : public CServerOnlyEntity {};

class CBaseModelEntity : public CBaseEntity {
public:
    CBaseModelEntity(); // src: server.dll:0x703570
    uint64_t m_aModelFields[(0x638 - 0x440) / 8];
};
static_assert(sizeof(CBaseModelEntity) == 0x638, "CBaseModelEntity size");

class IBreakableWithPropData {
public:
    virtual void BreakableSlot0() {}
};

class IPlayerPickupVPhysics {
public:
    virtual void PickupSlot0() {}
};

class CDefaultPlayerPickupVPhysics : public IPlayerPickupVPhysics {};

// ============================================================================
// 1. server.dll:0x915340 (387 B) — CPostProcessController::CPostProcessController()
// ============================================================================
class CPostProcessController : public CBaseEntity {
public:
    typedef CPostProcessController ThisClass;

    CNetworkVar(float, m_flParam0);  // +0x440 (0.0f)
    CNetworkVar(float, m_flParam1);  // +0x444 (0.0f)
    CNetworkVar(float, m_flParam2);  // +0x448 (1.0f)
    CNetworkVar(float, m_flParam3);  // +0x44c (2.0f)
    CNetworkVar(float, m_flParam4);  // +0x450 (0.0f)
    CNetworkVar(float, m_flParam5);  // +0x454 (0.0f)
    CNetworkVar(float, m_flParam6);  // +0x458 (1.0f)
    CNetworkVar(float, m_flParam7);  // +0x45c (1.0f)
    CNetworkVar(float, m_flParam8);  // +0x460 (2.0f)
    CNetworkVar(bool, m_bMaster);    // +0x464 (false)

    CPostProcessController();
};

CPostProcessController::CPostProcessController()
    : m_flParam0(0.0f)
    , m_flParam1(0.0f)
    , m_flParam2(1.0f)
    , m_flParam3(2.0f)
    , m_flParam4(0.0f)
    , m_flParam5(0.0f)
    , m_flParam6(1.0f)
    , m_flParam7(1.0f)
    , m_flParam8(2.0f)
    , m_bMaster(false)
{}

// ============================================================================
// 2. server.dll:0x442050 (375 B) — CPhysBox::CPhysBox()
// ============================================================================
class CBreakable
    : public CBaseModelEntity
    , public IBreakableWithPropData
    , public CDefaultPlayerPickupVPhysics
{
public:
    int32_t m_nBreakableFlags;                       // +0x648
    CHandleInit20 m_hBreaker;                        // +0x64c
    uint64_t m_aBreakableMid[3];                     // +0x650..+0x667
    CUtlSymbolLargeInit20 m_iszSpawnObject;          // +0x668
    uint64_t m_aBreakableMid2[2];                    // +0x670..+0x67f
    CUtlSymbolLargeInit20 m_iszPropData;             // +0x680
    uint64_t m_ullBreakablePreIO;                    // +0x688
    CEntityIOOutput m_OnBreak;                       // +0x690..+0x6b7
    CEntityOutputTemplate<float> m_OnHealthChanged;  // +0x6b8..+0x6df
    uint64_t m_aBreakablePostIO[2];                  // +0x6e0..+0x6ef
    CUtlSymbolLargeInit20 m_iszBreakSound;           // +0x6f0
    CUtlSymbolLargeInit20 m_iszGibModel;             // +0x6f8
    uint64_t m_ullBreakableLast;                     // +0x700
    CHandleInit20 m_nPerformanceMode;                // +0x708

    CBreakable() {}
};
static_assert(sizeof(CBreakable) == 0x710, "CBreakable size");

class CPhysBox : public CBreakable {
public:
    uint64_t m_aPhysBoxCfg[5];            // +0x710..+0x737
    CEntityIOOutput m_OnDamaged;          // +0x738
    CEntityIOOutput m_OnAwakened;         // +0x760
    CEntityIOOutput m_OnMotionEnabled;    // +0x788
    CEntityIOOutput m_OnPlayerUse;        // +0x7b0
    CEntityIOOutput m_OnStartTouch;       // +0x7d8
    CEntityIOOutput m_OnEndTouch;         // +0x800
    CEntityIOOutput m_OnPickup;           // +0x828
    CEntityIOOutput m_OnDrop;             // +0x850
    CEntityIOOutput m_OnPunt;             // +0x878
    CHandleInit20 m_hCarryingPlayer;      // +0x8a0
    CUtlVectorInit20 m_vecPhysData;       // +0x8a8..+0x8bf

    CPhysBox();
};
static_assert(offsetof(CPhysBox, m_vecPhysData) == 0x8a8, "CPhysBox::m_vecPhysData");

CPhysBox::CPhysBox() {}

// ============================================================================
// 3. server.dll:0x3bfa90 (310 B) — CTonemapController2::CTonemapController2()
// ============================================================================
class CTonemapController2 : public CBaseEntity {
public:
    typedef CTonemapController2 ThisClass;

    CNetworkVar(float, m_flAutoExposureMin);          // +0x440 (-1.0f)
    CNetworkVar(float, m_flAutoExposureMax);          // +0x444 (-1.0f)
    CNetworkVar(float, m_flTonemapPercentTarget);     // +0x448 (-1.0f)
    CNetworkVar(float, m_flTonemapPercentBrightPixels);// +0x44c (-1.0f)
    CNetworkVar(float, m_flTonemapMinAvgLum);         // +0x450 (-1.0f)
    CNetworkVar(float, m_flExposureAdaptationSpeedUp);// +0x454 (-1.0f)
    CNetworkVar(float, m_flExposureAdaptationSpeedDown);// +0x458 (-1.0f)
    bool m_bMaster;                                   // +0x45c

    CTonemapController2();
};

CTonemapController2::CTonemapController2()
    : m_flAutoExposureMin(-1.0f)
    , m_flAutoExposureMax(-1.0f)
    , m_flTonemapPercentTarget(-1.0f)
    , m_flTonemapPercentBrightPixels(-1.0f)
    , m_flTonemapMinAvgLum(-1.0f)
    , m_flExposureAdaptationSpeedUp(-1.0f)
    , m_flExposureAdaptationSpeedDown(-1.0f)
    , m_bMaster(false)
{}

// ============================================================================
// 4. server.dll:0x09ca60 (306 B) — CBaseClientUIEntity::CBaseClientUIEntity()
// ============================================================================
class CBaseClientUIEntity : public CBaseModelEntity {
public:
    typedef CBaseClientUIEntity ThisClass;

    CNetworkVar(bool, m_bEnabled);       // +0x638
    CUtlSymbolLargeInit20 m_DialogXMLName;     // +0x640
    CUtlSymbolLargeInit20 m_PanelClassName;    // +0x648
    CUtlSymbolLargeInit20 m_PanelID;           // +0x650
    CEntityIOOutput m_CustomOutput0;     // +0x658
    CEntityIOOutput m_CustomOutput1;     // +0x680
    CEntityIOOutput m_CustomOutput2;     // +0x6a8
    CEntityIOOutput m_CustomOutput3;     // +0x6d0
    CEntityIOOutput m_CustomOutput4;     // +0x6f8
    CEntityIOOutput m_CustomOutput5;     // +0x720
    CEntityIOOutput m_CustomOutput6;     // +0x748
    CEntityIOOutput m_CustomOutput7;     // +0x770
    CEntityIOOutput m_CustomOutput8;     // +0x798
    CEntityIOOutput m_CustomOutput9;     // +0x7c0

    CBaseClientUIEntity();
};

CBaseClientUIEntity::CBaseClientUIEntity()
{
    m_bEnabled = true;
}

// ============================================================================
// 5. server.dll:0x947c20 (255 B) — CSceneListManager::CSceneListManager()
// ============================================================================
class CSceneListManager : public CLogicalEntity {
public:
    CUtlVectorInit20 m_hListManagers;           // +0x440..+0x457
    CUtlSymbolLargeInit20 m_iszScenes[16];      // +0x458..+0x4d7
    CHandleInit20 m_hScenes[16];                // +0x4d8..+0x517

    CSceneListManager();
};

CSceneListManager::CSceneListManager() {}

// ============================================================================
// 6. server.dll:0x87deb0 (249 B) — CLogicAuto::CLogicAuto()
// ============================================================================
class CLogicAuto : public CBaseEntity {
public:
    CEntityIOOutput m_OnMapSpawn;           // +0x440
    CEntityIOOutput m_OnNewGame;            // +0x468
    CEntityIOOutput m_OnLoadGame;           // +0x490
    CEntityIOOutput m_OnMapTransition;      // +0x4b8
    CEntityIOOutput m_OnBackgroundMap;      // +0x4e0
    CEntityIOOutput m_OnMultiNewMap;        // +0x508
    CEntityIOOutput m_OnMultiNewRound;      // +0x530
    CEntityIOOutput m_OnDemoMapSpawn;       // +0x558
    CEntityIOOutput m_OnVREnabled;          // +0x580
    CEntityIOOutput m_OnVRNotEnabled;       // +0x5a8
    CUtlSymbolLargeInit20 m_globalstate;    // +0x5d0

    CLogicAuto();
};

CLogicAuto::CLogicAuto() {}

// ============================================================================
// 7. server.dll:0x889f90 (245 B) — CMultiSource::CMultiSource()
// ============================================================================
class CMultiSource : public CLogicalEntity {
public:
    CHandleInit20 m_rgEntities[32];        // +0x440..+0x4bf
    int32_t m_rgTriggered[32];             // +0x4c0..+0x53f
    CEntityIOOutput m_OnTrigger;           // +0x540..+0x567
    int32_t m_iTotal;                      // +0x568
    CUtlSymbolLargeInit20 m_globalstate;   // +0x570

    CMultiSource();
};

CMultiSource::CMultiSource() {}

// ============================================================================
// 8. server.dll:0x88ae20 (234 B) — CLogicBranchList::CLogicBranchList()
// ============================================================================
class CLogicBranchList : public CLogicalEntity {
public:
    CUtlSymbolLargeInit20 m_nLogicBranchNames[16]; // +0x440..+0x4bf
    CUtlVector<int32_t> m_LogicBranchList;         // +0x4c0..+0x4d7
    int32_t m_eLastState;                          // +0x4d8
    CEntityIOOutput m_OnAllTrue;                   // +0x4e0
    CEntityIOOutput m_OnAllFalse;                  // +0x508
    CEntityIOOutput m_OnMixed;                     // +0x530

    CLogicBranchList();
};

CLogicBranchList::CLogicBranchList() {}

// ============================================================================
// 10. server.dll:0xa6b950 (220 B) — CInfoSpawnGroupLoadUnload::CInfoSpawnGroupLoadUnload()
// ============================================================================
class IComputeWorldOriginCallback {
public:
    virtual void ComputeOriginSlot0() {}
};

class CEntityLumpRequest : public IComputeWorldOriginCallback {
public:
    bool m_bAutoLoad;         // +0x08 (true)
    bool m_bLoaded;           // +0x09 (false)
    int32_t m_nRequestFlags;  // +0x0c (0)
    uint64_t m_aRequestPtrs[5]; // +0x10..+0x37 (0)

    CEntityLumpRequest()
        : m_bAutoLoad(true)
        , m_bLoaded(false)
        , m_nRequestFlags(0)
    {
        m_aRequestPtrs[0] = 0;
        m_aRequestPtrs[1] = 0;
        m_aRequestPtrs[2] = 0;
        m_aRequestPtrs[3] = 0;
        m_aRequestPtrs[4] = 0;
    }
};
static_assert(sizeof(CEntityLumpRequest) == 0x38, "CEntityLumpRequest size");

class CInfoSpawnGroupLoadUnload : public CLogicalEntity {
public:
    CEntityIOOutput m_OnSpawnGroupLoadStarted;   // +0x440
    CEntityIOOutput m_OnSpawnGroupLoadFinished;  // +0x468
    CEntityIOOutput m_OnSpawnGroupUnloadStarted; // +0x490
    CEntityIOOutput m_OnSpawnGroupUnloadFinished;// +0x4b8
    CUtlSymbolLargeInit20 m_iszSpawnGroupName;   // +0x4e0
    CUtlSymbolLargeInit20 m_iszSpawnGroupFilter; // +0x4e8
    CUtlSymbolLargeInit20 m_iszLandmarkName;     // +0x4f0
    CUtlSymbolLargeInit20 m_iszFixedSpawnGroup;  // +0x4f8
    int32_t m_nSpawnGroupState;                  // +0x500
    CEntityLumpRequest m_LumpRequest;            // +0x508..+0x53f

    CInfoSpawnGroupLoadUnload();
};
static_assert(offsetof(CInfoSpawnGroupLoadUnload, m_LumpRequest) == 0x508, "m_LumpRequest offset");

CInfoSpawnGroupLoadUnload::CInfoSpawnGroupLoadUnload()
{
    m_nSpawnGroupState = 0;
}
