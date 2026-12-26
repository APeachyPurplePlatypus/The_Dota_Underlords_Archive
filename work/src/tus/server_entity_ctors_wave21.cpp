// src: server.dll Entity Constructors Wave 21 (2 canonical 14.29.30148 funcs = 411 B):
//      0x837b60 CFilterMultiple::CFilterMultiple (213 B)
//      0x3d39f0 CPostProcessingVolume::CPostProcessingVolume (198 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/entity_io.h"
#include "source2/networkvar.h"

struct CUtlSymbolLargeInit21 {
    const char* m_pString;
    CUtlSymbolLargeInit21() : m_pString(nullptr) {}
};

struct CHandleInit21 {
    int32_t m_Index;
    CHandleInit21() : m_Index(-1) {}
};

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

class CBaseTrigger : public CBaseModelEntity {
public:
    CBaseTrigger(); // src: server.dll:0x96f050
    uint64_t m_aTriggerFields[(0x7e0 - 0x638) / 8];
};
static_assert(sizeof(CBaseTrigger) == 0x7e0, "CBaseTrigger size");

// ============================================================================
// 1. server.dll:0x837b60 (213 B) — CFilterMultiple::CFilterMultiple()
// ============================================================================
class CBaseFilter : public CLogicalEntity {
public:
    int32_t m_bNegated;         // +0x440
    CEntityIOOutput m_OnPass;   // +0x448..+0x46f
    CEntityIOOutput m_OnFail;   // +0x470..+0x497
    uint64_t m_ullFilterState;  // +0x498
};
static_assert(sizeof(CBaseFilter) == 0x4a0, "CBaseFilter size");

class CFilterMultiple : public CBaseFilter {
public:
    CUtlSymbolLargeInit21 m_iFilterName[10]; // +0x4a0..+0x4ef
    CHandleInit21 m_hFilter[10];             // +0x4f0..+0x517
    int32_t m_nFilterCount;                  // +0x518

    CFilterMultiple();
};

CFilterMultiple::CFilterMultiple()
{
    m_nFilterCount = 0;
}

// ============================================================================
// 2. server.dll:0x3d39f0 (198 B) — CPostProcessingVolume::CPostProcessingVolume()
// ============================================================================
class IGameEventListener2 {
public:
    virtual ~IGameEventListener2() {}
};

class CGameEventListener : public IGameEventListener2 {
public:
    bool m_bRegisteredForEvents; // +0x08
    CGameEventListener() : m_bRegisteredForEvents(false) {}
};
static_assert(sizeof(CGameEventListener) == 0x10, "CGameEventListener size");

class CPostProcessingVolume
    : public CBaseTrigger
    , public CGameEventListener
{
public:
    typedef CPostProcessingVolume ThisClass;

    CNetworkVar(uint64_t, m_hPostSettings);   // +0x7f0
    CNetworkVar(float, m_flFadeDuration);     // +0x7f8
    CNetworkVar(float, m_flMinLogExposure);   // +0x7fc
    CNetworkVar(float, m_flMaxLogExposure);   // +0x800
    CNetworkVar(float, m_flMinExposure);      // +0x804
    CNetworkVar(float, m_flMaxExposure);      // +0x808
    CNetworkVar(float, m_flExposureComp);     // +0x80c
    CNetworkVar(float, m_flRateUp);           // +0x810
    CNetworkVar(float, m_flRateDown);         // +0x814
    CNetworkVar(bool, m_bMaster);             // +0x818
    CNetworkVar(bool, m_bExposureControl);    // +0x819

    CPostProcessingVolume();
};
static_assert(offsetof(CPostProcessingVolume, m_flMinExposure) == 0x804, "PPV minExposure");

CPostProcessingVolume::CPostProcessingVolume()
{
    m_flMinExposure = -1.0f;
    m_flMaxExposure = -1.0f;
}
