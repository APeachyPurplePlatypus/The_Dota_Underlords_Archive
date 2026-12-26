// src: server.dll SchemaVirtualClassOps Wave 17 (std, 3 compare-chain 14.29.30148 funcs = 1,127 B):
//      0x877950 SchemaVirtualClassOps<CLogicGameEventListener> (425 B)
//      0x3c9980 SchemaVirtualClassOps<CEnvVolumetricFogVolume> (383 B)
//      0x874780 SchemaVirtualClassOps<CScriptItem> (319 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/entity_io.h"
#include "source2/networkvar.h"
#include "source2/schemasystem/schema_class_binding.h"

struct CUtlSymbolLargeInit17 {
    const char* m_pString;
    CUtlSymbolLargeInit17() : m_pString(nullptr) {}
};

struct VectorFog17 {
    float x, y, z;
    VectorFog17() : x(0.0f), y(0.0f), z(0.0f) {}
    VectorFog17& operator=(int)
    {
        y = 0.0f;
        z = 0.0f;
        x = 0.0f;
        return *this;
    }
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

class CLogicalEntity : public CBaseEntity {
};
static_assert(sizeof(CLogicalEntity) == 0x440, "CLogicalEntity size");

class CBaseAnimating {
public:
    CBaseAnimating(); // src: server.dll:0x6f1f50
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    virtual ~CBaseAnimating() {}                              // slot 1

    uint64_t m_aAnimFields[(0x7a0 - 8) / 8];
};
static_assert(sizeof(CBaseAnimating) == 0x7a0, "CBaseAnimating size");

// ============================================================================
// 1. server.dll:0x877950 (425 B) — CLogicGameEventListener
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

class CLogicGameEventListener
    : public CLogicalEntity
    , public CGameEventListener
{
public:
    typedef CLogicGameEventListener ThisClass;

    CEntityIOOutput m_OnEventFired;           // +0x450..+0x477
    CUtlSymbolLargeInit17 m_iszGameEventName; // +0x478
    CUtlSymbolLargeInit17 m_iszGameEventItem; // +0x480
    CNetworkVar(bool, m_bEnabled);            // +0x488
    bool m_bStartDisabled;                    // +0x489

    CLogicGameEventListener()
        : m_bStartDisabled(true)
    {
        m_bEnabled = true;
    }
};
static_assert(sizeof(CLogicGameEventListener) == 0x490, "CLogicGameEventListener size");

// ============================================================================
// 2. server.dll:0x3c9980 (383 B) — CEnvVolumetricFogVolume
// ============================================================================
class CEnvVolumetricFogVolume : public CBaseEntity {
public:
    typedef CEnvVolumetricFogVolume ThisClass;

    CNetworkVar(bool, m_bActive);            // +0x440
    CNetworkVar(VectorFog17, m_vBoxMins);    // +0x444..+0x44f
    CNetworkVar(VectorFog17, m_vBoxMaxs);    // +0x450..+0x45b
    CNetworkVar(bool, m_bStartDisabled);     // +0x45c
    CNetworkVar(float, m_flStrength);        // +0x460
    CNetworkVar(float, m_nFalloffShape);     // +0x464
    CNetworkVar(float, m_flFalloffExponent); // +0x468

    CEnvVolumetricFogVolume()
    {
        m_bActive = true;
    }
};
static_assert(sizeof(CEnvVolumetricFogVolume) == 0x470, "CEnvVolumetricFogVolume size");

// ============================================================================
// 3. server.dll:0x874780 (319 B) — CScriptItem
// ============================================================================
class IPlayerPickupVPhysics {
public:
    virtual void PickupSlot0() {}
};

class CDefaultPlayerPickupVPhysics : public IPlayerPickupVPhysics {
};

class CItem
    : public CBaseAnimating
    , public CDefaultPlayerPickupVPhysics
{
public:
    CEntityIOOutput m_OnPlayerTouch;      // +0x7a8..+0x7cf
    bool m_bItemFlagA;                    // +0x7d0
    CEntityIOOutput m_OnCacheInteraction; // +0x7d8..+0x7ff
    CEntityIOOutput m_OnGlovePulled;      // +0x800..+0x827
    CEntityIOOutput m_OnPlayerPickup;     // +0x828..+0x84f
    uint64_t m_aItemMid[3];               // +0x850..+0x867
    bool m_bItemFlagB;                    // +0x868
    uint64_t m_ullItemTail;               // +0x870

    CItem()
    {
        m_bItemFlagA = false;
        m_bItemFlagB = false;
    }
};
static_assert(sizeof(CItem) == 0x878, "CItem size");

class CScriptItem : public CItem {
public:
    CEntityIOOutput m_OnScriptPickup; // +0x878..+0x89f
    uint8_t m_nMoveTypeOverride;      // +0x8a0

    CScriptItem()
    {
        m_nMoveTypeOverride = 6;
    }
};
static_assert(sizeof(CScriptItem) == 0x8a8, "CScriptItem size");

template void* SchemaVirtualClassOps<CLogicGameEventListener>(int, void*, const void*);
template void* SchemaVirtualClassOps<CEnvVolumetricFogVolume>(int, void*, const void*);
template void* SchemaVirtualClassOps<CScriptItem>(int, void*, const void*);
