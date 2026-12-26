// src: server.dll CPhysicsProp MI entity SchemaVirtualClassOps Wave 9c (3 canonical 14.29.30148 funcs = 658 B):
//      0x92b4f0 SchemaVirtualClassOps<CPhysicsPropRespawnable> (226 B)
//      0x92b400 SchemaVirtualClassOps<CPhysicsPropOverride> (216 B)
//      0x92b310 SchemaVirtualClassOps<CPhysicsPropAlias_physics_prop> (216 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>
#include <new>

#include "source2/tier0_memalloc.h"

template <typename T>
inline void* SchemaClassNewW9c() { return new T; }

template <typename T>
inline void* SchemaClassConstructW9c(void* pDst) { return ::new (pDst) T; }

template <typename T>
void* SchemaVirtualClassOpsW9c(int nOp, void* pDst, const void* pSrc)
{
    (void)pSrc;
    switch (nOp) {
    case 2:
        return SchemaClassNewW9c<T>();
    case 3:
        delete static_cast<T*>(pDst);
        return reinterpret_cast<void*>(1);
    case 4:
        return SchemaClassConstructW9c<T>(pDst);
    case 5:
        static_cast<T*>(pDst)->~T();
        return reinterpret_cast<void*>(1);
    case 6:
        return static_cast<T*>(pDst)->Schema_DynamicBinding();
    }
    return nullptr;
}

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

class IBreakableWithPropData {
public:
    virtual void BreakableSlot0() {}
};

class IPlayerPickupVPhysics {
public:
    virtual void PickupSlot0() {}
};

// CBreakableProp tail storage follows the CDefaultPlayerPickupVPhysics subobject
// so that INavObstacle lands at +0x9d8 in CPhysicsProp while all four MI vftables
// carry their disambiguated base suffixes (including INavObstacle).
class CDefaultPlayerPickupVPhysics : public IPlayerPickupVPhysics {
public:
    uint64_t m_aBreakableTail[(0x9d8 - 0x7f0) / 8];
};
static_assert(sizeof(CDefaultPlayerPickupVPhysics) == 0x9d8 - 0x7e8, "CDefaultPlayerPickupVPhysics+tail size");

class INavObstacle {
public:
    virtual void NavObstacleSlot0() {}
};

class CPhysicsProp
    : public CBaseAnimating
    , public IBreakableWithPropData
    , public CDefaultPlayerPickupVPhysics
    , public INavObstacle
{
public:
    CPhysicsProp(); // src: server.dll:0x924330

    uint64_t m_aPhysFields[(0xbe0 - 0x9e0) / 8];
};
static_assert(sizeof(CPhysicsProp) == 0xbe0, "CPhysicsProp size");

// 1. server.dll:0x92b4f0 (226 B)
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

// 2. server.dll:0x92b400 (216 B)
class CPhysicsPropOverride : public CPhysicsProp {
public:
    ~CPhysicsPropOverride() override {}
};
static_assert(sizeof(CPhysicsPropOverride) == 0xbe0, "CPhysicsPropOverride size");

// 3. server.dll:0x92b310 (216 B)
class CPhysicsPropAlias_physics_prop : public CPhysicsProp {
public:
    ~CPhysicsPropAlias_physics_prop() override {}
};
static_assert(sizeof(CPhysicsPropAlias_physics_prop) == 0xbe0, "CPhysicsPropAlias_physics_prop size");

template void* SchemaVirtualClassOpsW9c<CPhysicsPropRespawnable>(int, void*, const void*);
template void* SchemaVirtualClassOpsW9c<CPhysicsPropOverride>(int, void*, const void*);
template void* SchemaVirtualClassOpsW9c<CPhysicsPropAlias_physics_prop>(int, void*, const void*);
