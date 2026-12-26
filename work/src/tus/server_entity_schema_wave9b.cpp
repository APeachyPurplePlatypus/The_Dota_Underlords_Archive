// src: server.dll MI entity SchemaVirtualClassOps Wave 9b (9 canonical 14.29.30148 funcs = 1,852 B):
//      0x92b4f0 SchemaVirtualClassOps<CPhysicsPropRespawnable> (226 B)
//      0x92b400 SchemaVirtualClassOps<CPhysicsPropOverride> (216 B)
//      0x92b310 SchemaVirtualClassOps<CPhysicsPropAlias_physics_prop> (216 B)
//      0x92b1f0 SchemaVirtualClassOps<COrnamentProp> (213 B)
//      0x9dc560 SchemaVirtualClassOps<CTFWearableItem> (198 B)
//      0x9dc490 SchemaVirtualClassOps<CEconWearable> (198 B)
//      0x933740 SchemaVirtualClassOps<CRopeKeyframeAlias_move_rope> (188 B)
//      0x3b4a60 SchemaVirtualClassOps<CEnvCubemapBox> (188 B)
//      0x2ef020 SchemaVirtualClassOps<CDAC_PB_Empty> (179 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>
#include <new>

#include "source2/tier0_memalloc.h"

template <typename T>
inline void* SchemaClassNewW9b() { return new T; }

template <typename T>
inline void* SchemaClassConstructW9b(void* pDst) { return ::new (pDst) T; }

template <typename T>
void* SchemaVirtualClassOpsW9b(int nOp, void* pDst, const void* pSrc)
{
    (void)pSrc;
    switch (nOp) {
    case 2:
        return SchemaClassNewW9b<T>();
    case 3:
        delete static_cast<T*>(pDst);
        return reinterpret_cast<void*>(1);
    case 4:
        return SchemaClassConstructW9b<T>(pDst);
    case 5:
        static_cast<T*>(pDst)->~T();
        return reinterpret_cast<void*>(1);
    case 6:
        return static_cast<T*>(pDst)->Schema_DynamicBinding();
    }
    return nullptr;
}

// ============================================================================
// Exact RTTI primary entity hierarchy:
//   IHandleEntity -> CEntityInstance -> CGameEntity -> CBaseEntity -> CBaseModelEntity -> CBaseAnimating -> CBaseFlex
// ============================================================================
class IHandleEntity {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    virtual ~IHandleEntity() {}                               // slot 1 (+0x08)
};

class CBaseEntity : public IHandleEntity {
public:
    uint64_t m_aBaseEntityFields[(0x440 - 8) / 8];
};
static_assert(sizeof(CBaseEntity) == 0x440, "CBaseEntity size");

class CBaseModelEntity : public CBaseEntity {
public:
    uint64_t m_aModelFields[(0x638 - 0x440) / 8];
};
static_assert(sizeof(CBaseModelEntity) == 0x638, "CBaseModelEntity size");

class CBaseAnimating : public CBaseModelEntity {
public:
    uint64_t m_aAnimatingFields[(0x7e0 - 0x638) / 8];
};
static_assert(sizeof(CBaseAnimating) == 0x7e0, "CBaseAnimating size");

class CBaseFlex : public CBaseAnimating {
public:
    uint64_t m_aFlexFields[(0x838 - 0x7e0) / 8];
};
static_assert(sizeof(CBaseFlex) == 0x838, "CBaseFlex size");

// ============================================================================
// 1-4. CPhysicsProp & CDynamicProp MI hierarchies:
//      +0x000: CBaseAnimating (IHandleEntity)
//      +0x7e0: IBreakableWithPropData
//      +0x7e8: CDefaultPlayerPickupVPhysics (IPlayerPickupVPhysics)
//      +0x9d8: INavObstacle
// ============================================================================
class IBreakableWithPropData {
public:
    virtual void BreakableSlot0() {}
};

class IPlayerPickupVPhysics {
public:
    virtual void PickupSlot0() {}
};

class CDefaultPlayerPickupVPhysics : public IPlayerPickupVPhysics {
};

class INavObstacle {
public:
    virtual void NavObstacleSlot0() {}
};

class CBreakableProp : public CBaseAnimating, public IBreakableWithPropData, public CDefaultPlayerPickupVPhysics {
public:
    uint64_t m_aBreakableTail[(0x9d8 - 0x7f0) / 8];
};
static_assert(sizeof(CBreakableProp) == 0x9d8, "CBreakableProp size");

class CPhysicsProp : public CBreakableProp, public INavObstacle {
public:
    CPhysicsProp(); // src: server.dll:0x924330

    uint64_t m_aPhysFields[(0xbe0 - 0x9e0) / 8];
};
static_assert(sizeof(CPhysicsProp) == 0xbe0, "CPhysicsProp size");

class CPhysicsPropRespawnable : public CPhysicsProp {
public:
    float m_vOriginalSpawnOrigin[3]; // +0xbe0
    float m_vOriginalSpawnAngles[3]; // +0xbec
    float m_vOriginalMins[3];        // +0xbf8
    float m_vOriginalMaxs[3];        // +0xc04
    float m_flRespawnDuration;       // +0xc10
    int32_t m_nRespawnAlign;         // +0xc14

    CPhysicsPropRespawnable()
        : m_flRespawnDuration(0.0f)
    {}
};
static_assert(sizeof(CPhysicsPropRespawnable) == 0xc18, "CPhysicsPropRespawnable size");

class CPhysicsPropOverride : public CPhysicsProp {
public:
    ~CPhysicsPropOverride() override {}
};
static_assert(sizeof(CPhysicsPropOverride) == 0xbe0, "CPhysicsPropOverride size");

class CPhysicsPropAlias_physics_prop : public CPhysicsProp {
public:
    ~CPhysicsPropAlias_physics_prop() override {}
};
static_assert(sizeof(CPhysicsPropAlias_physics_prop) == 0xbe0, "CPhysicsPropAlias_physics_prop size");

class CDynamicProp : public CBreakableProp {
public:
    CDynamicProp(); // src: server.dll:0x7193b0

    uint64_t m_aDynFields[(0xaf8 - 0x9d8) / 8];
};
static_assert(sizeof(CDynamicProp) == 0xaf8, "CDynamicProp size");

class COrnamentProp : public CDynamicProp {
public:
    int64_t m_initialOwner; // +0xaf8

    COrnamentProp()
        : m_initialOwner(0)
    {}
};
static_assert(sizeof(COrnamentProp) == 0xb00, "COrnamentProp size");

// ============================================================================
// 5-6. CEconEntity MI hierarchy (CBaseFlex + IHasAttributes @ +0x838)
// ============================================================================
class IHasAttributes {
public:
    virtual void HasAttributesSlot0() {}
};

class CEconEntity : public CBaseFlex, public IHasAttributes {
public:
    CEconEntity(); // src: server.dll:0x9955a0

    uint64_t m_aEconTail[(0x988 - 0x840) / 8];
};
static_assert(sizeof(CEconEntity) == 0x988, "CEconEntity size");

class CEconWearable : public CEconEntity {
public:
    int32_t m_nWearableFlags; // +0x988
    int32_t m_nWearableAlign; // +0x98c

    CEconWearable()
        : m_nWearableFlags(0)
    {}
};
static_assert(sizeof(CEconWearable) == 0x990, "CEconWearable size");

class CTFWearableItem : public CEconWearable {
public:
    ~CTFWearableItem() override {}
};
static_assert(sizeof(CTFWearableItem) == 0x990, "CTFWearableItem size");

// ============================================================================
// 7. server.dll:0x933740 (188 B) — CRopeKeyframeAlias_move_rope
//    (CBaseModelEntity + IPositionWatcher @ +0x638)
// ============================================================================
class IWatcherCallback {
public:
    virtual void WatcherSlot0() {}
};

class IPositionWatcher : public IWatcherCallback {
};

class CRopeKeyframe : public CBaseModelEntity, public IPositionWatcher {
public:
    CRopeKeyframe(); // src: server.dll:0x930ff0

    uint64_t m_aRopeTail[(0x690 - 0x640) / 8];
};
static_assert(sizeof(CRopeKeyframe) == 0x690, "CRopeKeyframe size");

class CRopeKeyframeAlias_move_rope : public CRopeKeyframe {
public:
    ~CRopeKeyframeAlias_move_rope() override {}
};
static_assert(sizeof(CRopeKeyframeAlias_move_rope) == 0x690, "CRopeKeyframeAlias_move_rope size");

// ============================================================================
// 8. server.dll:0x3b4a60 (188 B) — CEnvCubemapBox
//    (CBaseEntity + CBaseCubemap @ +0x440)
// ============================================================================
class IToolObject {
public:
    virtual void ToolObjectSlot0() {}
};

class CBaseCubemap : public IToolObject {
};

class CEnvCubemap : public CBaseEntity, public CBaseCubemap {
public:
    CEnvCubemap(); // src: server.dll:0x3b4400

    uint64_t m_aCubeTail[(0x580 - 0x448) / 8];
};
static_assert(sizeof(CEnvCubemap) == 0x580, "CEnvCubemap size");

class CEnvCubemapBox : public CEnvCubemap {
public:
    ~CEnvCubemapBox() override {}
};
static_assert(sizeof(CEnvCubemapBox) == 0x580, "CEnvCubemapBox size");

// ============================================================================
// 9. server.dll:0x2ef020 (179 B) — CDAC_PB_Empty
// ============================================================================
class IDACPlayerBot {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    virtual void SaveToKV3(void*) {}                          // slot 1
    virtual void LoadFromKV3(void*) {}                        // slot 2
    virtual ~IDACPlayerBot() {}                               // slot 3 (+0x18)

    int32_t m_nPlayerSlot; // +0x08

    IDACPlayerBot()
        : m_nPlayerSlot(0)
    {}
};
static_assert(sizeof(IDACPlayerBot) == 0x10, "IDACPlayerBot size");

class CDAC_PB_Empty : public IDACPlayerBot {
public:
    ~CDAC_PB_Empty() override {}
};
static_assert(sizeof(CDAC_PB_Empty) == 0x10, "CDAC_PB_Empty size");

template void* SchemaVirtualClassOpsW9b<CPhysicsPropRespawnable>(int, void*, const void*);
template void* SchemaVirtualClassOpsW9b<CPhysicsPropOverride>(int, void*, const void*);
template void* SchemaVirtualClassOpsW9b<CPhysicsPropAlias_physics_prop>(int, void*, const void*);
template void* SchemaVirtualClassOpsW9b<COrnamentProp>(int, void*, const void*);
template void* SchemaVirtualClassOpsW9b<CTFWearableItem>(int, void*, const void*);
template void* SchemaVirtualClassOpsW9b<CEconWearable>(int, void*, const void*);
template void* SchemaVirtualClassOpsW9b<CRopeKeyframeAlias_move_rope>(int, void*, const void*);
template void* SchemaVirtualClassOpsW9b<CEnvCubemapBox>(int, void*, const void*);
template void* SchemaVirtualClassOpsW9b<CDAC_PB_Empty>(int, void*, const void*);
