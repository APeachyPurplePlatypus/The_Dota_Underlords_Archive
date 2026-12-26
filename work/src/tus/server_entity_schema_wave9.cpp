// src: server.dll entity SchemaVirtualClassOps Wave 9 (11 canonical 14.29.30148 funcs = 2,267 B):
//      0x92b4f0 SchemaVirtualClassOps<CPhysicsPropRespawnable> (226 B)
//      0x92dd80 SchemaVirtualClassOps<CRagdollManager> (224 B)
//      0x92b400 SchemaVirtualClassOps<CPhysicsPropOverride> (216 B)
//      0x92b310 SchemaVirtualClassOps<CPhysicsPropAlias_physics_prop> (216 B)
//      0x92b1f0 SchemaVirtualClassOps<COrnamentProp> (213 B)
//      0x9dc560 SchemaVirtualClassOps<CTFWearableItem> (198 B)
//      0x9dc490 SchemaVirtualClassOps<CEconWearable> (198 B)
//      0x09d630 SchemaVirtualClassOps<CPointClientUIDialog> (191 B)
//      0x933740 SchemaVirtualClassOps<CRopeKeyframeAlias_move_rope> (188 B)
//      0x3b4a60 SchemaVirtualClassOps<CEnvCubemapBox> (188 B)
//      0x2ef020 SchemaVirtualClassOps<CDAC_PB_Empty> (179 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define GAME_DLL
#include <stddef.h>
#include <stdint.h>
#include <new>

#include "source2/tier0_memalloc.h"
#include "source2/networkvar.h"

template <typename T>
inline void* SchemaClassNewW9() { return new T; }

template <typename T>
inline void* SchemaClassConstructW9(void* pDst) { return ::new (pDst) T; }

template <typename T>
void* SchemaVirtualClassOpsW9(int nOp, void* pDst, const void* pSrc)
{
    (void)pSrc;
    switch (nOp) {
    case 2:
        return SchemaClassNewW9<T>();
    case 3:
        delete static_cast<T*>(pDst);
        return reinterpret_cast<void*>(1);
    case 4:
        return SchemaClassConstructW9<T>(pDst);
    case 5:
        static_cast<T*>(pDst)->~T();
        return reinterpret_cast<void*>(1);
    case 6:
        return static_cast<T*>(pDst)->Schema_DynamicBinding();
    }
    return nullptr;
}

// ============================================================================
// Shared Source 2 entity primary base (RTTI .?AVIHandleEntity@@ -> .?AVCBaseEntity@@)
// ============================================================================
class IHandleEntity {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    virtual ~IHandleEntity() {}                               // slot 1 (+0x08)
};

class CBaseEntityW9 : public IHandleEntity {
public:
    uint64_t m_aBaseEntityFields[(0x440 - 8) / 8];
};
static_assert(sizeof(CBaseEntityW9) == 0x440, "CBaseEntityW9 size");

// ============================================================================
// 1-4. CPhysicsProp & CDynamicProp MI hierarchies (RTTI verified):
//      +0x000: IHandleEntity -> CBaseAnimating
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

class CBasePropBase : public CBaseEntityW9 {
public:
    uint64_t m_aAnimatingFields[(0x7e0 - 0x440) / 8];
};
static_assert(sizeof(CBasePropBase) == 0x7e0, "CBasePropBase size");

class CBreakableProp : public CBasePropBase, public IBreakableWithPropData, public CDefaultPlayerPickupVPhysics {
};
static_assert(sizeof(CBreakableProp) == 0x7f0, "CBreakableProp size");

class CPhysicsPropMid : public CBreakableProp {
public:
    uint64_t m_aBreakableTail[(0x9d8 - 0x7f0) / 8];
};
static_assert(sizeof(CPhysicsPropMid) == 0x9d8, "CPhysicsPropMid size");

class CPhysicsProp : public CPhysicsPropMid, public INavObstacle {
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

    uint64_t m_aDynFields[(0xaf8 - 0x7f0) / 8];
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
// 5-6. CEconEntity MI hierarchy (RTTI: IHandleEntity + IHasAttributes @ +0x838)
// ============================================================================
class IHasAttributes {
public:
    virtual void HasAttributesSlot0() {}
};

class CBaseFlexBase : public CBaseEntityW9 {
public:
    uint64_t m_aFlexFields[(0x838 - 0x440) / 8];
};
static_assert(sizeof(CBaseFlexBase) == 0x838, "CBaseFlexBase size");

class CEconEntity : public CBaseFlexBase, public IHasAttributes {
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
// 7. server.dll:0x09d630 (191 B) — CPointClientUIDialog
// ============================================================================
class CBaseClientUIEntity : public CBaseEntityW9 {
public:
    CBaseClientUIEntity(); // src: server.dll:0x09ca60

    uint64_t m_aClientUIFields[(0x7e8 - 0x440) / 8];
};
static_assert(sizeof(CBaseClientUIEntity) == 0x7e8, "CBaseClientUIEntity size");

class CPointClientUIDialog : public CBaseClientUIEntity {
public:
    uint32_t m_hActivator; // +0x7e8
    bool m_bStartEnabled;  // +0x7ec

    CPointClientUIDialog()
        : m_hActivator(0xFFFFFFFFu)
        , m_bStartEnabled(true)
    {}
};
static_assert(sizeof(CPointClientUIDialog) == 0x7f0, "CPointClientUIDialog size");

// ============================================================================
// 8. server.dll:0x933740 (188 B) — CRopeKeyframeAlias_move_rope
//    RTTI: IHandleEntity + IPositionWatcher (IWatcherCallback) @ +0x638
// ============================================================================
class IWatcherCallback {
public:
    virtual void WatcherSlot0() {}
};

class IPositionWatcher : public IWatcherCallback {
};

class CBaseModelEntityBase : public CBaseEntityW9 {
public:
    uint64_t m_aModelFields[(0x638 - 0x440) / 8];
};
static_assert(sizeof(CBaseModelEntityBase) == 0x638, "CBaseModelEntityBase size");

class CRopeKeyframe : public CBaseModelEntityBase, public IPositionWatcher {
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
// 9. server.dll:0x3b4a60 (188 B) — CEnvCubemapBox
//    RTTI: IHandleEntity + CBaseCubemap (IToolObject) @ +0x440
// ============================================================================
class IToolObject {
public:
    virtual void ToolObjectSlot0() {}
};

class CBaseCubemap : public IToolObject {
};

class CEnvCubemap : public CBaseEntityW9, public CBaseCubemap {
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
// 10. server.dll:0x2ef020 (179 B) — CDAC_PB_Empty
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

// ============================================================================
// 11. server.dll:0x92dd80 (224 B) — CRagdollManager
// ============================================================================
class CBaseEntityRagdoll {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0 (+0x00)
    virtual ~CBaseEntityRagdoll() {}                          // slot 1 (+0x08)
    virtual void Slot02(); virtual void Slot03(); virtual void Slot04(); virtual void Slot05();
    virtual void Slot06(); virtual void Slot07(); virtual void Slot08(); virtual void Slot09();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13();
    virtual void Slot14(); virtual void Slot15(); virtual void Slot16(); virtual void Slot17();
    virtual void Slot18(); virtual void Slot19();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t path); // slot 20 (+0xa0)

    CBaseEntityRagdoll(); // src: server.dll:0x7cfa00

    uint64_t m_aBaseFields[(0x440 - 8) / 8];
};
static_assert(sizeof(CBaseEntityRagdoll) == 0x440, "CBaseEntityRagdoll size");

class CRagdollManager : public CBaseEntityRagdoll {
public:
    using ThisClass = CRagdollManager;

    CNetworkVar(int8_t, m_iCurrentMaxRagdollCount); // +0x440
    int32_t m_iMaxRagdollCount;                     // +0x444
    bool m_bSaveImportant;                          // +0x448

    CRagdollManager()
        : m_iMaxRagdollCount(-1)
    {
        m_iCurrentMaxRagdollCount = static_cast<int8_t>(-1);
    }
};
static_assert(sizeof(CRagdollManager) == 0x450, "CRagdollManager size");

template void* SchemaVirtualClassOpsW9<CPhysicsPropRespawnable>(int, void*, const void*);
template void* SchemaVirtualClassOpsW9<CRagdollManager>(int, void*, const void*);
template void* SchemaVirtualClassOpsW9<CPhysicsPropOverride>(int, void*, const void*);
template void* SchemaVirtualClassOpsW9<CPhysicsPropAlias_physics_prop>(int, void*, const void*);
template void* SchemaVirtualClassOpsW9<COrnamentProp>(int, void*, const void*);
template void* SchemaVirtualClassOpsW9<CTFWearableItem>(int, void*, const void*);
template void* SchemaVirtualClassOpsW9<CEconWearable>(int, void*, const void*);
template void* SchemaVirtualClassOpsW9<CPointClientUIDialog>(int, void*, const void*);
template void* SchemaVirtualClassOpsW9<CRopeKeyframeAlias_move_rope>(int, void*, const void*);
template void* SchemaVirtualClassOpsW9<CEnvCubemapBox>(int, void*, const void*);
template void* SchemaVirtualClassOpsW9<CDAC_PB_Empty>(int, void*, const void*);
