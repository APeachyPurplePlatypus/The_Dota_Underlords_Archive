// src: RTTI + schema (19 non-header client.dll entity 196 B ClassOpsDispatch instances = 3,724 B;
//      base ctors client.dll:0x7c41e0 C_BaseEntity, 0x5fe360 C_BaseModelEntity, 0x5e5320 C_BaseAnimating;
//      reads frozen client_entities.h read-only for IPredictionCopyable & IParticlePropertyOuter).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include <new>
#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_entities.h"

inline void* __CRTDECL operator new(size_t nSize) { return g_pMemAlloc->Alloc(nSize); }

enum ClassOp_t {
    CLASSOP_NEW = 2,
    CLASSOP_DELETE = 3,
    CLASSOP_PLACEMENT_NEW = 4,
    CLASSOP_DESTRUCT = 5,
    CLASSOP_RUN = 6,
};

// src: RTTI (.?AVC_GameEntity@@ in client.dll BaseClassArray at mdisp=0x0, slot 0 GetSchemaBinding, slot 1 dtor).
class C_GameEntity {
public:
    virtual void* GetSchemaBinding() = 0;
    virtual ~C_GameEntity();
    uint8_t m_EntityInstanceState[0x30]; // RULE-EXCEPTION: filler-member, opaque CEntityInstance fields (+0x08..+0x38)
};
static_assert(sizeof(C_GameEntity) == 0x38, "C_GameEntity size");

namespace ClientClassOps {
class CClientBaseEntity : public C_GameEntity, public IPredictionCopyable, public IParticlePropertyOuter {
public:
    CClientBaseEntity();
    virtual void* GetSchemaBinding() override;
    virtual ~CClientBaseEntity() override;
    virtual void OnPredictionCopy() override;
    virtual void OnParticlePropertyEvent() override;
    uint8_t m_BaseEntityBody[0x4d8 - 0x48]; // RULE-EXCEPTION: filler-member, opaque C_BaseEntity state (sizeof 0x4d8)
};
static_assert(sizeof(CClientBaseEntity) == 0x4d8, "CClientBaseEntity size");

class CClientBaseModelEntity : public C_GameEntity, public IPredictionCopyable, public IParticlePropertyOuter {
public:
    CClientBaseModelEntity();
    virtual void* GetSchemaBinding() override;
    virtual ~CClientBaseModelEntity() override;
    virtual void OnPredictionCopy() override;
    virtual void OnParticlePropertyEvent() override;
    uint8_t m_BaseModelBody[0x6e8 - 0x48]; // RULE-EXCEPTION: filler-member, opaque C_BaseModelEntity state (sizeof 0x6e8)
};
static_assert(sizeof(CClientBaseModelEntity) == 0x6e8, "CClientBaseModelEntity size");

class CClientBaseAnimating : public C_GameEntity, public IPredictionCopyable, public IParticlePropertyOuter {
public:
    CClientBaseAnimating();
    virtual void* GetSchemaBinding() override;
    virtual ~CClientBaseAnimating() override;
    virtual void OnPredictionCopy() override;
    virtual void OnParticlePropertyEvent() override;
    uint8_t m_BaseAnimatingBody[0x898 - 0x48]; // RULE-EXCEPTION: filler-member, opaque C_BaseAnimating state (sizeof 0x898)
};
static_assert(sizeof(CClientBaseAnimating) == 0x898, "CClientBaseAnimating size");
} // namespace ClientClassOps

class C_PointEntity : public ClientClassOps::CClientBaseEntity {
public:
    // noinline: force-inline empty derived ctor to merge CLASSOP_NEW/PLACEMENT_NEW (196 B)
    __forceinline C_PointEntity() {}
    virtual void* GetSchemaBinding() override;
    virtual ~C_PointEntity() override;
    virtual void OnPredictionCopy() override;
    virtual void OnParticlePropertyEvent() override;
};
static_assert(sizeof(C_PointEntity) == 0x4d8, "C_PointEntity size");

class CInfoParticleTarget : public ClientClassOps::CClientBaseEntity {
public:
    // noinline: force-inline empty derived ctor to merge CLASSOP_NEW/PLACEMENT_NEW (196 B)
    __forceinline CInfoParticleTarget() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CInfoParticleTarget() override;
    virtual void OnPredictionCopy() override;
    virtual void OnParticlePropertyEvent() override;
};
static_assert(sizeof(CInfoParticleTarget) == 0x4d8, "CInfoParticleTarget size");

class C_LightEntity : public ClientClassOps::CClientBaseModelEntity {
public:
    // noinline: force-inline empty derived ctor to merge CLASSOP_NEW/PLACEMENT_NEW (196 B)
    __forceinline C_LightEntity() {}
    virtual void* GetSchemaBinding() override;
    virtual ~C_LightEntity() override;
    virtual void OnPredictionCopy() override;
    virtual void OnParticlePropertyEvent() override;
    void* m_CLightComponent; // +0x6e8 (schema: C_LightEntity::m_CLightComponent)
};
static_assert(sizeof(C_LightEntity) == 0x6f0, "C_LightEntity size");

class C_LightSpotEntity : public ClientClassOps::CClientBaseModelEntity {
public:
    // noinline: force-inline empty derived ctor to merge CLASSOP_NEW/PLACEMENT_NEW (196 B)
    __forceinline C_LightSpotEntity() {}
    virtual void* GetSchemaBinding() override;
    virtual ~C_LightSpotEntity() override;
    virtual void OnPredictionCopy() override;
    virtual void OnParticlePropertyEvent() override;
    void* m_CLightComponent; // +0x6e8 (schema: C_LightEntity::m_CLightComponent)
};
static_assert(sizeof(C_LightSpotEntity) == 0x6f0, "C_LightSpotEntity size");

class C_LightOrthoEntity : public ClientClassOps::CClientBaseModelEntity {
public:
    // noinline: force-inline empty derived ctor to merge CLASSOP_NEW/PLACEMENT_NEW (196 B)
    __forceinline C_LightOrthoEntity() {}
    virtual void* GetSchemaBinding() override;
    virtual ~C_LightOrthoEntity() override;
    virtual void OnPredictionCopy() override;
    virtual void OnParticlePropertyEvent() override;
    void* m_CLightComponent; // +0x6e8 (schema: C_LightEntity::m_CLightComponent)
};
static_assert(sizeof(C_LightOrthoEntity) == 0x6f0, "C_LightOrthoEntity size");

class C_LightDirectionalEntity : public ClientClassOps::CClientBaseModelEntity {
public:
    // noinline: force-inline empty derived ctor to merge CLASSOP_NEW/PLACEMENT_NEW (196 B)
    __forceinline C_LightDirectionalEntity() {}
    virtual void* GetSchemaBinding() override;
    virtual ~C_LightDirectionalEntity() override;
    virtual void OnPredictionCopy() override;
    virtual void OnParticlePropertyEvent() override;
    void* m_CLightComponent; // +0x6e8 (schema: C_LightEntity::m_CLightComponent)
};
static_assert(sizeof(C_LightDirectionalEntity) == 0x6f0, "C_LightDirectionalEntity size");

class C_LightEnvironmentEntity : public ClientClassOps::CClientBaseModelEntity {
public:
    // noinline: force-inline empty derived ctor to merge CLASSOP_NEW/PLACEMENT_NEW (196 B)
    __forceinline C_LightEnvironmentEntity() {}
    virtual void* GetSchemaBinding() override;
    virtual ~C_LightEnvironmentEntity() override;
    virtual void OnPredictionCopy() override;
    virtual void OnParticlePropertyEvent() override;
    void* m_CLightComponent; // +0x6e8 (schema: C_LightEntity::m_CLightComponent)
};
static_assert(sizeof(C_LightEnvironmentEntity) == 0x6f0, "C_LightEnvironmentEntity size");

class C_ViewmodelWeapon : public ClientClassOps::CClientBaseAnimating {
public:
    // noinline: force-inline empty derived ctor to merge CLASSOP_NEW/PLACEMENT_NEW (196 B)
    __forceinline C_ViewmodelWeapon() {}
    virtual void* GetSchemaBinding() override;
    virtual ~C_ViewmodelWeapon() override;
    virtual void OnPredictionCopy() override;
    virtual void OnParticlePropertyEvent() override;
    void* m_worldModel; // +0x898 (schema: C_ViewmodelWeapon::m_worldModel)
};
static_assert(sizeof(C_ViewmodelWeapon) == 0x8a0, "C_ViewmodelWeapon size");

class C_GameRulesProxy : public ClientClassOps::CClientBaseEntity {
public:
    // noinline: force-inline empty derived ctor to merge CLASSOP_NEW/PLACEMENT_NEW (196 B)
    __forceinline C_GameRulesProxy() {}
    virtual void* GetSchemaBinding() override;
    virtual ~C_GameRulesProxy() override;
    virtual void OnPredictionCopy() override;
    virtual void OnParticlePropertyEvent() override;
};
static_assert(sizeof(C_GameRulesProxy) == 0x4d8, "C_GameRulesProxy size");

class CServerOnlyModelEntity : public ClientClassOps::CClientBaseModelEntity {
public:
    // noinline: force-inline empty derived ctor to merge CLASSOP_NEW/PLACEMENT_NEW (196 B)
    __forceinline CServerOnlyModelEntity() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CServerOnlyModelEntity() override;
    virtual void OnPredictionCopy() override;
    virtual void OnParticlePropertyEvent() override;
};
static_assert(sizeof(CServerOnlyModelEntity) == 0x6e8, "CServerOnlyModelEntity size");

class C_ModelPointEntity : public ClientClassOps::CClientBaseModelEntity {
public:
    // noinline: force-inline empty derived ctor to merge CLASSOP_NEW/PLACEMENT_NEW (196 B)
    __forceinline C_ModelPointEntity() {}
    virtual void* GetSchemaBinding() override;
    virtual ~C_ModelPointEntity() override;
    virtual void OnPredictionCopy() override;
    virtual void OnParticlePropertyEvent() override;
};
static_assert(sizeof(C_ModelPointEntity) == 0x6e8, "C_ModelPointEntity size");

class C_FuncOccluder : public ClientClassOps::CClientBaseModelEntity {
public:
    // noinline: force-inline empty derived ctor to merge CLASSOP_NEW/PLACEMENT_NEW (196 B)
    __forceinline C_FuncOccluder() {}
    virtual void* GetSchemaBinding() override;
    virtual ~C_FuncOccluder() override;
    virtual void OnPredictionCopy() override;
    virtual void OnParticlePropertyEvent() override;
};
static_assert(sizeof(C_FuncOccluder) == 0x6e8, "C_FuncOccluder size");

class C_FuncRotating : public ClientClassOps::CClientBaseModelEntity {
public:
    // noinline: force-inline empty derived ctor to merge CLASSOP_NEW/PLACEMENT_NEW (196 B)
    __forceinline C_FuncRotating() {}
    virtual void* GetSchemaBinding() override;
    virtual ~C_FuncRotating() override;
    virtual void OnPredictionCopy() override;
    virtual void OnParticlePropertyEvent() override;
};
static_assert(sizeof(C_FuncRotating) == 0x6e8, "C_FuncRotating size");

class C_Breakable : public ClientClassOps::CClientBaseModelEntity {
public:
    // noinline: force-inline empty derived ctor to merge CLASSOP_NEW/PLACEMENT_NEW (196 B)
    __forceinline C_Breakable() {}
    virtual void* GetSchemaBinding() override;
    virtual ~C_Breakable() override;
    virtual void OnPredictionCopy() override;
    virtual void OnParticlePropertyEvent() override;
};
static_assert(sizeof(C_Breakable) == 0x6e8, "C_Breakable size");

class C_PhysBox : public ClientClassOps::CClientBaseModelEntity {
public:
    // noinline: force-inline empty derived ctor to merge CLASSOP_NEW/PLACEMENT_NEW (196 B)
    __forceinline C_PhysBox() {}
    virtual void* GetSchemaBinding() override;
    virtual ~C_PhysBox() override;
    virtual void OnPredictionCopy() override;
    virtual void OnParticlePropertyEvent() override;
};
static_assert(sizeof(C_PhysBox) == 0x6e8, "C_PhysBox size");

class C_TriggerCamera : public ClientClassOps::CClientBaseEntity {
public:
    // noinline: force-inline empty derived ctor to merge CLASSOP_NEW/PLACEMENT_NEW (196 B)
    __forceinline C_TriggerCamera() {}
    virtual void* GetSchemaBinding() override;
    virtual ~C_TriggerCamera() override;
    virtual void OnPredictionCopy() override;
    virtual void OnParticlePropertyEvent() override;
};
static_assert(sizeof(C_TriggerCamera) == 0x4d8, "C_TriggerCamera size");

class C_TriggerVolume : public ClientClassOps::CClientBaseModelEntity {
public:
    // noinline: force-inline empty derived ctor to merge CLASSOP_NEW/PLACEMENT_NEW (196 B)
    __forceinline C_TriggerVolume() {}
    virtual void* GetSchemaBinding() override;
    virtual ~C_TriggerVolume() override;
    virtual void OnPredictionCopy() override;
    virtual void OnParticlePropertyEvent() override;
};
static_assert(sizeof(C_TriggerVolume) == 0x6e8, "C_TriggerVolume size");

class C_DacShadowmapBoundary : public ClientClassOps::CClientBaseEntity {
public:
    // noinline: force-inline empty derived ctor to merge CLASSOP_NEW/PLACEMENT_NEW (196 B)
    __forceinline C_DacShadowmapBoundary() {}
    virtual void* GetSchemaBinding() override;
    virtual ~C_DacShadowmapBoundary() override;
    virtual void OnPredictionCopy() override;
    virtual void OnParticlePropertyEvent() override;
};
static_assert(sizeof(C_DacShadowmapBoundary) == 0x4d8, "C_DacShadowmapBoundary size");

class CHapticRelay : public ClientClassOps::CClientBaseEntity {
public:
    // noinline: force-inline empty derived ctor to merge CLASSOP_NEW/PLACEMENT_NEW (196 B)
    __forceinline CHapticRelay() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CHapticRelay() override;
    virtual void OnPredictionCopy() override;
    virtual void OnParticlePropertyEvent() override;
    float m_flFrequency;  // +0x4d8 (schema: CHapticRelay::m_flFrequency)
    float m_flAmplitude;  // +0x4dc (schema: CHapticRelay::m_flAmplitude)
    uint64_t m_flDuration; // +0x4e0 (schema: CHapticRelay::m_flDuration)
};
static_assert(sizeof(CHapticRelay) == 0x4e8, "CHapticRelay size");

template <typename T>
void* ClassOpsDispatch(int op, T* pObj) {
    switch (op) {
    case CLASSOP_NEW:
        return new T;
    case CLASSOP_DELETE:
        delete pObj;
        return reinterpret_cast<void*>(1);
    case CLASSOP_PLACEMENT_NEW:
        return ::new (pObj) T;
    case CLASSOP_DESTRUCT:
        pObj->~T();
        return reinterpret_cast<void*>(1);
    case CLASSOP_RUN:
        return pObj->GetSchemaBinding();
    }
    return nullptr;
}

template void* ClassOpsDispatch<C_PointEntity>(int, C_PointEntity*);
template void* ClassOpsDispatch<CInfoParticleTarget>(int, CInfoParticleTarget*);
template void* ClassOpsDispatch<C_LightEntity>(int, C_LightEntity*);
template void* ClassOpsDispatch<C_LightSpotEntity>(int, C_LightSpotEntity*);
template void* ClassOpsDispatch<C_LightOrthoEntity>(int, C_LightOrthoEntity*);
template void* ClassOpsDispatch<C_LightDirectionalEntity>(int, C_LightDirectionalEntity*);
template void* ClassOpsDispatch<C_LightEnvironmentEntity>(int, C_LightEnvironmentEntity*);
template void* ClassOpsDispatch<C_ViewmodelWeapon>(int, C_ViewmodelWeapon*);
template void* ClassOpsDispatch<C_GameRulesProxy>(int, C_GameRulesProxy*);
template void* ClassOpsDispatch<CServerOnlyModelEntity>(int, CServerOnlyModelEntity*);
template void* ClassOpsDispatch<C_ModelPointEntity>(int, C_ModelPointEntity*);
template void* ClassOpsDispatch<C_FuncOccluder>(int, C_FuncOccluder*);
template void* ClassOpsDispatch<C_FuncRotating>(int, C_FuncRotating*);
template void* ClassOpsDispatch<C_Breakable>(int, C_Breakable*);
template void* ClassOpsDispatch<C_PhysBox>(int, C_PhysBox*);
template void* ClassOpsDispatch<C_TriggerCamera>(int, C_TriggerCamera*);
template void* ClassOpsDispatch<C_TriggerVolume>(int, C_TriggerVolume*);
template void* ClassOpsDispatch<C_DacShadowmapBoundary>(int, C_DacShadowmapBoundary*);
template void* ClassOpsDispatch<CHapticRelay>(int, CHapticRelay*);
