// src: RTTI (.?AVCTraceFilterEntity@@, .?AVCTraceFilterEntityIgnoreOther@@);
//      server.dll:0x790d90 (CTraceFilterEntity::ShouldHitEntity, 246 B),
//      server.dll:0x790ec0 (CTraceFilterEntityIgnoreOther::ShouldHitEntity, 253 B).
// Canonical recipe: game area (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/entity_common.h"
#include "source2/entity_handle_parts.h"
#include "source2/physics_game_system.h"
#include "source2/trace_filter_skip_two.h"

extern bool PassEntityHierarchyFilter(CEntityInstance* pRootParent, CEntityInstance* pEnt);

class CTraceFilterEntity : public CTraceFilterSimple {
public:
    virtual bool ShouldHitEntity(void* pEnt) override;

    CEntityInstance* m_pRootParent; // +0x40
    CEntityInstance* m_pEntity;     // +0x48
    bool m_bCheckCollisions;        // +0x50
};
static_assert(offsetof(CTraceFilterEntity, m_pRootParent) == 0x40, "CTraceFilterEntity::m_pRootParent");
static_assert(offsetof(CTraceFilterEntity, m_pEntity) == 0x48, "CTraceFilterEntity::m_pEntity");
static_assert(offsetof(CTraceFilterEntity, m_bCheckCollisions) == 0x50, "CTraceFilterEntity::m_bCheckCollisions");

class CTraceFilterEntityIgnoreOther : public CTraceFilterEntity {
public:
    virtual bool ShouldHitEntity(void* pEnt) override;

    void* m_pIgnoreOther; // +0x58
};
static_assert(offsetof(CTraceFilterEntityIgnoreOther, m_pIgnoreOther) == 0x58, "CTraceFilterEntityIgnoreOther::m_pIgnoreOther");

bool CTraceFilterEntity::ShouldHitEntity(void* pEnt) {
    CEntityInstance* pEntity = static_cast<CEntityInstance*>(pEnt);
    if (PassEntityHierarchyFilter(m_pRootParent, pEntity)) {
        return false;
    }
    if (m_bCheckCollisions) {
        uint32_t hSpawnGroup = pEntity->m_pEntity ? pEntity->m_pEntity->m_nFlagsHigh : 0;
        IPhysicsSpawnGroupWorld* pWorld =
            g_pPhysicsGameSystem->GetWorld(pEntity->m_worldGroupId, hSpawnGroup)->m_pWorld;
        if (pWorld->AreEntityCollisionsDisabled(GetRefEHandleParts(m_pEntity).m_Index,
                                                GetRefEHandleParts(pEntity).m_Index)) {
            return false;
        }
    }
    return CTraceFilterSimple::ShouldHitEntity(pEnt);
}

bool CTraceFilterEntityIgnoreOther::ShouldHitEntity(void* pEnt) {
    if (pEnt == m_pIgnoreOther) {
        return false;
    }
    return CTraceFilterEntity::ShouldHitEntity(pEnt);
}
